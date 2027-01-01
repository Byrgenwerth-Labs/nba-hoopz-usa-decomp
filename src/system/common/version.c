// version.c -- when the program was built

#include "common.h"

char date_string[32] = "Feb  2 2001";                      // __DATE__ and __TIME__ in the original
char time_string[32] = "10:13:48";
char *months[12] = { "JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC" };
char ver_string[32];

/*
================
Version

Writes the date and the time of the build into ver_string as numbers: 010202.1013
================
*/
void Version(void)
{
    int i;

    for (i = 0; i < 12; i++) {
        if (strncasecmp(date_string, months[i], 3) == 0) {
            break;
        }
    }
    sprintf(ver_string, "%c%c%02d%c%c.%c%c%c%c", date_string[9], date_string[10], i + 1, date_string[4] == ' ' ? '0' : date_string[4], date_string[5],
            time_string[0], time_string[1], time_string[3], time_string[4]);
}
