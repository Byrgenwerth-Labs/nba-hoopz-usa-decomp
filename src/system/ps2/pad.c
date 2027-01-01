// pad.c -- the controllers: up to eight on two multitaps, their start, and their buttons in every frame

#include "common.h"

static int pad_button_read(TSLOTDATA *pSlot);
static int attach_controller(TSLOTDATA *pSlot);
static unsigned char mes_state[40];
static unsigned char mes_rpcstate[40];
static unsigned char mes_data1[80];
static unsigned char mes_data2[80];
static TSLOTDATA tSlot[8];
u_int Gpaddata;
u_int anrx;
u_int anry;
u_int anlx;
u_int anly;
int PSPadData[8];

/*
================
pad_button_read

Reads the buttons and sticks of one controller into Gpaddata, anrx, anry, anlx and anly. Returns the byte that says what kind it is, 0 when nothing came.
================
*/
static int pad_button_read(TSLOTDATA *pSlot)
{
    int i;
    int term_id;
    unsigned char rdata[32];
    unsigned short paddata;

    term_id = 0;

    if (scePadRead(pSlot->port, pSlot->slot, rdata) == 0) {
        return 0;
    }

    Gpaddata = 0;
    anrx = anry = anlx = anly = 0;

    if (rdata[0] == 0) {
        // a 0 for each button that is pressed
        paddata = ~((rdata[2] << 8) | rdata[3]);
        Gpaddata = paddata;

        if (pSlot->term_id >> 4 == 7) {
            anrx = rdata[4];
            anry = rdata[5];
            anlx = rdata[6];
            anly = rdata[7];
        }

        for (i = 0; i < 8; i++) {
            sprintf(mes_data1 + strlen(mes_data1), "%02x ", rdata[i]);
        }
        for (i = 8; i < 16; i++) {
            sprintf(mes_data2 + strlen(mes_data2), "%02x ", rdata[i]);
        }

        pSlot->pad = paddata & ~pSlot->rpad;
        pSlot->rpad = paddata;

        term_id = pSlot->term_id = rdata[1];
    }

    return term_id;
}

/*
================
attach_controller

Takes one controller a step further: finds out what is plugged in, switches it to analog and pressure-sensitive buttons if it can do that, and then reads its buttons.
Returns the step, 99 when it is ready.
================
*/
static int attach_controller(TSLOTDATA *pSlot)
{
    int i;
    int id;
    int exid;
    int state;
    int phase;
    int term_id;
    int port;
    int slot;

    port = pSlot->port;
    slot = pSlot->slot;
    phase = pSlot->phase;

    state = scePadGetState(port, slot);
    scePadStateIntToStr(state, mes_state);
    if (state == scePadStateDiscon) {
        phase = 0;
    }

    strcpy(mes_data1, "");
    strcpy(mes_data2, "");

    switch (phase) {
    case 0:
        if (state != scePadStateStable && state != scePadStateFindCTP1) {
            break;
        }

        id = scePadInfoMode(port, slot, InfoModeCurID, 0);
        if (id == 0) {
            break;
        }
        exid = scePadInfoMode(port, slot, InfoModeCurExID, 0);
        if (exid > 0) {
            if (exid < 100 && id != exid) {
                printf("ID:%d ExID:%d [%d][%d]\n", id, exid, port, slot);
            }
            id = exid;
        }

        switch (id) {
        case 4:                                     // digital buttons
            phase = 40;
            break;
        case 7:                                     // with analog sticks
            phase = 70;
            break;
        default:
            printf("EEK\n");
            break;
        }
        break;
    case 40:
        if (scePadInfoMode(port, slot, InfoModeCurExID, 0) == 0) {
            phase = 99;
            break;
        }
        phase++;
    case 41:
        if (scePadSetMainMode(port, slot, 1, 3) == 0) {
            printf("MainMode faild\n");
            break;
        }
        phase++;
    case 42:
        if (scePadGetReqState(port, slot) == scePadReqStateFaild) {
            phase--;
        }
        if (scePadGetReqState(port, slot) == scePadReqStateComplete) {
            phase = 0;
        }
        break;
    case 70:
        if (scePadInfoAct(port, slot, -1, 0) == 0) {
            phase = 99;
        }

        // which byte of act_direct belongs to which of the two motors
        for (i = 0; i < 6; i++) {
            pSlot->act_align[i] = 0xFF;
        }
        pSlot->act_align[0] = 0;
        pSlot->act_align[1] = 1;
        if (scePadSetActAlign(port, slot, pSlot->act_align) == 0) {
            printf("ActAlign faild\n");
            break;
        }
        phase++;
        if (scePadGetReqState(port, slot) != scePadReqStateBusy) {
            printf("ACT ALIGN WARRNING\n");
        }
        break;
    case 71:
        if (scePadGetReqState(port, slot) == scePadReqStateFaild) {
            phase--;
        }
        if (scePadGetReqState(port, slot) == scePadReqStateComplete) {
            phase++;
        }
        break;
    case 72:
        if (scePadInfoPressMode(port, slot) == 0) {
            pSlot->rterm_id = 0;
            phase = 99;
            break;
        }
        phase = 76;
    case 76:
        if (scePadEnterPressMode(port, slot) == 0) {
            printf("EnterPressMode Faild\n");
            phase = 72;
            break;
        }
        phase++;
        if (scePadGetReqState(port, slot) != scePadReqStateBusy) {
            printf("EnterPressMode WARRNING\n");
        }
        break;
    case 77:
        if (scePadGetReqState(port, slot) == scePadReqStateFaild) {
            phase--;
        }
        if (scePadGetReqState(port, slot) == scePadReqStateComplete) {
            phase++;
        }
        break;
    case 78:
        phase = 99;
        break;
    default:
        if (state == scePadStateStable || state == scePadStateFindCTP1) {
            pSlot->iscon = 1;
            term_id = pad_button_read(pSlot);

            // another kind than before: begin anew
            if (term_id > 0 && pSlot->rterm_id != 0 && term_id != pSlot->rterm_id) {
                pSlot->rterm_id = 0;
                phase = 0;
            }
            if (term_id > 0) {
                pSlot->rterm_id = term_id;
            }
        }
        break;
    }

    scePadReqIntToStr(scePadGetReqState(port, slot), mes_rpcstate);

    pSlot->phase = phase;
    return phase;
}

int IsMultiTap0 = 0;
int IsMultiTap1 = 0;
int NumControllers = 0;

/*
================
open_controller

Opens a place for a controller and clears what is known of it. Nobody looks at what it returns: that it returns something is certain, the numbers are a guess.
================
*/
static int open_controller(TSLOTDATA *pSlot, int port, int slot)            // our name
{
    int i;

    if (scePadPortOpen(port, slot, pSlot->pad_dma_buf) == 0) {
        printf("ERROR: scePadPortOpen\n");
        return 0;
    }

    for (i = 0; i < 6; i++) {
        pSlot->act_direct[i] = 0;
    }

    pSlot->port = port;
    pSlot->slot = slot;
    pSlot->rterm_id = 0;
    pSlot->phase = 0;
    return 1;
}

/*
================
PadInit

Finds out where multitaps are plugged in and opens a place for each controller that there can be then: two, five or eight
================
*/
void PadInit(void)
{
    sceMtapInit();
    sceMtapPortOpen(0);
    if (sceMtapGetConnection(0) == 1) {
        IsMultiTap0 = 1;
    }
    if (IsMultiTap0 == 0) {
        sceMtapPortClose(0);
    }
    sceMtapPortOpen(1);
    if (sceMtapGetConnection(1) == 1) {
        IsMultiTap1 = 1;
    }
    if (IsMultiTap1 == 0) {
        sceMtapPortClose(1);
    }

    scePadInit(0);
    if (IsMultiTap0 == 0 && IsMultiTap1 == 0) {
        open_controller(&tSlot[0], 0, 0);
        open_controller(&tSlot[1], 1, 0);

        attach_controller(&tSlot[0]);
        attach_controller(&tSlot[1]);

        NumControllers = 2;
    } else if (IsMultiTap0 && !IsMultiTap1) {
        open_controller(&tSlot[0], 0, 0);
        open_controller(&tSlot[1], 0, 1);
        open_controller(&tSlot[2], 0, 2);
        open_controller(&tSlot[3], 0, 3);
        open_controller(&tSlot[4], 1, 0);

        attach_controller(&tSlot[0]);
        attach_controller(&tSlot[1]);
        attach_controller(&tSlot[2]);
        attach_controller(&tSlot[3]);
        attach_controller(&tSlot[4]);

        NumControllers = 5;
    } else if (!IsMultiTap0 && IsMultiTap1) {
        open_controller(&tSlot[0], 0, 0);
        open_controller(&tSlot[1], 1, 0);
        open_controller(&tSlot[2], 1, 1);
        open_controller(&tSlot[3], 1, 2);
        open_controller(&tSlot[4], 1, 3);

        attach_controller(&tSlot[0]);
        attach_controller(&tSlot[1]);
        attach_controller(&tSlot[2]);
        attach_controller(&tSlot[3]);
        attach_controller(&tSlot[4]);

        NumControllers = 5;
    } else if (IsMultiTap0 && IsMultiTap1) {
        open_controller(&tSlot[0], 0, 0);
        open_controller(&tSlot[1], 0, 1);
        open_controller(&tSlot[2], 0, 2);
        open_controller(&tSlot[3], 0, 3);
        open_controller(&tSlot[4], 1, 0);
        open_controller(&tSlot[5], 1, 1);
        open_controller(&tSlot[6], 1, 2);
        open_controller(&tSlot[7], 1, 3);

        attach_controller(&tSlot[0]);
        attach_controller(&tSlot[1]);
        attach_controller(&tSlot[2]);
        attach_controller(&tSlot[3]);
        attach_controller(&tSlot[4]);
        attach_controller(&tSlot[5]);
        attach_controller(&tSlot[6]);
        attach_controller(&tSlot[7]);

        NumControllers = 8;
    }
}

/*
================
PadExit

Closes what PadInit() has opened
================
*/
void PadExit(void)
{
    if (IsMultiTap0 == 0 && IsMultiTap1 == 0) {
        scePadPortClose(0, 0);
        scePadPortClose(1, 0);
    } else if (IsMultiTap0 && !IsMultiTap1) {
        scePadPortClose(0, 0);
        scePadPortClose(0, 1);
        scePadPortClose(0, 2);
        scePadPortClose(0, 3);
        scePadPortClose(1, 0);
    } else if (!IsMultiTap0 && IsMultiTap1) {
        scePadPortClose(0, 0);
        scePadPortClose(1, 0);
        scePadPortClose(1, 1);
        scePadPortClose(1, 2);
        scePadPortClose(1, 3);
    } else if (IsMultiTap0 && IsMultiTap1) {
        scePadPortClose(0, 0);
        scePadPortClose(0, 1);
        scePadPortClose(0, 2);
        scePadPortClose(0, 3);
        scePadPortClose(1, 0);
        scePadPortClose(1, 1);
        scePadPortClose(1, 2);
        scePadPortClose(1, 3);
    }

    scePadEnd();
}

int SelectPressed = 0;

/*
================
PadRead

Reads all controllers. PSPadData gets a bit for each button that is pressed (PAD_...); the left stick counts as the four arrows.
================
*/
void PadRead(void)
{
    u_int paddata;
    int i;

    SelectPressed = 0;
    for (i = 0; i < 8; i++) {
        PSPadData[i] = 0;
    }

    for (i = 0; i < NumControllers; i++) {
        if (attach_controller(&tSlot[i]) == 99) {
            paddata = Gpaddata;

            if (tSlot[i].term_id >> 4 == 7) {
                if (anlx < 96) {
                    PSPadData[i] |= PAD_LEFT;
                }
                if (anlx > 160) {
                    PSPadData[i] |= PAD_RIGHT;
                }
                if (anly < 96) {
                    PSPadData[i] |= PAD_UP;
                }
                if (anly > 160) {
                    PSPadData[i] |= PAD_DOWN;
                }
            }

            if (paddata & SCE_PADstart) {
                PSPadData[i] |= PAD_START;
            }

            if (paddata & SCE_PADLdown) {
                PSPadData[i] |= PAD_DOWN;
            }
            if (paddata & SCE_PADLup) {
                PSPadData[i] |= PAD_UP;
            }
            if (paddata & SCE_PADLright) {
                PSPadData[i] |= PAD_RIGHT;
            }
            if (paddata & SCE_PADLleft) {
                PSPadData[i] |= PAD_LEFT;
            }

            if (paddata & SCE_PADRdown) {
                PSPadData[i] |= PAD_CROSS;
            }
            if (paddata & SCE_PADRup) {
                PSPadData[i] |= PAD_TRIANGLE;
            }
            if (paddata & SCE_PADRright) {
                PSPadData[i] |= PAD_CIRCLE;
            }
            if (paddata & SCE_PADRleft) {
                PSPadData[i] |= PAD_SQUARE;
            }

            if (paddata & SCE_PADselect) {
                SelectPressed = 1;
            }
            if (paddata & SCE_PADL1) {
                PSPadData[i] |= PAD_L1;
            }
            if (paddata & SCE_PADL2) {
                PSPadData[i] |= PAD_L2;
            }
            if (paddata & SCE_PADR1) {
                PSPadData[i] |= PAD_R1;
            }
            if (paddata & SCE_PADR2) {
                PSPadData[i] |= PAD_R2;
            }
        } else {
            tSlot[i].iscon = 0;
        }
    }
}

/*
================
SY_PerGetData

Returns the buttons of controller `i` that are pressed, PAD_...
================
*/
int SY_PerGetData(int i)
{
    if (i >= NumControllers) {
        return 0;
    }
    return PSPadData[i];
}

/*
================
SY_PerGetStatus

Returns whether controller `DevIdx` is plugged in
================
*/
long SY_PerGetStatus(int DevIdx)
{
    if (DevIdx >= NumControllers) {
        return 0;
    }
    return tSlot[DevIdx].iscon;
}
