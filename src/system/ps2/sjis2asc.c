// sjis2asc.c -- turns wide characters of Shift-JIS into ASCII

#include "common.h"

// the signs, and the ASCII character for each at the same place of the second table
unsigned short sjischar[] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196, 0x817B,
    0x8143, 0x817C, 0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197, 0x816D,
    0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170, 0x8150
};
char ascchar[] = {
    ' ', '!', '"', '#', '$', '%', '&', '"', '(', ')', '*', '+', ',', '-', '.', '/',
    ':', ';', '<', '=', '>', '?', '@', '[', '\\', ']', '^', '_', '`', '{', '|', '}',
    '~'
};

/*
================
sjis2ascii

Gives the ASCII character for a wide one of Shift-JIS, whose first byte is the lower one here. 0 when one of the two bytes is 0, 0xFF for a character that has none.
================
*/

unsigned char sjis2ascii(unsigned short sjis_code)
{
    unsigned char ascii_code = 0xFF;
    int i;
    SJIS_CHAR_BUFFER temp;
    char byte;                                             // our name

    temp.sjis_char = sjis_code;
    byte = temp.double_char.byte2;
    temp.double_char.byte2 = temp.double_char.byte1;
    temp.double_char.byte1 = byte;
    if (temp.double_char.byte2 == 0 || temp.double_char.byte1 == 0) {
        return 0;
    }

    sjis_code = temp.sjis_char;
    if (sjis_code >= 0x8260 && sjis_code <= 0x8279) {
        ascii_code = sjis_code - 0x8260 + 'A';
    } else if (sjis_code >= 0x8281 && sjis_code <= 0x829A) {
        ascii_code = sjis_code - 0x8281 + 'a';
    } else if (sjis_code >= 0x824F && sjis_code <= 0x8258) {
        ascii_code = sjis_code - 0x824F + '0';
    } else {
        for (i = 0; i < 33; i++) {
            if (sjischar[i] == sjis_code) {
                ascii_code = ascchar[i];
            }
        }
    }
    return ascii_code;
}

/*
================
sjis2ascii2

Turns a text of wide characters into ASCII, and exchanges the two bytes of each character in the text itself. A character that has no other becomes a question mark. The result says only how far the last search in the table of the signs came.
================
*/
int sjis2ascii2(unsigned short *sp, char *cp)
{
    int i = 0;

    while (*sp) {
        *sp = *sp >> 8 | *sp << 8;
        *cp = '?';
        if (*sp >= 0x8260 && *sp <= 0x8279) {
            *cp = *sp - 0x8260 + 'A';
        } else if (*sp >= 0x8281 && *sp <= 0x829A) {
            *cp = *sp - 0x8281 + 'a';
        } else if (*sp >= 0x824F && *sp <= 0x8258) {
            *cp = *sp - 0x824F + '0';
        } else {
            for (i = 0; i < 33; i++) {
                if (sjischar[i] == *sp) {
                    *cp = ascchar[i];
                }
            }
        }
        sp++;
        cp++;
    }
    return i;
}
