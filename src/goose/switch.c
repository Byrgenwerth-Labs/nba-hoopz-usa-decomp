// switch.c -- the buttons and sticks of the six players, in the form that the arcade game had them

#include "common.h"

static void null_sw_handler(int sig, int id);

unsigned char Convert49Way[7][7] = {                       // the place on the grid of 7 by 7 by row and column. The nine in the middle count as 24, the stick at rest.
    { 0, 1, 2, 3, 4, 5, 6 },
    { 7, 8, 9, 10, 11, 12, 13 },
    { 14, 15, 24, 24, 24, 19, 20 },
    { 21, 22, 24, 24, 24, 26, 27 },
    { 28, 29, 24, 24, 24, 33, 34 },
    { 35, 36, 37, 38, 39, 40, 41 },
    { 42, 43, 44, 45, 46, 47, 48 }
};
unsigned char PX_stuck_psw[6];                             // In all of these a 0 stands for something that is pressed, but for close
unsigned char PX_sw_FIFO[6][2];                           // BUG: used as [2][6]. The older state of one player stands where the newer one of the player two places on does.
unsigned char PX_sw_cur[6];
unsigned char PX_sw_close[6];
unsigned char PX_sw_open[6];
unsigned char PX_xxsw_cur[6];
unsigned char PXbut_sw_FIFO[6][2];                        // BUG: the same
unsigned char PXbut_sw_cur[6];
unsigned char PXbut_sw_close[6];
unsigned char PXbut_sw_open[6];
static int dip_coin_FIFO[2];
static int dip_coin_cur;
static int dip_coin_close;
static int dip_coin_open;
static void (*p123456sw_func[32])();
static void (*dcsw_func[32])();

/*
================
_ioctl

Reads the pads the way the board of the arcade game was read: a bit is 0 as long as something is pressed. Type 0 to 5 is one player: the directions, four buttons, and from bit 16 on the
place of the stick on a grid of 7 by 7. 6 to 8 are two players each, 9 to 14 the buttons of one player with the names of the PlayStation, 15 the start buttons of all six.
================
*/
int _ioctl(int Type)
{
    ARCADE_SWITCH *Switch[6];
    int Result;
    int Res;
    int i;

    Result = 0;
    Res = 0;
    for (i = 0; i < 6; i++) {
        Switch[i] = &ArcadeSwitches[ArcadeJoyRemap[i]];
    }

    switch (Type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (Switch[Type]->Up) {
            Res |= 0x1;
        }
        if (Switch[Type]->Down) {
            Res |= 0x2;
        }
        if (Switch[Type]->Left) {
            Res |= 0x4;
        }
        if (Switch[Type]->Right) {
            Res |= 0x8;
        }
        if (Switch[Type]->Buttons[0]) {
            Res |= 0x10;
        }
        if (Switch[Type]->Buttons[1]) {
            Res |= 0x20;
        }
        if (Switch[Type]->Buttons[2]) {
            Res |= 0x40;
        }
        if (Switch[Type]->Buttons[3]) {
            Res |= 0x80;
        }
        Res = ~Res & 0xFFFF;
        Res |= Convert49Way[(Switch[Type]->YAxis & 0xFF) / 42][(Switch[Type]->XAxis & 0xFF) / 42] << 16;
        Result = Res;
        break;

    case 6:
        if (Switch[0]->Up) {
            Res |= 0x1;
        }
        if (Switch[0]->Down) {
            Res |= 0x2;
        }
        if (Switch[0]->Left) {
            Res |= 0x4;
        }
        if (Switch[0]->Right) {
            Res |= 0x8;
        }
        if (Switch[0]->Buttons[0]) {
            Res |= 0x10;
        }
        if (Switch[0]->Buttons[1]) {
            Res |= 0x20;
        }
        if (Switch[0]->Buttons[2]) {
            Res |= 0x40;
        }
        if (Switch[0]->Buttons[3]) {
            Res |= 0x80;
        }
        if (Switch[1]->Up) {
            Res |= 0x100;
        }
        if (Switch[1]->Down) {
            Res |= 0x200;
        }
        if (Switch[1]->Left) {
            Res |= 0x400;
        }
        if (Switch[1]->Right) {
            Res |= 0x800;
        }
        if (Switch[1]->Buttons[0]) {
            Res |= 0x1000;
        }
        if (Switch[1]->Buttons[1]) {
            Res |= 0x2000;
        }
        if (Switch[1]->Buttons[2]) {
            Res |= 0x4000;
        }
        if (Switch[1]->Buttons[3]) {
            Res |= 0x8000;
        }
        Res = ~Res & 0xFFFF;
        Res |= Convert49Way[(Switch[0]->YAxis & 0xFF) / 42][(Switch[0]->XAxis & 0xFF) / 42] << 16;
        Res |= Convert49Way[(Switch[1]->YAxis & 0xFF) / 42][(Switch[1]->XAxis & 0xFF) / 42] << 24;
        Result = Res;
        break;

    case 7:
        if (Switch[2]->Up) {
            Res |= 0x1;
        }
        if (Switch[2]->Down) {
            Res |= 0x2;
        }
        if (Switch[2]->Left) {
            Res |= 0x4;
        }
        if (Switch[2]->Right) {
            Res |= 0x8;
        }
        if (Switch[2]->Buttons[0]) {
            Res |= 0x10;
        }
        if (Switch[2]->Buttons[1]) {
            Res |= 0x20;
        }
        if (Switch[2]->Buttons[2]) {
            Res |= 0x40;
        }
        if (Switch[2]->Buttons[3]) {
            Res |= 0x80;
        }
        if (Switch[3]->Up) {
            Res |= 0x100;
        }
        if (Switch[3]->Down) {
            Res |= 0x200;
        }
        if (Switch[3]->Left) {
            Res |= 0x400;
        }
        if (Switch[3]->Right) {
            Res |= 0x800;
        }
        if (Switch[3]->Buttons[0]) {
            Res |= 0x1000;
        }
        if (Switch[3]->Buttons[1]) {
            Res |= 0x2000;
        }
        if (Switch[3]->Buttons[2]) {
            Res |= 0x4000;
        }
        if (Switch[3]->Buttons[3]) {
            Res |= 0x8000;
        }
        Res = ~Res & 0xFFFF;
        Res |= Convert49Way[(Switch[2]->YAxis & 0xFF) / 42][(Switch[2]->XAxis & 0xFF) / 42] << 16;
        Res |= Convert49Way[(Switch[3]->YAxis & 0xFF) / 42][(Switch[3]->XAxis & 0xFF) / 42] << 24;
        Result = Res;
        break;

    case 8:
        if (Switch[4]->Up) {
            Res |= 0x1;
        }
        if (Switch[4]->Down) {
            Res |= 0x2;
        }
        if (Switch[4]->Left) {
            Res |= 0x4;
        }
        if (Switch[4]->Right) {
            Res |= 0x8;
        }
        if (Switch[4]->Buttons[0]) {
            Res |= 0x10;
        }
        if (Switch[4]->Buttons[1]) {
            Res |= 0x20;
        }
        if (Switch[4]->Buttons[2]) {
            Res |= 0x40;
        }
        if (Switch[4]->Buttons[3]) {
            Res |= 0x80;
        }
        if (Switch[5]->Up) {
            Res |= 0x100;
        }
        if (Switch[5]->Down) {
            Res |= 0x200;
        }
        if (Switch[5]->Left) {
            Res |= 0x400;
        }
        if (Switch[5]->Right) {
            Res |= 0x800;
        }
        if (Switch[5]->Buttons[0]) {
            Res |= 0x1000;
        }
        if (Switch[5]->Buttons[1]) {
            Res |= 0x2000;
        }
        if (Switch[5]->Buttons[2]) {
            Res |= 0x4000;
        }
        if (Switch[5]->Buttons[3]) {
            Res |= 0x8000;
        }
        Res = ~Res & 0xFFFF;
        Res |= Convert49Way[(Switch[4]->YAxis & 0xFF) / 42][(Switch[4]->XAxis & 0xFF) / 42] << 16;
        Res |= Convert49Way[(Switch[5]->YAxis & 0xFF) / 42][(Switch[5]->XAxis & 0xFF) / 42] << 24;
        Result = Res;
        break;

    case 9:
        if (!Switch[0]->Start) {
            if (Switch[0]->CrossButton) {
                Res |= 0x10;
            }
            if (Switch[0]->TriangleButton) {
                Res |= 0x20;
            }
            if (Switch[0]->SquareButton) {
                Res |= 0x40;
            }
            if (Switch[0]->CircleButton) {
                Res |= 0x80;
            }
        }
        Res = ~Res & 0xFFFF;
        Result = Res;
        break;

    case 10:
        if (!Switch[1]->Start) {
            if (Switch[1]->CrossButton) {
                Res |= 0x10;
            }
            if (Switch[1]->TriangleButton) {
                Res |= 0x20;
            }
            if (Switch[1]->SquareButton) {
                Res |= 0x40;
            }
            if (Switch[1]->CircleButton) {
                Res |= 0x80;
            }
        }
        Res = ~Res & 0xFFFF;
        Result = Res;
        break;

    case 11:
        if (!Switch[2]->Start) {
            if (Switch[2]->CrossButton) {
                Res |= 0x10;
            }
            if (Switch[2]->TriangleButton) {
                Res |= 0x20;
            }
            if (Switch[2]->SquareButton) {
                Res |= 0x40;
            }
            if (Switch[2]->CircleButton) {
                Res |= 0x80;
            }
        }
        Res = ~Res & 0xFFFF;
        Result = Res;
        break;

    case 12:
        if (!Switch[3]->Start) {
            if (Switch[3]->CrossButton) {
                Res |= 0x10;
            }
            if (Switch[3]->TriangleButton) {
                Res |= 0x20;
            }
            if (Switch[3]->SquareButton) {
                Res |= 0x40;
            }
            if (Switch[3]->CircleButton) {
                Res |= 0x80;
            }
        }
        Res = ~Res & 0xFFFF;
        Result = Res;
        break;

    case 13:
        if (!Switch[4]->Start) {
            if (Switch[4]->CrossButton) {
                Res |= 0x10;
            }
            if (Switch[4]->TriangleButton) {
                Res |= 0x20;
            }
            if (Switch[4]->SquareButton) {
                Res |= 0x40;
            }
            if (Switch[4]->CircleButton) {
                Res |= 0x80;
            }
        }
        Res = ~Res & 0xFFFF;
        Result = Res;
        break;

    case 14:
        if (!Switch[5]->Start) {
            if (Switch[5]->CrossButton) {
                Res |= 0x10;
            }
            if (Switch[5]->TriangleButton) {
                Res |= 0x20;
            }
            if (Switch[5]->SquareButton) {
                Res |= 0x40;
            }
            if (Switch[5]->CircleButton) {
                Res |= 0x80;
            }
        }
        Res = ~Res & 0xFFFF;
        Result = Res;
        break;

    case 15:
        if (ArcadeSwitches[0].Start) {
            Res |= 0x4;
        }
        if (ArcadeSwitches[1].Start) {
            Res |= 0x20;
        }
        if (ArcadeSwitches[2].Start) {
            Res |= 0x200;
        }
        if (ArcadeSwitches[3].Start) {
            Res |= 0x400;
        }
        if (ArcadeSwitches[4].Start) {
            Res |= 0x800;
        }
        if (ArcadeSwitches[5].Start) {
            Res |= 0x1000;
        }
        Res = ~Res & 0xFFFF;
        Result = Res;
        break;
    }
    return Result;
}

/*
================
null_sw_handler

Stands in the tables where nobody wants to hear of a switch
================
*/
static void null_sw_handler(int sig, int id)
{
}

/*
================
set_dcsw_handler

Has h_func called when one of the 32 switches of the machine, which are the start buttons here, is pressed or let go. Returns the function that was called until now.
================
*/
void *set_dcsw_handler(int sw_id, void (*h_func)())
{
    void *old_func;

    old_func = dcsw_func[sw_id];
    dcsw_func[sw_id] = h_func;
    return old_func;
}

/*
================
init_sw_handlers

Sets all handlers to one that does nothing
================
*/
void init_sw_handlers(void)
{
    int i;

    for (i = 0; i < sizeof(dcsw_func) / sizeof(dcsw_func[0]); i++) {
        p123456sw_func[i] = null_sw_handler;
        dcsw_func[i] = null_sw_handler;
    }
}

// Nothing uses these three tables of the arcade game: the switches of its stick as a place on the grid of 7 by 7, the same for a stick with only eight directions, and a place on the
// grid as directions
char xlat_49way[] = {
    24, 24, 24, 22, 22, 22, 22, 21, 24, 24, 24, 24, 24, 24, 26, 27,
    24, 24, 24, 15, 15, 15, 15, 14, 24, 24, 24, 24, 24, 24, 19, 20,
    24, 24, 24, 15, 15, 15, 15, 14, 24, 24, 24, 24, 24, 24, 19, 20,
    10, 9, 9, 8, 8, 8, 8, 7, 10, 10, 10, 10, 11, 11, 12, 13,
    10, 9, 9, 8, 8, 8, 8, 7, 10, 10, 10, 10, 11, 11, 12, 13,
    10, 9, 9, 8, 8, 8, 8, 7, 10, 10, 10, 10, 11, 11, 12, 13,
    10, 9, 9, 8, 8, 8, 8, 7, 10, 10, 10, 10, 11, 11, 12, 13,
    3, 2, 2, 1, 1, 1, 1, 0, 3, 3, 3, 3, 4, 4, 5, 6,
    24, 24, 24, 22, 22, 22, 22, 21, 24, 24, 24, 24, 24, 24, 26, 27,
    24, 24, 24, 22, 22, 22, 22, 21, 24, 24, 24, 24, 24, 24, 26, 27,
    24, 24, 24, 22, 22, 22, 22, 21, 24, 24, 24, 24, 24, 24, 26, 27,
    24, 24, 24, 22, 22, 22, 22, 21, 24, 24, 24, 24, 24, 24, 26, 27,
    24, 24, 24, 29, 29, 29, 29, 28, 24, 24, 24, 24, 24, 24, 33, 34,
    24, 24, 24, 29, 29, 29, 29, 28, 24, 24, 24, 24, 24, 24, 33, 34,
    38, 37, 37, 36, 36, 36, 36, 35, 38, 38, 38, 38, 39, 39, 40, 41,
    45, 44, 44, 43, 43, 43, 43, 42, 45, 45, 45, 45, 46, 46, 47, 48
};

char xlat_8way[] = { 24, 24, 24, 24, 24, 48, 6, 27, 24, 42, 0, 21, 24, 45, 3, 24 };

char xlat_49to8[] = {
    5, 5, 1, 1, 1, 9, 9,
    5, 5, 1, 1, 1, 9, 9,
    4, 4, 0, 0, 0, 8, 8,
    4, 4, 0, 0, 0, 8, 8,
    4, 4, 0, 0, 0, 8, 8,
    6, 6, 2, 2, 2, 10, 10,
    6, 6, 2, 2, 2, 10, 10
};

/*
================
switch_init

Reads all pads for the first time. A button that is pressed already counts as stuck and does nothing from then on.
================
*/
void switch_init(void)
{
    long sw;                                               // our name

    PX_stuck_psw[0] = PX_sw_FIFO[0][0] = PX_sw_FIFO[1][0] = PX_sw_cur[0] = _ioctl(0);
    PX_stuck_psw[1] = PX_sw_FIFO[0][1] = PX_sw_FIFO[1][1] = PX_sw_cur[1] = _ioctl(1);
    PX_stuck_psw[2] = PX_sw_FIFO[0][2] = PX_sw_FIFO[1][2] = PX_sw_cur[2] = _ioctl(2);
    PX_stuck_psw[3] = PX_sw_FIFO[0][3] = PX_sw_FIFO[1][3] = PX_sw_cur[3] = _ioctl(3);
    PX_stuck_psw[4] = PX_sw_FIFO[0][4] = PX_sw_FIFO[1][4] = PX_sw_cur[4] = _ioctl(4);
    PX_stuck_psw[5] = PX_sw_FIFO[0][5] = PX_sw_FIFO[1][5] = PX_sw_cur[5] = _ioctl(5);

    PXbut_sw_FIFO[0][0] = PXbut_sw_FIFO[1][0] = PXbut_sw_cur[0] = _ioctl(9);
    PXbut_sw_FIFO[0][1] = PXbut_sw_FIFO[1][1] = PXbut_sw_cur[1] = _ioctl(10);
    PXbut_sw_FIFO[0][2] = PXbut_sw_FIFO[1][2] = PXbut_sw_cur[2] = _ioctl(11);
    PXbut_sw_FIFO[0][3] = PXbut_sw_FIFO[1][3] = PXbut_sw_cur[3] = _ioctl(12);
    PXbut_sw_FIFO[0][4] = PXbut_sw_FIFO[1][4] = PXbut_sw_cur[4] = _ioctl(13);
    PXbut_sw_FIFO[0][5] = PXbut_sw_FIFO[1][5] = PXbut_sw_cur[5] = _ioctl(14);

    sw = _ioctl(15);
    dip_coin_FIFO[0] = dip_coin_FIFO[1] = dip_coin_cur = sw;

    init_sw_handlers();
}

/*
================
call_player_handlers

Nothing is left in its loop
================
*/
static void call_player_handlers(void)                     // our name
{
    int i;

    for (i = 0; i < 32; i++) {
    }
}

/*
================
call_dcsw_handlers

Calls the functions of set_dcsw_handler() for each switch that was pressed (1) or let go (0) in this frame
================
*/
static void call_dcsw_handlers(void)                       // our name
{
    int i;
    int mask;

    mask = 1;
    for (i = 0; i < 32; i++) {
        if (dip_coin_close & mask) {
            dcsw_func[i](1, i);
        }
        if (dip_coin_open & mask) {
            dcsw_func[i](0, i);
        }
        mask <<= 1;
    }
}

/*
================
scan_switches

Reads all pads, once in each frame. A button is newly pressed (close) or let go (open) when it wasn't so in the two frames before. Because of the mistake in PX_sw_FIFO the first four
players' press isn't noticed while the player two places on holds the same button.
================
*/
void scan_switches(void)
{
    int i;
    int p123456;
    int p12xx;
    int low_16;

    dip_coin_FIFO[1] = dip_coin_FIFO[0];
    dip_coin_FIFO[0] = dip_coin_cur;
    dip_coin_cur = _ioctl(15);

    {
        int i;

        PX_sw_FIFO[1][0] = PX_sw_FIFO[0][0];
        PX_sw_FIFO[1][1] = PX_sw_FIFO[0][1];
        PX_sw_FIFO[1][2] = PX_sw_FIFO[0][2];
        PX_sw_FIFO[1][3] = PX_sw_FIFO[0][3];
        PX_sw_FIFO[1][4] = PX_sw_FIFO[0][4];
        PX_sw_FIFO[1][5] = PX_sw_FIFO[0][5];
        PX_sw_FIFO[0][0] = PX_sw_cur[0];
        PX_sw_FIFO[0][1] = PX_sw_cur[1];
        PX_sw_FIFO[0][2] = PX_sw_cur[2];
        PX_sw_FIFO[0][3] = PX_sw_cur[3];
        PX_sw_FIFO[0][4] = PX_sw_cur[4];
        PX_sw_FIFO[0][5] = PX_sw_cur[5];

        for (i = 0; i < 6; i++) {
            low_16 = _ioctl(i);
            p123456 = low_16 & 0xFFFF;
            p12xx = (low_16 >> 16) & 0x3F3F;
            PX_sw_cur[i] = p123456 | ~PX_stuck_psw[i];
            PX_xxsw_cur[i] = p12xx;
            PX_sw_close[i] = PX_sw_FIFO[0][i] & PX_sw_FIFO[1][i] & ~PX_sw_cur[i];
            PX_sw_open[i] = ~(PX_sw_FIFO[0][i] | PX_sw_FIFO[1][i]) & PX_sw_cur[i];
        }
    }

    dip_coin_close = dip_coin_FIFO[0] & dip_coin_FIFO[1] & ~dip_coin_cur;
    dip_coin_open = ~(dip_coin_FIFO[0] | dip_coin_FIFO[1]) & dip_coin_cur;

    call_player_handlers();
    call_dcsw_handlers();

    {
        int i;

        PXbut_sw_FIFO[1][0] = PXbut_sw_FIFO[0][0];
        PXbut_sw_FIFO[1][1] = PXbut_sw_FIFO[0][1];
        PXbut_sw_FIFO[1][2] = PXbut_sw_FIFO[0][2];
        PXbut_sw_FIFO[1][3] = PXbut_sw_FIFO[0][3];
        PXbut_sw_FIFO[1][4] = PXbut_sw_FIFO[0][4];
        PXbut_sw_FIFO[1][5] = PXbut_sw_FIFO[0][5];
        PXbut_sw_FIFO[0][0] = PXbut_sw_cur[0];
        PXbut_sw_FIFO[0][1] = PXbut_sw_cur[1];
        PXbut_sw_FIFO[0][2] = PXbut_sw_cur[2];
        PXbut_sw_FIFO[0][3] = PXbut_sw_cur[3];
        PXbut_sw_FIFO[0][4] = PXbut_sw_cur[4];
        PXbut_sw_FIFO[0][5] = PXbut_sw_cur[5];

        for (i = 0; i < 6; i++) {
            low_16 = _ioctl(i + 9);
            p123456 = low_16 & 0xFFFF;
            PXbut_sw_cur[i] = p123456;
            PXbut_sw_close[i] = PXbut_sw_FIFO[0][i] & PXbut_sw_FIFO[1][i] & ~PXbut_sw_cur[i];
            PXbut_sw_open[i] = ~(PXbut_sw_FIFO[0][i] | PXbut_sw_FIFO[1][i]) & PXbut_sw_cur[i];
        }
    }

    for (i = 0; i < 6; i++) {
        if (SY_PerGetStatus(i)) {
            ArcadeSwitches[i].IsPluggedIn = 1;
        } else {
            ArcadeSwitches[i].IsPluggedIn = 0;
        }
    }
}

/*
================
get_player_49way_current

Returns where a player holds the stick: its place on the grid of 7 by 7, row by row. 24 is the middle.
================
*/
int get_player_49way_current(int pnum)
{
    return PX_xxsw_cur[pnum];
}

/*
================
get_player_sw_current

Returns what a player presses at the moment, a 1 for each: up, down, left, right in the lowest four bits, then the four buttons. All bits above them are 1, too.
================
*/
int get_player_sw_current(int pnum)
{
    return ~PX_sw_cur[pnum];
}

/*
================
get_all_player_sw_current

The same for all six players together
================
*/
int get_all_player_sw_current(void)
{
    int i;
    int sw;

    sw = 0;
    for (i = 0; i < 6; i++) {
        sw |= get_player_sw_current(i);
    }
    return sw;
}

/*
================
get_all_player_sw_current_active

The same for all players who take part
================
*/
int get_all_player_sw_current_active(void)
{
    int i;
    int sw;

    sw = 0;
    for (i = 0; i < 6; i++) {
        if ((p_status >> i) & 1) {
            sw |= get_player_sw_current(i);
        }
    }
    return sw;
}

/*
================
get_team1_player_sw_current

Returns what the players 0 to 2 press at the moment, all together: the directions and the four buttons with the names of the PlayStation
================
*/
int get_team1_player_sw_current(void)
{
    int i;
    int sw;
    int sw2;

    sw = 0;
    for (i = 0; i < 3; i++) {
        if ((p_status >> i) & 1) {
            sw |= get_player_sw_current(i) & ~0xF0;
            sw2 = getPXbut_sw_cur(i);
            if (sw2 & 0x10) {
                sw |= 0x10;
            }
            if (sw2 & 0x20) {
                sw |= 0x20;
            }
            if (sw2 & 0x40) {
                sw |= 0x40;
            }
            if (sw2 & 0x80) {
                sw |= 0x80;
            }
        }
    }
    return sw;
}

/*
================
get_team2_player_sw_current

Returns what the players 3 to 5 press at the moment, all together: the directions and the four buttons with the names of the PlayStation
================
*/
int get_team2_player_sw_current(void)
{
    int i;
    int sw;
    int sw2;

    sw = 0;
    for (i = 3; i < 6; i++) {
        if ((p_status >> i) & 1) {
            sw |= get_player_sw_current(i) & ~0xF0;
            sw2 = getPXbut_sw_cur(i);
            if (sw2 & 0x10) {
                sw |= 0x10;
            }
            if (sw2 & 0x20) {
                sw |= 0x20;
            }
            if (sw2 & 0x40) {
                sw |= 0x40;
            }
            if (sw2 & 0x80) {
                sw |= 0x80;
            }
        }
    }
    return sw;
}

/*
================
get_dip_coin_current

Returns the start buttons that are pressed at the moment, a 1 for each
================
*/
int get_dip_coin_current(void)
{
    return ~dip_coin_cur;
}

/*
================
get_player_sw_close

Returns what a player has pressed in this frame
================
*/
int get_player_sw_close(int pnum)
{
    return PX_sw_close[pnum];
}

/*
================
get_player_sw_but_close

The same for the buttons with the names of the PlayStation: 0x10 cross, 0x20 triangle, 0x40 square, 0x80 circle
================
*/
long get_player_sw_but_close(int pnum)
{
    return PXbut_sw_close[pnum];
}

/*
================
getPXbut_sw_cur

Returns which of these buttons a player presses at the moment
================
*/
long getPXbut_sw_cur(int pnum)
{
    return ~PXbut_sw_cur[pnum];
}

/*
================
GetLTrig_state
================
*/
int GetLTrig_state(int pnum)
{
    return ArcadeSwitches[ArcadeJoyRemap[pnum]].LeftTrig;
}

/*
================
GetRTrig_state
================
*/
int GetRTrig_state(int pnum)
{
    return ArcadeSwitches[ArcadeJoyRemap[pnum]].RightTrig;
}
