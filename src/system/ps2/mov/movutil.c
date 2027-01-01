// movutil.c -- loads programs for the I/O processor (after Sony's sample code)

#include "common.h"

/*
================
loadModule

Loads the IOP module moduleName, trying until it works.
================
*/
void loadModule(char *moduleName)
{
    while (sceSifLoadModule(moduleName, 0, "") < 0) {
        printf("Cannot load '%s'\n", moduleName);
    }
    printf("load '%s'\n", moduleName);
}
