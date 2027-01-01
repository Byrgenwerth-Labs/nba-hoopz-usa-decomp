// shiftjis.c -- turns the wide characters of Shift-JIS into ASCII and back, for the names of saved games

#include "common.h"

// a code of the Shift-JIS character set, and the ASCII character for it. First the signs
unsigned short ascii_special[33][2] = {
    { 0x8140, ' ' },
    { 0x8149, '!' },
    { 0x8168, '"' },
    { 0x8194, '#' },
    { 0x8190, '$' },
    { 0x8193, '%' },
    { 0x8195, '&' },
    { 0x8166, '\'' },
    { 0x8169, '(' },
    { 0x816A, ')' },
    { 0x8196, '*' },
    { 0x817B, '+' },
    { 0x8143, ',' },
    { 0x817C, '-' },
    { 0x8144, '.' },
    { 0x815E, '/' },
    { 0x8146, ':' },
    { 0x8147, ';' },
    { 0x8171, '<' },
    { 0x8181, '=' },
    { 0x8172, '>' },
    { 0x8148, '?' },
    { 0x8197, '@' },
    { 0x816D, '[' },
    { 0x818F, '\\' },
    { 0x816E, ']' },
    { 0x814F, '^' },
    { 0x8151, '_' },
    { 0x8165, '`' },
    { 0x816F, '{' },
    { 0x8162, '|' },
    { 0x8170, '}' },
    { 0x8150, '~' }
};
// and the first digit, capital and small letter: the others follow in the same order
static unsigned short ascii_table[3][2] = {
    { 0x824F, '0' },
    { 0x8260, 'A' },
    { 0x8281, 'a' }
};

/*
================
Sjis2Ascii

Gives the ASCII character for a wide one of Shift-JIS, 0 for a character that has none
================
*/
char Sjis2Ascii(unsigned char *character)
{
    unsigned char byte1 = character[0];                    // our name
    unsigned char byte2 = character[1];
    char output;
    int i;

    if (byte1 == 0x81 || byte1 == 0x82) {
        if (byte1 == 0x82) {
            if ((byte2 >= 0x4F && byte2 <= 0x59) || (byte2 >= 0x60 && byte2 <= 0x7A)) {
                output = byte2 - 0x1F;
            } else if (byte2 >= 0x81 && byte2 <= 0x9B) {
                output = byte2 - 0x20;
            } else {
                return 0;
            }
        } else {
            for (i = 0; i < 33; i++) {
                if (byte2 == (ascii_special[i][0] & 0xFF)) {
                    output = ascii_special[i][1];
                    break;
                }
            }
            if (i == 33) {
                return 0;
            }
        }
    } else {
        return 0;
    }
    return output;
}

/*
================
Sjis2AsciiString

Turns a text of wide characters into ASCII. When one of them has no ASCII character, string becomes ".Kanji."
================
*/
void Sjis2AsciiString(unsigned char *title, char *string)
{
    int i;
    int length;
    char output;                                           // our name

    length = strlen((char *) title) / 2;
    for (i = 0; i < length; i++) {
        output = Sjis2Ascii(title);
        if (output == 0) {
            strcpy(string, ".Kanji.");
            i = 7;
            break;
        }
        string[i] = output;
        title += 2;
    }
    string[i] = '\0';
}

/*
================
IsSjis

Is this the first byte of a wide character? 1: yes, 0: no, it is ASCII, -1: neither
================
*/
int IsSjis(unsigned char *title)
{
    if ((*title >= 0x81 && *title <= 0x9F) || (*title >= 0xE0 && *title <= 0xEF)) {
        return 1;
    }
    if (*title <= 0x80) {
        return 0;
    }
    return -1;
}

/*
================
IsAscii

Is this character ASCII?
================
*/
long IsAscii(char *c)
{
    long code = (u_char) *c;                               // our name

    return !(code & 0x80);
}

/*
================
Ascii2Sjis

Gives the wide Shift-JIS character for an ASCII character, 0 for a character that has none
================
*/
u_short Ascii2Sjis(unsigned char ascii_code)
{
    u_short sjis_code = 0;
    unsigned char stmp;
    unsigned char stmp2 = 0;

    if (ascii_code >= ' ' && ascii_code <= '/') {
        stmp2 = 1;
    } else if (ascii_code >= '0' && ascii_code <= '9') {
        stmp = 0;
    } else if (ascii_code >= ':' && ascii_code <= '@') {
        stmp2 = 11;
    } else if (ascii_code >= 'A' && ascii_code <= 'Z') {
        stmp = 1;
    } else if (ascii_code >= '[' && ascii_code <= '`') {
        stmp2 = 37;
    } else if (ascii_code >= 'a' && ascii_code <= 'z') {
        stmp = 2;
    } else if (ascii_code >= '{' && ascii_code <= '~') {
        stmp2 = 63;
    } else {
        printf("bad ASCII code 0x%x\n", ascii_code);
        return 0;
    }

    if (stmp2) {
        sjis_code = ascii_special[ascii_code - ' ' - (stmp2 - 1)][0];
    } else {
        sjis_code = ascii_table[stmp][0] + ascii_code - ascii_table[stmp][1];
    }

    return sjis_code;
}

/*
================
AsciiString2Sjis

Turns a text into wide characters, whose first byte is the lower one. output needs room for one more than the text has characters.
================
*/
void AsciiString2Sjis(u_char *input, u_short *output)
{
    int i;
    int len;
    u_short code;                                          // our name
    u_char low;                                            // our name
    u_char high;                                           // our name

    len = strlen((char *) input);
    for (i = 0; i < len; i++) {
        code = Ascii2Sjis(input[i]);
        low = code;
        high = code >> 8;
        output[i] = high | low << 8;
    }
    output[i] = 0;
}

/*
================
SwapShort

Exchanges the two bytes of a number
================
*/
short SwapShort(u_short input)
{
    return input << 8 | input >> 8;
}
