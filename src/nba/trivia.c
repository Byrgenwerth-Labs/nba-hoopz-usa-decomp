// trivia.c -- the trivia contest at the end of a game, behind its statistics: a question about basketball with two or four answers

#include "common.h"

static int select_question(void);
static void trivia_cursor_proc(int *null_args);
static void trivia_plaq_proc(int *null_args);

char trivia_tex_name[] = { "trivia.img" };
image_info_t triv_bar = {
    (char *) &trivia_tex_name, 256.0f, 35.0f, 0.0f, -35.0f, 0.001953125f, 0.9980469f, 0.30664062f, 0.43945312f,
    1.0f, 1.0f, 0
};
image_info_t triv_barb = {
    (char *) &trivia_tex_name, 256.0f, 35.0f, 0.0f, -35.0f, 0.001953125f, 0.9980469f, 0.44335938f, 0.5761719f,
    1.0f, 1.0f, 0
};
image_info_t wrong = {
    (char *) &trivia_tex_name, 76.0f, 78.0f, -11.0f, -66.0f, 0.001953125f, 0.29492188f, 0.001953125f, 0.30273438f,
    1.0f, 1.0f, 0
};
image_info_t correct = {
    (char *) &trivia_tex_name, 94.0f, 62.0f, -4.0f, -65.0f, 0.29882812f, 0.6621094f, 0.001953125f, 0.24023438f,
    1.0f, 1.0f, 0
};
image_info_t triv_bar2 = {
    (char *) &trivia_tex_name, 256.0f, 35.0f, 0.0f, -35.0f, 0.9980469f, 0.001953125f, 0.30664062f, 0.43945312f,
    1.0f, 1.0f, 0
};
image_info_t triv_barb2 = {
    (char *) &trivia_tex_name, 256.0f, 35.0f, 0.0f, -35.0f, 0.9980469f, 0.001953125f, 0.44335938f, 0.5761719f,
    1.0f, 1.0f, 0
};
short TrivQuesY[6] = { 333, 315, 296, 278, 259, 241 };
short TrivAnsY[4] = { 208, 177, 147, 117 };
short TrivAnsHighlightY[4] = { 213, 183, 153, 123 };
static int qnum = 0;                                       // the number of the question, 0 to 2999
static char szvalid_mc[] = "##";                           // the marks in a file with questions: a question with four answers, one with two (true or false), one that isn't used
static char szvalid_tf[] = "@@";
static char szinvalid[] = "!!";
static char szcorrect[] = "**";                            // the marks in the line with the answers: the right one, a wrong one
static char szincorrect[] = "~~";
static tmu_ram_texture_t trivia_textures_tbl[2] = {
    { "trivia.img", 0x4E36 },
    { NULL, 0 }
};
int triviatextblocker = 0;
unsigned char *TriviaFile = NULL;
static int allow_me;                                       // who may answer, a bit for each player
static int award_me;                                       // who was right, a bit for each player
static int anum;                                           // the number of the right answer
static int acnt;                                           // how many answers the question has, and how many it should have
static int amax;
static int pval;                                           // what the question is worth, 1 to 3
static char szq[350];
static char sza[350];
static char *pszq[6];                                      // the lines of the question, and the answers
static char *psza[4];
ostring_t *value_str;
unsigned char *TriviaFilePtr;
int TriviaSize;
static int testing;

/*
================
TFOPEN

Loads a file with questions into the memory. The three functions that follow read it from there. Always returns 1.
================
*/
TRIVIA_FILE TFOPEN(char *FileName, char *rw)
{
    TriviaSize = 0xA000;
    TriviaFilePtr = TriviaFile = memalign(64, TriviaSize);
    FS_LoadFile(FileName, (unsigned int *) TriviaFile);
    return 1;
}

/*
================
FSEEK

Goes to a place that is counted from the beginning, whatever origin says
================
*/
int FSEEK(TRIVIA_FILE stream, long offset, int origin)
{
    TriviaFilePtr = &TriviaFile[(int) offset];
    return 0;
}

/*
================
FERROR

Returns -1 when the place is outside of the file, else 0
================
*/
int FERROR(TRIVIA_FILE stream)
{
    if (TriviaFilePtr >= TriviaFile && TriviaFilePtr < TriviaFile + TriviaSize) {
        return 0;
    }
    return -1;
}

/*
================
FGETS

Copies the next line into String, without its end, and goes to the one behind it. Returns NULL at the end of the file. Nobody looks at n.
================
*/
char *FGETS(char *String, int n, TRIVIA_FILE stream)
{
    char *Str;

    Str = String;
    while (*TriviaFilePtr && *TriviaFilePtr != '\r') {
        if (FERROR(stream)) {
            return NULL;
        }
        *Str++ = *TriviaFilePtr++;
    }
    *Str = '\0';
    while (*TriviaFilePtr == '\0' || *TriviaFilePtr == '\r' || *TriviaFilePtr == '\n') {
        TriviaFilePtr++;
    }
    return String;
}

/*
================
trivia_contest_init

Chooses a question. Returns who may answer: 1 the first player, 2 the second, 3 both, and 0 when there is no question.
================
*/
int trivia_contest_init(void)
{
    triviatextblocker = 0;
    allow_me = 0;
    if (!select_question()) {
        return 0;
    }
    if (p_status & 7) {
        allow_me |= 1;
    }
    if (p_status & 0x38) {
        allow_me |= 2;
    }
    return allow_me;
}

/*
================
trivia_contest

Shows the question with its answers, lets those who may answer choose one, and lets the right one flash until somebody presses a button
or the time is up
================
*/
void trivia_contest(void)
{
    ostring_t *os_amax[4];
    sprite_info_t *psprite;
    float fw;
    float fx;
    int q_lcnt;
    int i_bw;
    int iw;
    int i;
    int j;
    char *psz1;
    char *psz2;
    char *psz3;
    char *psz4;

    draw_enable(0);
    if (load_textures_into_tmu(trivia_textures_tbl)) {
        draw_enable(1);
        goto done;
    }

    psprite = beginobj(&blank, 0.0f, 416.0f, 500.0f, 0x4E42);
    psprite->id = 1;
    psprite->h_scale = 1.17f;
    generate_sprite_verts(psprite);
    psprite->state.chroma_key_mode = 0;

    set_string_id(5);
    set_text_z_inc(0.01f);
    set_text_font(15);
    set_text_color(-1);
    set_text_position(20, 349, 40.1f);
    sprintf(str_buffer, "\033%djTRIVIA", 8);
    oputs(str_buffer);

    psz1 = szq;
    for (i = 0; i <= amax; i++) {
        while (*psz1) {
            if (*psz1 < 32 || *psz1 > 122) {
                *psz1 = ' ';
            }
            psz1++;
        }
        while (*--psz1 == ' ') {
            *psz1 = '\0';
        }
        if (i < 4) {
            psz1 = psza[i];
        }
    }

    set_string_id(1);
    set_text_z_inc(0.1f);
    set_text_font(8);
    set_text_color(-1);
    set_text_justification_mode(4);

    q_lcnt = 0;
    psz1 = szq;
    psz2 = psz1 + strlen(psz1);
    while (psz1 < psz2 && q_lcnt < 6) {
        psz3 = psz2;
        while (get_string_width(psz1) > 466.0f) {
            psz4 = psz3;
            do {
                psz3--;
            } while (psz3 > psz1 && *psz3 != ' ');
            if (psz1 == psz3) {
                psz3 = psz4;
                break;
            }
            *psz3 = '\0';
            *psz4 = ' ';
        }
        *psz2 = '\0';
        pszq[q_lcnt] = psz1;
        q_lcnt++;
        psz1 = psz3 + 1;
    }
    q_lcnt--;
    for (i = 0; i <= q_lcnt; i++) {
        set_text_position(28, TrivQuesY[i] - 20, 10.0f);
        sprintf(str_buffer, "%s", pszq[i]);
        oputs(str_buffer);
    }

    set_text_font(8);
    set_text_color(-256);
    set_text_justification_mode(4);
    i_bw = 0;
    for (i = 0; i < amax; i++) {
        iw = get_string_width(psza[i]);
        if (iw > i_bw) {
            i_bw = iw;
        }
    }
    iw = i_bw + 34;
    fx = 256.0f - iw / 2;
    fw = fx + (iw - i_bw) - 16.0f;
    for (i = 0; i < amax; i++) {
        set_text_position((int) fw, TrivAnsY[i], 2.0f);
        sprintf(str_buffer, "%s", psza[i]);
        os_amax[i] = oputs(str_buffer);
    }
    fx += 16.0f;

    if (HoopzGameMode != 5) {
        set_text_z_inc(0.01f);
        set_text_font(6);
        set_text_justification_mode(6);
        set_text_position(256, 70, 2.0f);
        sprintf(str_buffer, "\033%dcVALUE: \033%dc%d PTS", 0xFF00FF00, 0xFFFFFFFF, pval * 5);
        value_str = oputs(str_buffer);
    } else {
        value_str = NULL;
    }
    set_text_z_inc(0.0f);
    turn_transit_off(1);
    SetThickieInstructionText(1);

    for (i = 0; i < 6; i++) {
        if ((allow_me >> i) & 1) {
            qcreate("p_cur", 0xF88, trivia_cursor_proc, i, record_me & (1 << i), (int) fx, 0);
        }
    }
    snd_scall_bank(addition_bnk_str, 57, 110, 127, 0);
    draw_enable(1);

    exit_status = 0;
    award_me = 0;
    do {
        sleep(1);
    } while (exit_status);
    FreeThickieInstructionText();

    i = 0;
    {
        int cnt;
        int dly;
        int col;

        cnt = 40;
        dly = 0;
        col = os_amax[anum]->state.color;
        while (i < 228) {
            if (cnt && dly-- == 0) {
                col = col == 0xFFFF0000 ? -256 : 0xFFFF0000;
                os_amax[anum]->state.color = col;
                change_string_cc(os_amax[anum], col);
                change_alpha_cc(os_amax[anum], col);
                cnt--;
                dly = 2;
            }
            sleep(1);
            for (j = 0; j < 6; j++) {
                if ((allow_me >> j) & 1) {
                    if ((get_player_sw_close(j) & 0x70) && i > 60) {
                        goto done;
                    }
                }
            }
            i++;
        }
    }

done:                                                      // our name
    turn_transit_on();
    snd_stop_track(2);
    snd_set_reserved(35);
    draw_enable(0);
    killall(0xF88, -1);
    del1c(1, -1);
    del1c(0x250, -1);
    delete_multiple_strings(0, 0);
    delete_multiple_textures(0x4E42, -1);
}

/*
================
trivia_cursor_proc

The bar with which a player chooses his answer; its first argument is 0 for the first player, 1 for the second. It counts his points and
the attribute points that he gets for them, and writes the result on the screen when both have chosen.
================
*/
static void trivia_cursor_proc(int *null_args)
{
    sprite_info_t *psprite;
    sprite_info_t *psprite2;
    int pnum;
    int cur_answer;
    int cnt;
    int switches;
    int buttons;
    int i;
    int nSpinFrame;
    int bWinAttributePoint;

    cur_answer = 0;
    cnt = 0;
    bWinAttributePoint = 0;
    pnum = cur_proc->pargs[0];
    nSpinFrame = 0;

    if (pnum == 0) {
        psprite = beginobj(&triv_bar, 64.0f, TrivAnsHighlightY[0] + 4, 60.0f, 0x4E36);
        psprite2 = beginobj(spinimgs[0], 24.0f, TrivAnsHighlightY[0] + 12, 55.0f, 0x4E36);
    } else {
        psprite = beginobj(&triv_bar2, 64.0f, TrivAnsHighlightY[0] + 4, 58.0f, 0x4E36);
        psprite2 = beginobj(spinimgs[0], 448.0f, TrivAnsHighlightY[0] + 12, 55.0f, 0x4E36);
    }
    psprite->w_scale = 1.5f;
    psprite->h_scale = 1.0f;
    generate_sprite_verts(psprite);
    psprite->id = 1;
    psprite2->id = 1;

    exit_status |= 1 << pnum;

    while (1) {
        if (pnum == 0) {
            switches = get_joy_val_down(0) | get_joy_val_down(1) | get_joy_val_down(2);
            buttons = select_get_but_val_cur(0, 1, 0) | select_get_but_val_cur(1, 1, 0) | select_get_but_val_cur(2, 1, 0);
        } else {
            switches = get_joy_val_down(3) | get_joy_val_down(4) | get_joy_val_down(5);
            buttons = select_get_but_val_cur(3, 1, 0) | select_get_but_val_cur(4, 1, 0) | select_get_but_val_cur(5, 1, 0);
        }

        if (switches) {
            i = 0;
            if (switches == 1 && cur_answer > 0) {
                i = -1;
            } else if (switches == 2 && cur_answer < acnt - 1) {
                i = 1;
            }
            if (i) {
                cur_answer += i;
                psprite->y = TrivAnsHighlightY[cur_answer] + 4;
                generate_sprite_verts(psprite);
                psprite2->y = TrivAnsHighlightY[cur_answer] + 12;
                generate_sprite_verts(psprite2);
                snd_scall_bank(cursor_bnk_str, 14, 155, 127, 15);
            }
        }

        nSpinFrame++;
        if (nSpinFrame > 44) {
            nSpinFrame = 0;
        }
        change_img_tmu(psprite2, spinimgs[nSpinFrame], 0x4E36);

        if (buttons && cnt > 30) {
            snd_scall_bank(cursor_bnk_str, 27, 155, 127, 15);
            break;
        }
        cnt++;
        sleep(1);
    }

    change_img_tmu(psprite2, &spin001, 0x4E36);
    if (pnum == 0) {
        change_img_tmu(psprite, &triv_barb, 0x4E36);
    } else {
        change_img_tmu(psprite, &triv_barb2, 0x4E36);
    }
    exit_status &= ~(1 << pnum);

    if (cur_answer == anum) {
        if (HoopzGameMode != 5) {
            Conference.TotalTriviaPoints += pval;
            Conference.TriviaPoints += pval;
            if (Conference.TriviaPoints > 3) {
                Conference.TriviaPoints -= 4;
                Conference.AttributePoints++;
                bWinAttributePoint = 1;
            }
        }
        award_me |= 1 << pnum;
    }
    while (exit_status) {
        sleep(1);
    }

    if (value_str && (cur_answer == anum || bGameAttributePoint)) {
        delete_string(value_str);
        set_text_font(6);
        set_text_justification_mode(6);
        if (!triviatextblocker) {
            triviatextblocker = 1;
            if (bGameAttributePoint) {
                Conference.AttributePoints++;
            }
            if (bWinAttributePoint) {
                if (bGameAttributePoint) {
                    set_text_position(256, 62, 2.0f);
                    sprintf(str_buffer, "\033%dc3 GAMES WON - 5 BONUS POINTS EARNED!", 0xFF00FF00);
                    oputs(str_buffer);
                    set_text_position(256, 42, 2.0f);
                    sprintf(str_buffer, "\033%dc10 ATTRIBUTE POINTS AWARDED! TOTAL: \033%dc%d PTS", 0xFFFFFF00, 0xFFFFFFFF,
                            Conference.AttributePoints * 5);
                    oputs(str_buffer);
                } else {
                    set_text_position(256, 62, 2.0f);
                    sprintf(str_buffer, "\033%dcTOTAL TRIVIA POINTS: \033%dc%d PTS", 0xFF00FF00, 0xFFFFFFFF, Conference.TotalTriviaPoints * 5);
                    oputs(str_buffer);
                    set_text_position(256, 42, 2.0f);
                    sprintf(str_buffer, "\033%dc5 ATTRIBUTE POINTS AWARDED! TOTAL: \033%dc%d PTS", 0xFFFFFF00, 0xFFFFFFFF,
                            Conference.AttributePoints * 5);
                    oputs(str_buffer);
                }
            } else {
                if (bGameAttributePoint) {
                    set_text_position(256, 62, 2.0f);
                    sprintf(str_buffer, "\033%dc3 GAMES WON - 5 BONUS POINTS EARNED!", 0xFF00FF00);
                    oputs(str_buffer);
                    set_text_position(256, 42, 2.0f);
                    sprintf(str_buffer, "\033%dc5 ATTRIBUTE POINTS AWARDED! TOTAL: \033%dc%d PTS", 0xFFFFFF00, 0xFFFFFFFF,
                            Conference.AttributePoints * 5);
                    oputs(str_buffer);
                } else {
                    set_text_position(256, 50, 2.0f);
                    sprintf(str_buffer, "\033%dcTOTAL TRIVIA POINTS: \033%dc%d PTS", 0xFF00FF00, 0xFFFFFFFF, Conference.TotalTriviaPoints * 5);
                    oputs(str_buffer);
                }
            }
        }
    }

    qcreate("p_cur", 0xF88, trivia_plaq_proc, pnum, cur_answer, 0, 0);
    die(0);
}

/*
================
trivia_plaq_proc

Puts the picture for right or wrong beside the answer that a player has chosen. Its arguments are the player and the number of his answer.
================
*/
static void trivia_plaq_proc(int *null_args)
{
    int pnum;
    int ans;

    pnum = cur_proc->pargs[0];
    ans = cur_proc->pargs[1];
    if (ans == anum) {
        beginobj(&correct, pnum == 0 ? 20.0f : 422.0f, TrivAnsHighlightY[ans] + 31, 2.0f, 0x4E36);
    } else {
        beginobj(&wrong, pnum == 0 ? 20.0f : 422.0f, TrivAnsHighlightY[ans] + 20, 2.0f, 0x4E36);
    }
    snd_scall_bank(cursor_bnk_str, 36, 255, 127, 15);
    die(0);
}

/*
================
test_trivia_contest

Runs a contest at once, for trying it out. Nothing calls it, and it looks at neither of its parameters.
================
*/
void test_trivia_contest(int min, int max)
{
    record_me = 0;
    game_info.game_quarter = 4;
    {
        int gs;

        gs = game_info.game_state;
        game_info.game_state = 4;
        testing = 1;
        p_status = 9;
        bGameAttributePoint = 1;
        HoopzGameMode = 2;
        if (trivia_contest_init()) {
            trivia_contest();
        }
        game_info.game_state = gs;
        testing = 0;
    }
}
