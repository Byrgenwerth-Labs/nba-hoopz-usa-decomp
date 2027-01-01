// mctool.c -- the game's folder on the memory card: making it, writing and reading the saved game, and an older tool that filled cards and listed their files

#include "common.h"

char *state_txt[] = {
    "Init", "Scanning", "No Card", "Format", "Unformat", "File Menu", "File Check", "Getting Icons", "File list",
    "File Options", "Loading File", "View File", "Fill Card", "Saving", "Delete File", "Dump File", "No more"
};
static int space_fill = 0;
static int fill_count = 0;
static int counter = 0;
static char progress[36] = "....................................";
int global_state = 0;
static CM_INFO cm_1;
static CM_FILEINFO *cm_node;
static int space_required;
static char *icon_data;
static int icon_size;
static char fill_filename[32];
char status_message[256];
char mess[256];
int form;
sceMcIconSys icon;

/*
================
title_bar

Does nothing in this version
================
*/
void title_bar(char *c)
{
}

/*
================
status_bar

Does nothing in this version
================
*/
void status_bar(char *c)
{
}

/*
================
load_a_save

Lists the files in the folder `name` of a card and reads what its icon needs, icon.sys. Called in every frame until it returns something other than LOADSAVE_BUSY.
================
*/
int load_a_save(int port, int slot, char *name, CM_FILEINFO **head, CM_FILEINFO **tail, sceMcIconSys *iconsys)
{
    static int fsm = LOADSAVE_INIT;
    static char path[256];
    int form;

    switch (fsm) {
    case LOADSAVE_INIT:
        fsm = LOADSAVE_GETDIR;
        strcpy(path, name);
        strcat(path, "/*");
        break;
    case LOADSAVE_GETDIR:
        form = cm_get_files(port, slot, path, head, tail);
        if (form == CM_LIST_SUCCESS) {
            strcpy(path, name);
            strcat(path, "/icon.sys");
            fsm = LOADSAVE_ICONSYS;
        } else if (form < 0) {
            fsm = LOADSAVE_INIT;
            return LOADSAVE_FAIL;
        }
        break;
    case LOADSAVE_ICONSYS:
        form = cm_load(port, slot, path, sizeof(sceMcIconSys), (char *) iconsys);
        switch (form) {
        case CM_L_BUSY:
            break;
        case CM_L_SUCCESS:
            fsm = LOADSAVE_INIT;
            return LOADSAVE_OK;
        case CM_L_NOTFOUND:
            strcpy(iconsys->TitleName, "Corrupted Data");
            fsm = LOADSAVE_INIT;
            return LOADSAVE_OK;
        case CM_L_ERROR:
            cm_fileinfo_delete_all_nodes(head, tail);
            fsm = LOADSAVE_INIT;
            return LOADSAVE_FAIL;
        }
        break;
    }

    return LOADSAVE_BUSY;
}

/*
================
fill_save

Makes a folder with an icon and a file of `fill_space` bytes on a card, to use its space up. Called in every frame until it returns something other than FILL_BUSY.
================
*/
int fill_save(int port, int slot, char *path, char *icon_data, int icon_size, int fill_space)
{
    static int fsm = FILL_INIT;
    static char filename[256];
    static char fill_data[8192000];
    sceMcIconSys icon;
    int form;

    switch (fsm) {
    case FILL_INIT:
        fsm = FILL_MKDIR;
        break;
    case FILL_MKDIR:
        form = cm_mkdir(port, slot, path);
        if (form == CM_MKDIR_BUSY) {
            break;
        }
        if (form == CM_MKDIR_SUCCESS) {
            fsm = FILL_ICONSYS;
        } else {
            fsm = FILL_INIT;
            return FILL_FAILED;
        }
        break;
    case FILL_ICONSYS:
        init_iconsys(&icon, "NBA HOOPZ", "iconv.ico", "iconv.ico", "iconv.ico");
        strcpy(filename, path);
        strcat(filename, "/icon.sys");
        form = cm_write(port, slot, filename, sizeof(icon), (char *) &icon);
        if (form == CM_S_BUSY) {
            break;
        }
        if (form == CM_S_SUCCESS) {
            fsm = FILL_ICON;
        } else {
            fsm = FILL_INIT;
            return FILL_FAILED;
        }
        break;
    case FILL_ICON:
        strcpy(filename, path);
        strcat(filename, "/iconv.ico");
        form = cm_write(port, slot, filename, icon_size, icon_data);
        if (form == CM_S_BUSY) {
            break;
        }
        if (form == CM_S_SUCCESS) {
            fsm = FILL_DATA;
        } else {
            fsm = FILL_INIT;
            return FILL_FAILED;
        }
        break;
    case FILL_DATA:
        strcpy(filename, path);
        strcat(filename, "/");
        strcat(filename, path);
        form = cm_write(port, slot, filename, fill_space, fill_data);
        if (form == CM_S_BUSY) {
            break;
        }
        if (form == CM_S_SUCCESS) {
            fsm = FILL_INIT;
            return FILL_SUCCEED;
        } else {
            fsm = FILL_INIT;
            return FILL_FAILED;
        }
    }

    return FILL_BUSY;
}

/*
================
display_titlename

Does nothing with the title but turn it into Latin letters
================
*/
void display_titlename(int xpos, int ypos, char *cp, unsigned char lf)
{
    char mess[64];

    Sjis2AsciiString(cp, mess);
    return;
}

/*
================
dump_directory_b

Reads all files in the folder `path` of a card and puts together the names that they would have on the developer's computer. Then it ends the program.
================
*/
int dump_directory_b(int port, int slot, char *path)
{
    CM_FILEINFO *head;
    CM_FILEINFO *tail;
    CM_FILEINFO *t;
    char *buff;
    char spath[256];

    head = NULL;
    tail = NULL;

    strcpy(spath, path);
    strcat(spath, "/*");

    while (cm_get_files(port, slot, spath, &head, &tail) != CM_LIST_SUCCESS) {
        sceGsSyncV(0);
    }

    t = head;
    while (t) {
        if (t->file.FileSizeByte) {
            buff = malloc(t->file.FileSizeByte);

            strcpy(spath, path);
            strcat(spath, "/");
            strcat(spath, t->file.EntryName);

            while (cm_load(port, slot, spath, t->file.FileSizeByte, buff) != CM_L_SUCCESS) {
                sceGsSyncV(0);
            }

            sprintf(spath, "%s", "host0:/home/dave/mcdump/");
            strcat(spath, t->file.EntryName);

            free(buff);
        }
        t = t->next;
    }
    exit(0);
}

/*
================
init_iconsys

Fills in icon.sys, which tells the console's own menu how to show a saved game: its title, the colours behind it, the light, and the files with its three pictures.
================
*/
void init_iconsys(sceMcIconSys *icon, char *titlename, char *viewname, char *copyname, char *delname)
{
    memset(icon, 0, sizeof(sceMcIconSys));

    strcpy(icon->Head, "PS2D");
    icon->OffsLF = 0;
    icon->TransRate = 100;

    icon->BgColor[0][0] = 100;
    icon->BgColor[0][2] = 200;
    icon->BgColor[0][3] = 0;

    icon->BgColor[1][0] = 50;
    icon->BgColor[1][2] = 29;
    icon->BgColor[1][3] = 0;

    icon->BgColor[2][0] = 200;
    icon->BgColor[2][2] = 200;
    icon->BgColor[2][3] = 0;

    icon->BgColor[3][0] = 0;
    icon->BgColor[3][2] = 0;
    icon->BgColor[3][3] = 0;

    strcpy(icon->FnameView, viewname);
    strcpy(icon->FnameCopy, copyname);
    strcpy(icon->FnameDel, delname);

    AsciiString2Sjis(titlename, icon->TitleName);

    // guess: the numbers, which are set once more below
    icon->LightColor[0][0] = 1.0f;
    icon->LightColor[0][1] = 1.0f;
    icon->LightColor[0][2] = 1.0f;
    icon->LightColor[0][3] = 0.0f;

    icon->LightColor[1][0] = 1.0f;
    icon->LightColor[1][1] = 1.0f;
    icon->LightColor[1][2] = 1.0f;
    icon->LightColor[1][3] = 0.0f;

    icon->LightColor[2][0] = 1.0f;
    icon->LightColor[2][1] = 1.0f;
    icon->LightColor[2][2] = 1.0f;
    icon->LightColor[2][3] = 0.0f;

    icon->Ambient[0] = 1.0f;
    icon->Ambient[1] = 1.0f;
    icon->Ambient[2] = 1.0f;
    icon->Ambient[3] = 0.0f;

    icon->LightDir[0][0] = 1.0f;
    icon->LightDir[0][1] = 1.0f;
    icon->LightDir[0][2] = 1.0f;
    icon->LightDir[0][3] = 0.0f;

    icon->LightDir[1][0] = 1.0f;
    icon->LightDir[1][1] = 1.0f;
    icon->LightDir[1][2] = 1.0f;
    icon->LightDir[1][3] = 0.0f;

    icon->LightDir[2][0] = 1.0f;
    icon->LightDir[2][1] = 1.0f;
    icon->LightDir[2][2] = 1.0f;
    icon->LightDir[2][3] = 0.0f;

    icon->LightColor[0][0] = 1.0f;
    icon->LightColor[0][1] = 1.0f;
    icon->LightColor[0][2] = 1.0f;
    icon->LightColor[0][3] = 0.0f;
}

/*
================
dc_read_file

Reads a whole file into new memory and hands its size over in `bytes`. Returns NULL when that fails.
================
*/
void *dc_read_file(char *filename, int *bytes)
{
    int fp;
    int len;
    char *cp;

    fp = sceOpen(filename, SCE_RDONLY);
    if (fp < 0) {
        return NULL;
    }

    len = sceLseek(fp, 0, SCE_SEEK_END);
    sceLseek(fp, 0, SCE_SEEK_SET);

    cp = malloc(len);
    if (bytes) {
        *bytes = len;
    }

    if (sceRead(fp, cp, len) != len) {
        free(cp);
        return NULL;
    }

    sceClose(fp);
    return cp;
}

/*
================
MemCardInit

Starts the library of the memory card and reads the icon of the saved game
================
*/
void MemCardInit(void)
{
    sceMcInit();
    cm_init(&cm_1, 0, 0);
    icon_data = dc_read_file("cdrom0:\\BALL.ICO;1", &icon_size);
}

/*
================
MemCardProc

One step of the older tool, called in every frame: looks for a card, waits for one, or fills it. Nothing in the game calls it.
================
*/
void MemCardProc(void)
{
    switch (global_state) {
    case T_SCANNING:
        strcat(status_message, "Checking Card");
        cm_1.connect = CM_SCEMCGETINFO(cm_1.port, cm_1.slot, &cm_1.type, &cm_1.free, &cm_1.format);
        if (cm_1.connect == CM_LFSM_BUSY) {
            break;
        }

        if (cm_1.connect < -9) {
            global_state = T_NO_CARD;
        } else if (cm_1.connect != sceMcResChangedCard) {
            if (cm_1.connect == sceMcResNoFormat) {
                global_state = T_FORMAT;
            }
        }

        if (cm_1.connect == sceMcResSucceed) {
            if (cm_1.format == 0) {
                global_state = T_FORMAT;
            }
        }
        break;
    case T_NO_CARD:
        strcat(status_message, "Please insert card");
        cm_1.connect = CM_SCEMCGETINFO(cm_1.port, cm_1.slot, &cm_1.type, &cm_1.free, &cm_1.format);
        if (cm_1.connect == CM_LFSM_BUSY) {
            break;
        }
        if (cm_1.connect >= -9) {
            global_state = T_SCANNING;
        }
        break;
    case T_FORMAT:
        strcat(status_message, "This card is new and requires Formatting");
        if (form != CM_LFSM_BUSY) {
            global_state = T_SCANNING;
        }
        break;
    case T_LOADING_FILE:
        break;
    case T_SAVING:
        form = fill_save(cm_1.port, cm_1.slot, fill_filename, icon_data, icon_size, space_fill * 1024);

        // BUG: the 0 at the end of the text falls into global_state, which stands behind the 36 letters
        strcpy(progress, "....................................");
        counter++;
        progress[counter % 36] = 2;
        if (form == FILL_SUCCEED || form == FILL_FAILED) {
            cm_fileinfo_delete_all_nodes(&cm_1.head, &cm_1.tail);
            cm_1.tail = cm_1.head = NULL;
            global_state = T_SCANNING;
        }
        break;
    case T_DELETE_FILE:
        strcat(status_message, "Not Implemented Yet");
        break;
    }

    if (cm_1.free == 0) {
        sprintf(mess, "free %d", 0);
    } else {
        sprintf(mess, "free %d", cm_1.free - 2);
    }
}

/*
================
MemoryCardCheck

Asks whether the first card can be used. Returns 0 if it can, 1 as long as it isn't known yet, -1 without a card, -2 when it isn't formatted, and -3 when it has fewer than 150 KB left.
================
*/
int MemoryCardCheck(void)
{
    cm_1.connect = CM_SCEMCGETINFO(cm_1.port, cm_1.slot, &cm_1.type, &cm_1.free, &cm_1.format);
    if (cm_1.connect == CM_LFSM_BUSY) {
        return 1;
    }

    if (cm_1.connect < -9) {
        return -1;
    }

    if (cm_1.format == 0) {
        return -2;
    }
    if (cm_1.connect == sceMcResNoFormat) {
        return -2;
    }

    if (cm_1.free < 150) {
        return -3;
    }

    if (cm_1.connect == sceMcResChangedCard) {
        return 0;
    }
    if (cm_1.connect == sceMcResSucceed) {
        if (cm_1.format == 0) {             // guess: as in MemCardProc(). It can't be 0 here any more
            return -2;
        }
        return 0;
    }

    return 0;
}

/*
================
FileExists

Returns 0 if the first card has a saved game of ours, -1 if not. Waits for the card.
================
*/
int FileExists(void)
{
    int cmdValue;
    int retValue;

    if (sceMcChdir(0, 0, "/BASLUS-20050", NULL) != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue < 0) {
        return -1;
    }

    if (sceMcOpen(0, 0, "/BASLUS-20050/BASLUS-20050", SCE_RDONLY) != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue < 0) {
        return -1;
    }

    sceMcClose(retValue);
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue < 0) {
        return -1;
    }
    return 0;
}

/*
================
my_save

Writes the saved game, its icon and icon.sys into the folder `path` of a card. Called in every frame until it returns something other than FILL_BUSY.
================
*/
int my_save(int port, int slot, char *path, char *icon_data, int icon_size, int fill_space, char *fill_data)
{
    static int fsm = FILL_INIT;
    static char filename[256];
    sceMcIconSys icon;
    int form;

    switch (fsm) {
    case FILL_INIT:
        fsm = FILL_MKDIR;
        break;
    case FILL_MKDIR:
        form = cm_mkdir(port, slot, path);
        if (form == CM_MKDIR_BUSY) {
            break;
        }
        if (form == CM_MKDIR_SUCCESS || form == CM_MKDIR_EXISTS) {
            fsm = FILL_ICONSYS;
        } else {
            fsm = FILL_INIT;
            return FILL_FAILED;
        }
        break;
    case FILL_ICONSYS:
        init_iconsys(&icon, "NBA HOOPZ", "ball.ico", "ball.ico", "ball.ico");
        strcpy(filename, path);
        strcat(filename, "/icon.sys");
        form = cm_write(port, slot, filename, sizeof(icon), (char *) &icon);
        if (form == CM_S_BUSY) {
            break;
        }
        if (form == CM_S_SUCCESS || form == CM_S_NOTFOUND) {
            fsm = FILL_ICON;
        } else {
            fsm = FILL_INIT;
            return FILL_FAILED;
        }
        break;
    case FILL_ICON:
        strcpy(filename, path);
        strcat(filename, "/ball.ico");
        form = cm_write(port, slot, filename, icon_size, icon_data);
        if (form == CM_S_BUSY) {
            break;
        }
        if (form == CM_S_SUCCESS || form == CM_S_NOTFOUND) {
            fsm = FILL_DATA;
        } else {
            fsm = FILL_INIT;
            return FILL_FAILED;
        }
        break;
    case FILL_DATA:
        strcpy(filename, path);
        strcat(filename, "/");
        strcat(filename, path);
        form = cm_write(port, slot, filename, fill_space, fill_data);
        if (form == CM_S_BUSY) {
            break;
        }
        if (form == CM_S_SUCCESS) {
            fsm = FILL_INIT;
            return FILL_SUCCEED;
        } else {
            fsm = FILL_INIT;
            return FILL_FAILED;
        }
    }

    return FILL_BUSY;
}

/*
================
SaveIt

Writes the saved game `ptr` with its icon into our folder on the first card, and waits for each step. Returns 1, or -1 when one fails.
================
*/
int SaveIt(char *ptr, int size)
{
    int cmdValue;
    int retValue;
    int fd;                         // our name

    if (sceMcMkdir(0, 0, "/BASLUS-20050") != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue != sceMcResNoEntry && retValue < 0) {
        printf("1 %d\n", retValue);
        return -1;
    }

    init_iconsys(&icon, "NBA HOOPZ", "ball.ico", "ball.ico", "ball.ico");

    if (sceMcOpen(0, 0, "/BASLUS-20050/icon.sys", SCE_RDWR | SCE_CREAT) != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue != sceMcResNoEntry && retValue < 0) {
        printf("2 %d\n", retValue);
        return -1;
    }
    fd = retValue;

    sceMcWrite(fd, &icon, sizeof(icon));
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue != sceMcResNoEntry && retValue < 0) {
        printf("3 %d\n", retValue);
        return -1;
    }

    sceMcClose(fd);
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }

    if (sceMcOpen(0, 0, "/BASLUS-20050/ball.ico", SCE_RDWR | SCE_CREAT) != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue != sceMcResNoEntry && retValue < 0) {
        printf("4 %d\n", retValue);
        return -1;
    }
    fd = retValue;

    sceMcWrite(fd, icon_data, icon_size);
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue != sceMcResNoEntry && retValue < 0) {
        printf("5 %d\n", retValue);
        return -1;
    }

    sceMcClose(fd);
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }

    if (sceMcOpen(0, 0, "/BASLUS-20050/BASLUS-20050", SCE_RDWR | SCE_CREAT) != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue != sceMcResNoEntry && retValue < 0) {
        printf("6 %d\n", retValue);
        return -1;
    }
    fd = retValue;

    sceMcWrite(fd, ptr, size);
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue != sceMcResNoEntry && retValue < 0) {
        printf("7 %d\n", retValue);
        return -1;
    }

    sceMcClose(fd);
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue != sceMcResNoEntry && retValue < 0) {
        printf("8 %d\n", retValue);
        return -1;
    }
    return 1;
}

/*
================
LoadIt

Reads the saved game from the first card to `ptr`, and waits for each step. Returns 0, or -1 when one fails.
================
*/
int LoadIt(char *ptr, int size)
{
    int cmdValue;
    int retValue;
    int fd;                         // our name

    if (sceMcChdir(0, 0, "/BASLUS-20050", NULL) != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue < 0) {
        return -1;
    }

    if (sceMcOpen(0, 0, "/BASLUS-20050/BASLUS-20050", SCE_RDWR) != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue < 0) {
        return -1;
    }
    fd = retValue;

    sceMcRead(fd, ptr, size);
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue < 0) {
        return -1;
    }

    sceMcClose(fd);
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue < 0) {
        return -1;
    }
    return 0;
}

/*
================
FormatCard

Formats the first card and waits for it. Returns 0, or -1 when that fails.
================
*/
int FormatCard(void)
{
    int cmdValue;
    int retValue;

    if (sceMcFormat(0, 0) != 0) {
        return -1;
    }
    if (sceMcSync(0, &cmdValue, &retValue) == 0) {
        return -1;
    }
    if (retValue < 0) {
        return -1;
    }
    return 0;
}
