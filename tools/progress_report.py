"""progress_report.py [--version | FILE] writes an objdiff v2 report without the game.

Game code uses the same C functions as status_chart.py. Libraries use named.py's
results. The original assembly is measured separately by compare.py --assembly.
Only link.py --write can establish which entire objects match.
"""
import json, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import status_chart as chart

COUNT = re.compile(r'([0-9,]+) of ([0-9,]+) instructions')


def version():
    with open(chart.path('config', 'game.json'), encoding='utf-8') as f:
        return json.load(f)['exe']


def nearly(name, draft):
    """Estimate similarity from the draft header. An open function never gets 100%."""
    with open(chart.path('notes', 'open', draft), encoding='utf-8') as f:
        if draft != name + '.c':
            return 99.99 if re.search(r'\b' + re.escape(name) + r' matches all \d+ instructions', f.read()) else 0
        header = f.readline() + f.readline()
    if '0 of all instructions differ' in header:
        return 99.99
    m = COUNT.search(header)
    if not m:
        return 0
    different, total = (int(value.replace(',', '')) for value in m.groups())
    return min(99.99, max(0, 100 * (1 - different / total)))


def measures(functions, units, linked, percent=lambda part, whole: round(100 * part / whole, 4) if whole else 0):
    size, done = sum(f['bytes'] for f in functions), [f for f in functions if f['percent'] == 100]
    code = sum(f['bytes'] for f in done)
    return {'fuzzy_match_percent': percent(sum(f['bytes'] * f['percent'] / 100 for f in functions), size),
            'total_code': str(size), 'matched_code': str(code), 'matched_code_percent': percent(code, size),
            'total_functions': len(functions), 'matched_functions': len(done),
            'matched_functions_percent': percent(len(done), len(functions)),
            'complete_code': str(sum(f['bytes'] for f in linked)), 'complete_code_percent': percent(sum(f['bytes'] for f in linked), size),
            'total_units': units, 'complete_units': len({f['file'] for f in linked})}


def report():
    rows, drafts = chart.functions(), chart.drafts()
    names = {int(r['address'], 16): r['name'] for r in chart.table('functions.csv')}
    whole = {r['file'] for r in chart.table('linked.csv') if r['linked'] == 'yes'}
    files = {}

    def add(kind, source, name, address, size, right):
        files.setdefault((kind, source), []).append(
            dict(name=name, address=address, bytes=size, percent=right, file=source))

    for address, size, file, state in rows:
        name = names[address]
        add('game', 'src/' + file, name, address, size, 100 if state == 'matched' else nearly(name, drafts[name]))
    for r in chart.table('named.csv'):
        right = 100 if r['state'] == 'match' else min(99.99, float(r['right'] or 0))
        add('library', r['file'], r['name'], int(r['address'], 16), int(r['size']), right)

    units, linked = [], []
    kinds = {'game': [], 'library': []}
    counts = dict.fromkeys(kinds, 0)
    for (kind, source), functions in sorted(files.items()):
        complete = kind == 'game' and source[4:] in whole and all(f['percent'] == 100 for f in functions)
        if complete:
            linked.extend(functions)
        kinds[kind].extend(functions)
        counts[kind] += 1
        listed = [{'name': f['name'], 'size': str(f['bytes']), 'fuzzy_match_percent': round(f['percent'], 4),
                   'metadata': {'virtual_address': str(f['address'])}} for f in functions]
        name = os.path.splitext(source.split('/', 1)[1])[0]
        units.append({'name': ('libraries/' if kind == 'library' else '') + name,
                      'measures': measures(functions, 1, functions if complete else []), 'functions': listed,
                      'metadata': {'complete': complete, 'source_path': source, 'progress_categories': [kind]}})
    categories = [{'id': k, 'name': label, 'measures': measures(kinds[k], counts[k], linked if k == 'game' else [])}
                  for k, label in [('game', 'Game code'), ('library', 'Libraries')]]
    return {'version': 2, 'measures': measures(kinds['game'] + kinds['library'], len(units), linked),
            'units': units, 'categories': categories}


if __name__ == '__main__':
    if sys.argv[1:] == ['--version']:
        print(version())
    elif len(sys.argv) == 2:
        os.makedirs(os.path.dirname(os.path.abspath(sys.argv[1])), exist_ok=True)
        done = report()
        with open(sys.argv[1], 'w', encoding='utf-8', newline='\n') as f:
            json.dump(done, f, separators=(',', ':'))
        m = done['measures']
        print(f"{version()}: libraries included: {m['matched_functions']} of {m['total_functions']} functions, "
              f"{m['matched_code']} of {m['total_code']} bytes; linked: {m['complete_units']} of {m['total_units']} files, {m['complete_code']} bytes")
    else:
        sys.exit(__doc__)
