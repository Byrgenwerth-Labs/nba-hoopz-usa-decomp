// cm.c -- the memory card one step at a time: commands that are started in one frame and finished in a later one, and lists of the files on a card

#include "common.h"

/*
================
cm_init

Sets up what is known of a card: its place, and no files yet
================
*/
void cm_init(CM_INFO *cm, int port, int slot)
{
    cm->port = port;
    cm->slot = slot;
    cm->head = NULL;
    cm->tail = NULL;
    cm->selected = NULL;
    cm->scroll_top = NULL;
}

/*
================
cm_execute_command

Starts a command of the memory card (sceMcFuncNo...) with its parameters, and later hands over its result. It has to be called with the same command in every frame until it returns something
other than CM_LFSM_BUSY.
================
*/
int cm_execute_command(int port, int slot, int command, void *para1, void *para2, void *para3, void *para4)
{
    static int fsm = CM_LFSM_WAIT_2_EXE;
    int ret;
    int cmd;
    int result;

    ret = sceMcSync(1, &cmd, &result);

    if (command < sceMcFuncNoCardInfo || command > sceMcFuncNoGetEntSpace) {
        printf("command??\n");
    }

    switch (fsm) {
    case CM_LFSM_WAIT_2_EXE:
        if (ret != sceMcExecRun) {
            switch (command) {
            case sceMcFuncNoCardInfo:
                if (sceMcGetInfo(port, slot, para1, para2, para3) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoOpen:
                if (sceMcOpen(port, slot, para1, (int) para2) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoClose:
                if (sceMcClose((int) para1) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoSeek:
                // BUG: CM_SCEMCSEEK hands over the two numbers and not their addresses
                if (sceMcSeek((int) para1, *(int *) para2, *(int *) para3) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoRead:
                if (sceMcRead((int) para1, para2, (int) para3) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoWrite:
                if (sceMcWrite((int) para1, para2, (int) para3) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoFlush:
                if (sceMcFlush((int) para1) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoMkdir:
                if (sceMcMkdir(port, slot, para1) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoChDir:
                if (sceMcChdir(port, slot, para1, NULL) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoGetDir:
                if (sceMcGetDir(port, slot, para1, (u_int) para2, (int) para3, para4) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoFileInfo:
                // BUG: CM_SCEMCSETFILEINFO hands over the number and not its address
                if (sceMcSetFileInfo(port, slot, para1, para2, *(u_int *) para3) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoDelete:
                if (sceMcDelete(port, slot, para1) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoFormat:
                if (sceMcFormat(port, slot) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            case sceMcFuncNoUnformat:
                if (sceMcUnformat(port, slot) == 0) {
                    fsm = CM_LFSM_WAIT_2_COMPLETE;
                }
                break;
            }
        } else {
            printf("cant execute command\n");
        }
        break;
    case CM_LFSM_WAIT_2_COMPLETE:
        if (ret == sceMcExecFinish) {
            if (cmd != command) {
                printf("Dire warning.... commands don't match\n");
            }
            if (result < 0) {
                printf("Result %d in command %d\n", result, cmd);
            }
            if (cmd == command) {
                fsm = CM_LFSM_WAIT_2_EXE;
                return result;
            }
        }
        break;
    }

    return CM_LFSM_BUSY;
}

/*
================
CM_SCEMCGETINFO

Asks for the kind of card, its free space and whether it is formatted
================
*/
int CM_SCEMCGETINFO(int port, int slot, int *type, int *free, int *format)
{
    return cm_execute_command(port, slot, sceMcFuncNoCardInfo, type, free, format, NULL);
}

/*
================
CM_SCEMCOPEN

Opens a file on the card and returns its number
================
*/
int CM_SCEMCOPEN(int port, int slot, char *name, int mode)
{
    return cm_execute_command(port, slot, sceMcFuncNoOpen, name, (void *) mode, NULL, NULL);
}

/*
================
CM_SCEMCCLOSE
================
*/
int CM_SCEMCCLOSE(int port, int slot, int fd)
{
    return cm_execute_command(port, slot, sceMcFuncNoClose, (void *) fd, NULL, NULL, NULL);
}

/*
================
CM_SCEMCSEEK

Moves the place in an open file. Nothing uses it, and it would read from the address `offset`.
================
*/
int CM_SCEMCSEEK(int port, int slot, int fd, int offset, int mode)
{
    return cm_execute_command(port, slot, sceMcFuncNoSeek, (void *) fd, (void *) offset, (void *) mode, NULL);
}

/*
================
CM_SCEMCREAD
================
*/
int CM_SCEMCREAD(int port, int slot, int fd, void *buff, int size)
{
    return cm_execute_command(port, slot, sceMcFuncNoRead, (void *) fd, buff, (void *) size, NULL);
}

/*
================
CM_SCEMCWRITE
================
*/
int CM_SCEMCWRITE(int port, int slot, int fd, void *buff, int size)
{
    return cm_execute_command(port, slot, sceMcFuncNoWrite, (void *) fd, buff, (void *) size, NULL);
}

/*
================
CM_SCEMCFLUSH
================
*/
int CM_SCEMCFLUSH(int port, int slot, int fd)
{
    return cm_execute_command(port, slot, sceMcFuncNoFlush, (void *) fd, NULL, NULL, NULL);
}

/*
================
CM_SCEMCMKDIR
================
*/
int CM_SCEMCMKDIR(int port, int slot, char *name)
{
    return cm_execute_command(port, slot, sceMcFuncNoMkdir, name, NULL, NULL, NULL);
}

/*
================
CM_SCEMCCHDIR

Changes the current directory of the card. `pwd` never gets the old one: the command leaves it out.
================
*/
int CM_SCEMCCHDIR(int port, int slot, char *path, char *pwd)
{
    return cm_execute_command(port, slot, sceMcFuncNoChDir, path, pwd, NULL, NULL);
}

/*
================
CM_SCEMCGETDIR

Lists up to `maxent` files that fit `name`; with a mode of 0 from the first one on, with 1 those that follow the last call. Returns their number.
================
*/
int CM_SCEMCGETDIR(int port, int slot, char *name, int mode, int maxent, sceMcTblGetDir *table)
{
    return cm_execute_command(port, slot, sceMcFuncNoGetDir, name, (void *) mode, (void *) maxent, table);
}

/*
================
CM_SCEMCSETFILEINFO
================
*/
int CM_SCEMCSETFILEINFO(int port, int slot, char *name, char *info, int valid)
{
    return cm_execute_command(port, slot, sceMcFuncNoFileInfo, name, info, (void *) valid, NULL);
}

/*
================
CM_SCEMCDELETE
================
*/
int CM_SCEMCDELETE(int port, int slot, char *name)
{
    return cm_execute_command(port, slot, sceMcFuncNoDelete, name, NULL, NULL, NULL);
}

/*
================
CM_SCEMCFORMAT
================
*/
int CM_SCEMCFORMAT(int port, int slot)
{
    return cm_execute_command(port, slot, sceMcFuncNoFormat, NULL, NULL, NULL, NULL);
}

/*
================
CM_SCEMCUNFORMAT
================
*/
int CM_SCEMCUNFORMAT(int port, int slot)
{
    return cm_execute_command(port, slot, sceMcFuncNoUnformat, NULL, NULL, NULL, NULL);
}

/*
================
cm_fileinfo_add_node

Puts a copy of a file's entry at the front of a list
================
*/
void cm_fileinfo_add_node(CM_FILEINFO **head, CM_FILEINFO **tail, sceMcTblGetDir *file)
{
    CM_FILEINFO *new_node;

    new_node = malloc(sizeof(CM_FILEINFO));

    memcpy(&new_node->file, file, sizeof(sceMcTblGetDir));

    new_node->sub_head = NULL;
    new_node->sub_tail = NULL;

    if (!*head && !*tail) {
        *head = new_node;
        *tail = new_node;
        new_node->prev = NULL;
        new_node->next = NULL;
    } else {
        new_node->prev = NULL;
        new_node->next = *head;
        (*head)->prev = new_node;
        *head = new_node;
    }
}

/*
================
cm_fileinfo_delete_all_nodes

Gives back a whole list
================
*/
void cm_fileinfo_delete_all_nodes(CM_FILEINFO **head, CM_FILEINFO **tail)
{
    CM_FILEINFO *del;
    CM_FILEINFO *subdel;

    printf("freeing nodes \n");
    del = *head;
    while (del) {
        subdel = del->sub_head;
        while (subdel) {
            if (subdel->prev) {
                free(subdel->prev);
            }
            subdel = subdel->next;
        }
        printf("freeing del->prev 0x%x\n", del->prev);
        if (del->prev) {
            free(del->prev);
        }
        del = del->next;
    }
    free(*tail);
    *head = NULL;
    *tail = NULL;
}

/*
================
cm_get_files

Makes a list of the files on the card that fit `path`. Called in every frame until it returns something other than CM_LIST_BUSY; the list has to be empty at the start.
================
*/
int cm_get_files(int port, int slot, char *path, CM_FILEINFO **head, CM_FILEINFO **tail)
{
    static int fsm = CM_GF_INIT;
    static sceMcTblGetDir buff[18];
    int test;
    int i;

    printf("getfiles state %d\n", fsm);
    switch (fsm) {
    case CM_GF_INIT:
        // BUG: this tests the address of the last entry, not the entry
        if (*head && tail) {
            fsm = CM_GF_INIT;
            printf("bugger bugger bugger bugger bugger bugger \n");
            return CM_LIST_NOT_EMPTY;
        }
        fsm = CM_GF_GET_FILES;
        break;
    case CM_GF_GET_FILES:
        test = CM_SCEMCGETDIR(port, slot, path, 0, 18, buff);
        printf("test %d port %d ,slot %d,path%s\n", test, port, slot, path);
        if (test == CM_LFSM_BUSY) {
            printf("command exe..............\n");
            return CM_LIST_BUSY;
        }
        if (test < 0) {
            fsm = CM_GF_INIT;
            return CM_LIST_CARD_ERROR;
        }
        for (i = 0; i < test; i++) {
            printf("head,tail %x %x\n", *head, *tail);
            cm_fileinfo_add_node(head, tail, &buff[i]);
            printf("buff[i] %s", buff[i].EntryName);
            printf("after head,tail %x %x\n", *head, *tail);
        }
        if (test == 18) {
            fsm = CM_GF_GET_MORE_FILES;
        } else {
            printf("got to here shit head\n");
            fsm = CM_GF_INIT;
            return CM_LIST_SUCCESS;
        }
        break;
    case CM_GF_GET_MORE_FILES:
        test = CM_SCEMCGETDIR(port, slot, path, 1, 18, buff);
        if (test == CM_LFSM_BUSY) {
            break;
        }
        if (test < 0) {
            fsm = CM_GF_INIT;
            return CM_LIST_CARD_ERROR;
        }
        for (i = 0; i < test; i++) {
            cm_fileinfo_add_node(head, tail, &buff[i]);
        }
        if (test < 18) {
            fsm = CM_GF_INIT;
            return CM_LIST_SUCCESS;
        }
        break;
    default:
        printf("cm_get_files invalid state %d\n", fsm);
        break;
    }

    return CM_LIST_BUSY;
}

/*
================
cm_filecount

Returns how many files are in the list that `node` belongs to
================
*/
int cm_filecount(CM_FILEINFO *node)
{
    int count;

    if (!node) {
        return 0;
    }

    count = 1;
    while (node->prev) {
        node = node->prev;
    }

    while (node->next) {
        count++;
        node = node->next;
    }
    return count;
}

/*
================
cm_file_exists

Returns 1 if a file with the name `c` is in the list that `node` belongs to
================
*/
int cm_file_exists(CM_FILEINFO *node, char *c)
{
    if (!node) {
        printf("list empty\n");
        return 0;
    }

    if (!node->prev && !node->next) {
        printf("only one entry in list\n");
        if (strcmp(node->file.EntryName, c) == 0) {
            return 1;
        }
    }

    while (node->prev) {
        node = node->prev;
    }

    while (node) {
        printf("testing %s %s\n", node->file.EntryName, c);
        if (strcmp(node->file.EntryName, c) == 0) {
            return 1;
        }
        node = node->next;
    }

    return 0;
}

/*
================
cm_filebytes

Returns the size of all files in the list that `node` belongs to
================
*/
int cm_filebytes(CM_FILEINFO *node)
{
    int bytes;

    if (!node) {
        return 0;
    }

    while (node->prev) {
        node = node->prev;
    }

    // BUG: the last file isn't counted
    bytes = 0;
    while (node->next) {
        bytes += node->file.FileSizeByte;
        node = node->next;
    }
    return bytes;
}

/*
================
cm_distcount

Returns how many files lie between two in a list
================
*/
int cm_distcount(CM_FILEINFO *first, CM_FILEINFO *last)
{
    int count;

    count = 0;
    while (first != last && first) {
        first = first->next;
        count++;
    }
    return count;
}

/*
================
cm_select

Moves the chosen file `cs` one up (`dir` below 0) or down in the list, and the first one that is shown, `ss`, along with it when it would leave a menu of `menu_height` lines
================
*/
void cm_select(CM_FILEINFO **cs, CM_FILEINFO **ss, int menu_height, int dir)
{
    if (dir < 0) {
        if ((*cs)->prev) {
            *cs = (*cs)->prev;
            if ((*cs)->next == *ss) {
                *ss = *cs;
            }
        }
    }

    if (dir > 0) {
        if ((*cs)->next) {
            *cs = (*cs)->next;
            if (cm_distcount(*ss, *cs) == menu_height) {
                *ss = (*ss)->next;
            }
        }
    }
}

/*
================
cm_display

Does nothing in this version
================
*/
void cm_display(int xpos, int ypos, int menu_height, CM_FILEINFO *cs, CM_FILEINFO *st)
{
}

/*
================
cm_display_files

Does nothing in this version
================
*/
void cm_display_files(int xpos, int ypos, int menu_height, CM_FILEINFO *cs, CM_FILEINFO *st)
{
}

/*
================
cm_display_selected

Does nothing in this version
================
*/
void cm_display_selected(int xpos, int ypos, int menu_height, CM_FILEINFO *cs)
{
}

/*
================
cm_load

Reads a whole file from the card to `data`. Called in every frame until it returns something other than CM_L_BUSY.
================
*/
int cm_load(int port, int slot, char *filename, int bytes, char *data)
{
    static int fsm = CM_L_INIT;
    static int fd;
    int read;

    switch (fsm) {
    case CM_L_INIT:
        fsm = CM_L_OPEN;
        break;
    case CM_L_OPEN:
        read = CM_SCEMCOPEN(port, slot, filename, SCE_RDONLY);
        fd = read;
        if (read >= 0) {
            fsm = CM_L_READ;
        } else if (read != CM_LFSM_BUSY) {
            fsm = CM_L_INIT;
            if (read == sceMcResNoEntry) {
                return CM_L_NOTFOUND;
            }
            return CM_L_ERROR;
        }
        break;
    case CM_L_READ:
        read = CM_SCEMCREAD(port, slot, fd, data, bytes);
        if (read >= 0) {
            fsm = CM_L_CLOSE;
        } else if (read != CM_LFSM_BUSY) {
            fsm = CM_L_INIT;
            return CM_L_ERROR;
        }
        break;
    case CM_L_CLOSE:
        read = CM_SCEMCCLOSE(port, slot, fd);
        if (read == 0) {
            fsm = CM_L_INIT;
            return CM_L_SUCCESS;
        }
        if (read != CM_LFSM_BUSY) {
            fsm = CM_L_INIT;
            return CM_L_ERROR;
        }
        break;
    }

    return CM_L_BUSY;
}

/*
================
cm_write

Writes `data` into a file on the card, which is made if it isn't there. Called in every frame until it returns something other than CM_S_BUSY.
================
*/
int cm_write(int port, int slot, char *filename, int bytes, char *data)
{
    static int fsm = CM_S_INIT;
    static int fd;
    int read;

    switch (fsm) {
    case CM_S_INIT:
        fsm = CM_S_OPEN;
        break;
    case CM_S_OPEN:
        fd = CM_SCEMCOPEN(port, slot, filename, SCE_WRONLY | SCE_CREAT);
        if (fd >= 0) {
            fsm = CM_S_WRITE;
        } else if (fd != CM_LFSM_BUSY) {
            fsm = CM_S_INIT;
            if (fd == sceMcResNoEntry) {
                fsm = CM_S_OPEN2;
            } else {
                return CM_S_ERROR;
            }
        }
        break;
    case CM_S_OPEN2:
        fd = CM_SCEMCOPEN(port, slot, filename, SCE_CREAT);
        if (fd >= 0) {
            fsm = CM_S_WRITE;
        } else if (fd != CM_LFSM_BUSY) {
            fsm = CM_S_INIT;
            if (fd == sceMcResNoEntry) {
                return CM_S_NOTFOUND;
            }
            return CM_S_ERROR;
        }
        break;
    case CM_S_WRITE:
        printf("write\n");
        printf("data = 0x%x\n", data);
        read = CM_SCEMCWRITE(port, slot, fd, data, bytes);
        printf("command issued ok\n");
        if (read >= 0) {
            printf("command ok\n");
            fsm = CM_S_CLOSE;
        } else if (read != CM_LFSM_BUSY) {
            printf("error\n");
            fsm = CM_S_INIT;
            return CM_S_ERROR;
        }
        break;
    case CM_S_CLOSE:
        printf("close\n");
        read = CM_SCEMCCLOSE(port, slot, fd);
        if (read == 0) {
            fsm = CM_S_INIT;
            return CM_S_SUCCESS;
        }
        if (read != CM_LFSM_BUSY) {
            fsm = CM_S_INIT;
            return CM_S_ERROR;
        }
        break;
    }

    return CM_S_BUSY;
}

/*
================
cm_mkdir

Makes a directory on the card. Called in every frame until it returns something other than CM_MKDIR_BUSY.
================
*/
int cm_mkdir(int port, int slot, char *filename)
{
    static int fsm = CM_MKDIR_INIT;
    static int fd;

    switch (fsm) {
    case CM_MKDIR_INIT:
        fsm = CM_MKDIR;
        break;
    case CM_MKDIR:
        fd = CM_SCEMCMKDIR(port, slot, filename);
        if (fd == CM_LFSM_BUSY) {
            return CM_MKDIR_BUSY;
        }
        if (fd == sceMcResSucceed) {
            fsm = CM_MKDIR_INIT;
            return CM_MKDIR_SUCCESS;
        }
        if (fd == sceMcResNoFormat) {
            fsm = CM_MKDIR_INIT;
            return CM_MKDIR_NOFORMAT;
        }
        if (fd == sceMcResFullDevice) {
            fsm = CM_MKDIR_INIT;
            return CM_MKDIR_FULL;
        }
        if (fd == sceMcResNoEntry) {
            fsm = CM_MKDIR_INIT;
            return CM_MKDIR_EXISTS;
        }
        fsm = CM_MKDIR_INIT;
        return CM_MKDIR_ERROR;
    default:
        fsm = CM_MKDIR_INIT;
        return CM_MKDIR_ERROR;
    }

    return CM_MKDIR_BUSY;
}
