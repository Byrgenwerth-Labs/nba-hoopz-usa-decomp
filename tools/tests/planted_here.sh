#!/bin/bash
# planted_here.sh -- plant mistakes in a copy of this project's own finished files, and see whether both comparers and tools/rules.c report them. Run it in WSL; tools/selftest.sh does.
#
# tools/tests/planted.sh does the same with another game. These cases are about what is particular here: functions that the compiler puts into others, their order by the recorded lines, MIN and MAX.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
EXE=$(sed -n 's/.*"exe": *"\([^"]*\)".*/\1/p' "$ROOT/config/game.json")
[ -f "$ROOT/orig/$EXE" ] || { echo "planted_here.sh: no $EXE in orig/"; exit 2; }
T=$(mktemp -d /tmp/hoopz-planted.XXXXXX) || exit 2
trap 'rm -rf "$T"' EXIT
mkdir -p "$T/build" && ln -s "$ROOT/orig" "$T/orig" && cp -r "$ROOT/config" "$ROOT/include" "$ROOT/src" "$ROOT/tools" "$T/" && make -s -j 3 -C "$T/tools" 2>/dev/null || exit 2
cd "$T" || exit 2
bad=0 cases=0

# expect NAME PATTERN COMMAND...: the output of COMMAND must have a line that fits PATTERN
expect() {
    local name=$1 want=$2 out; shift 2
    out=$("$@" 2>&1); cases=$((cases + 1))
    grep -q -- "$want" <<< "$out" || { bad=$((bad + 1)); echo "FAILED: $name: wanted: $want"; tail -n 4 <<< "$out" | cut -c1-200; }
}
# plant NAME FILE PERL PATTERN COMMAND...: change FILE with a perl expression first; it must change something
plant() {
    local name=$1 f=$2 change=$3; shift 3
    cp "$f" kept.txt
    perl -0777 -i -pe "$change" "$f"
    if cmp -s "$f" kept.txt; then bad=$((bad + 1)); echo "FAILED: $name: nothing was planted in $f"; else expect "$name" "$@"; fi
    cp kept.txt "$f"
}

expect "as it is" ' 0 \[match\] findings' build/bin/rules
expect "as it is" 'functions match' python3 tools/compare.py
for tool in "python3 tools/compare.py" "build/bin/match gfader.c"; do
    plant "a mistake in a function that stands inside of others, seen in one of those: $tool" src/goose/gfader.c 's/intensity_ticks = ticks;/intensity_ticks = ticks + 1;/' 'DIFFERS.*black_screen' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match sincos.c"; do
    plant "a function behind the one that calls it: $tool" src/goose/sincos.c 's/(\/\*\n=+\nfsin\n.*?\n\}\n)\n(\/\*\n=+\nfcos\n.*?\n\}\n)/$2\n$1/s' 'DIFFERS.*fcos' $tool
done
plant "the same, by the rules" src/goose/sincos.c 's/(\/\*\n=+\nfsin\n.*?\n\}\n)\n(\/\*\n=+\nfcos\n.*?\n\}\n)/$2\n$1/s' 'R15 .*stands after' build/bin/rules sincos.c
for tool in "python3 tools/compare.py" "build/bin/match base.c"; do
    plant "MIN for MAX: $tool" src/nba/base.c 's/diff = MAX\(diff/diff = MIN(diff/' 'DIFFERS.*get_shot_base' $tool
    plant "a number in a table: $tool" src/nba/base.c 's/int base_3pt\[\] = \{ 48, 50/int base_3pt[] = { 48, 51/' '\(DECLARE\|VALUE\|DIFFERS\).*base_3pt' $tool
    plant "another table of the same type: $tool" src/nba/base.c 's/base = base_3pt\[/base = base_2pt[/' 'DIFFERS.*get_shot_base' $tool
done
plant "a value where the original has none" src/goose/mthread.c 's/\njmp_buf_ps2 despatchjb;/\njmp_buf_ps2 despatchjb = { 0 };/' 'VALUE.*despatchjb' build/bin/match mthread.c
for tool in "python3 tools/compare.py" "build/bin/match practice.c"; do
    plant "another script of a player: $tool" src/nba/practice.c 's/odata, bench_static\);\n\}/odata, bench_static + 1);\n}/' 'DIFFERS.*Practice_InitGame' $tool
done
plant "a second single-pass loop" src/nba/arena.c 's/set_limb_mode\(di\);/do { set_limb_mode(di); } while (0);/' 'R17 .*do { } while' build/bin/rules arena.c
plant "an empty loop in place of the accepted one" src/nba/arena.c 's/do \{(\s+if \(cambot\.csi\.mode == 2.*?)\} while \(0\);/do { } while (0); {$1}/s' 'R17 .*do { } while' build/bin/rules arena.c

# A separate C tree may omit all assembly. One assembly source brings back the full check.
mkdir -p subset/goose subset/system/ps2
cp src/goose/gfader.c subset/goose/
subset=(env HH_SRC=subset HH_BUILD=subset-build python3 tools/compare.py)
cases=$((cases + 1))
baseline=$("${subset[@]}" 2>&1)
if [ "$?" != 0 ] || ! grep -q '^assembly: skipped,' <<< "$baseline" || grep -q 'missing source' <<< "$baseline"; then
    echo "FAILED: C-only source tree"
    echo "$baseline"
    bad=$((bad + 1))
fi
plant "changed C in a C-only tree" subset/goose/gfader.c 's/intensity_ticks = ticks;/intensity_ticks = ticks + 1;/' \
    'DIFFERS.*black_screen' "${subset[@]}"
cp src/system/ps2/proc.s subset/system/ps2/
expect "partial assembly tree" 'ramfont.s: missing source' "${subset[@]}"

# Skip the VU case if DVP cannot start. Assembly errors still fail the baseline.
asm=(python3 tools/compare.py --assembly)
baseline=$("${asm[@]}" 2>&1) || { echo "FAILED: clean assembly"; echo "$baseline"; bad=$((bad + 1)); }
seq=src/nba/plyrseqd.s
plant "animation argument" "$seq" 's/ANI_INTTOSEQ\s+6, SEQ_S_LOOP_1, 0/ANI_INTTOSEQ          7, SEQ_S_LOOP_1, 0/' \
    'DIFFERS.*buyin_stance1_anim+' "${asm[@]}"
plant "one command past the target" "$seq" 's/(buyin_stance3:\r?\n)( +ANI_INTTOSEQ[^\n]*\n)/$2$1/' \
    'DIFFERS.*buyin_stance3: section/address/binding' "${asm[@]}"
plant "saved register" src/system/ps2/proc.s 's/sw +\$16,/sw      \$17,/' \
    'DIFFERS.*SetJumpPS2+' "${asm[@]}"
plant "one font bit" src/system/ps2/ramfont.s 's/O, O, X, O, O/O, O, 254, O, O/' \
    'DIFFERS.*stat_ramfont+' "${asm[@]}"
if grep -q 'vu1.dsm: skipped, Sony DVP assembler' <<< "$baseline"; then
    echo "skipped VU field test: Sony DVP assembler missing or unable to run"
else
    plant "VU source register" src/system/ps2/vu1.dsm 's/XGKICK VI09/XGKICK VI08/' \
        'DIFFERS.*vu1.dsm .*bytes differ' "${asm[@]}"
fi
echo "$cases planted cases in this project, $bad not as expected"
[ $bad = 0 ]
