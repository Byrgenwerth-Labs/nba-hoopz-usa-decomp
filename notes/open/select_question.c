// select_question (nba/trivia.c, 2632 bytes): 23 of 658 instructions differ
/*
OPEN: all of them in registers around one address. Where the number of the question is read, the original loads the address of szq into $v0, takes the first two tests from there (2($v0)) and gets cp1 as
$v0 + 2; here cp1 is loaded with it at once and then raised by 2, and the registers of the next forty instructions move with it. There are as
many instructions as in the original; two loads stand in another order, and two branches are `beqz` and `bne` instead of `beql` and `bnel`.
Tried, by hand and with 130 random combinations: cp1 = &szq[2] (36 of 658; the address of szq + 2 is one number then), a second pointer (36), an index in num (19, but two instructions more, and two
blocks stand elsewhere); four forms of the loop over the blanks, six of the one over the digits, three of the test behind them; FGETS() with its result in cp1; the third mark tested both ways.
The loop over the marks "**" and "~~" and the choice of the file are proven: with `break` instead of `continue` there 77 instructions differ, with `while (fc)` instead of `do` 134.
szq pointer at 867. Two single increments tie, using cp1 from the marker checks gives 28.
*/
/*
================
select_question

Draws a question by chance and reads it out of its file; there are up to 30 files (Q00.TXT to Q29.TXT) with a hundred questions each.
Its answers get a new order. A question that is missing or can't be read is replaced by another one of its file, a file without a good
question by another file. Returns 0 when there is none at all.
================
*/
static int select_question(void)
{
    int fnum;
    int fc;
    int qc;
    int ival[100];
    char fail[30];
    char szfn[13];
    TRIVIA_FILE stream;                                    // our name

    anum = 0;
    acnt = 0;
    amax = -1;
    for (fc = 0; fc < 30; fc++) {
        fail[fc] = 0;
    }

    do {
        do {
            qnum = _convrandrng(3000);
            fnum = qnum / 100;
        } while (fail[fnum]);

        if (sprintf(szfn, "Q%02d.TXT", fnum) && (stream = TFOPEN(szfn, "r"))) {
            FSEEK(stream, 4, 0);
            for (qc = 0; qc < 100; qc++) {
                ival[qc] = 0;
            }

            do {
                char *cp1;
                char *cp2;
                int num;

                num = -1;
                acnt = 0;
                if (ival[qnum % 100]) {
                    qnum = -1;
                    for (num = _convrandrng(qc); num >= 0; num--) {
                        do {
                            qnum++;
                        } while (ival[qnum]);
                    }
                    qnum += fnum * 100;
                }

                if (FGETS(szq, sizeof(szq), stream)) {
                    if (!strncmp(szq, szvalid_mc, 2)) {
                        amax = 4;
                    } else if (!strncmp(szq, szvalid_tf, 2)) {
                        amax = 2;
                    } else {
                        if (strncmp(szq, szinvalid, 2)) {
                            continue;
                        }
                        amax = -1;
                    }

                    cp1 = szq;
                    cp1 += 2;
                    num = 0;
                    while (*cp1 == ' ' || *cp1 == '\t') {
                        cp1++;
                    }
                    while (*cp1 >= '0' && *cp1 <= '9') {
                        num = num * 10 + (*cp1++ - '0');
                    }
                    num--;
                    if (num != qnum) {
                        continue;
                    }

                    if (amax > 0) {
                        if (FGETS(szq, sizeof(szq), stream) && FGETS(sza, sizeof(sza), stream)) {
                            cp1 = strstr(sza, szcorrect);
                            if (cp1) {
                                cp1 += 2;
                                if (!strstr(cp1, szcorrect)) {
                                    cp2 = sza;
                                    num = 0;
                                    do {
                                        cp2 = strstr(cp2, szincorrect);
                                        if (cp1 && (acnt + 1 == amax || cp1 < cp2)) {
                                            num = 2;
                                            cp2 = cp1;
                                            cp1 = NULL;
                                            anum = acnt;
                                        } else if (cp2) {
                                            cp2 += 2;
                                            num = 2;
                                        } else {
                                            continue;
                                        }
                                        while (num) {
                                            cp2[-num] = '\0';
                                            num--;
                                        }
                                        psza[acnt++] = cp2;
                                    } while (cp2 && acnt < amax);

                                    if (acnt == amax) {
                                        if (acnt == 2) {
                                            cp1 = psza[0];
                                            while (*cp1 != 'T' && *cp1 != 't' && *cp1 != 'F' && *cp1 != 'f' && *cp1) {
                                                cp1++;
                                            }
                                            if (*cp1 == 'F' || *cp1 == 'f') {
                                                cp1 = psza[0];
                                                psza[0] = psza[1];
                                                psza[1] = cp1;
                                                anum ^= 1;
                                            }
                                        } else {
                                            char *pszb[4];
                                            char c[4];
                                            int ac;
                                            int ix;

                                            ac = acnt;
                                            ix = _convrandrng(ac);
                                            while (ac--) {
                                                cp1 = psza[ac];
                                                pszb[ac] = cp1;
                                                while (*cp1 == ' ' || *cp1 == '\t') {
                                                    cp1++;
                                                }
                                                c[ac] = *cp1;
                                            }
                                            while (++ac < amax) {
                                                cp1 = pszb[ix];
                                                psza[ac] = cp1;
                                                while (*cp1 == ' ' || *cp1 == '\t') {
                                                    cp1++;
                                                }
                                                *cp1 = c[ac];
                                                if (ix == 0) {
                                                    anum = ac;
                                                }
                                                ix = (ix + 1) % amax;
                                            }
                                        }
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }

                ival[qnum % 100] = num == qnum && amax < 0 ? 1 : 2;
                TriviaFilePtr = TriviaFile;
                qc--;
            } while (!FERROR(stream) && qc);

            free(TriviaFile);
            TriviaFile = NULL;
            if (acnt == amax) {
                break;
            }
        }
        fail[fnum] = 1;
        fc--;
    } while (fc);
    if (!fc) {
        return 0;
    }

    pval = ((qnum % 5 & 6) >> 1) + 1;
    return 1;
}
