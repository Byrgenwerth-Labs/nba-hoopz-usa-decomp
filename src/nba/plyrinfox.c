// plyrinfox.c -- updating the digits of an on-screen numeric text

#include "common.h"

/*
================
change_ostring_value

Updates the sprites of a numeric text in the list psn to show value, padded with leading zeros to digmin digits and placed at xpos
according to justify (0 left, 1 right, 2 centered). Use -1 for a decimal point and any other negative value for a colon.
================
*/
void change_ostring_value(sprite_node_t *psn, ostring_t *string, int value, int digmin, float xpos, int justify)
{
    font_info_t *pfi = string->state.font_node->font_info;
    image_info_t **ppii = pfi->characters;
    int wch = 0;
    int wst = 0;
    int val = value;
    int bas = val != 0;
    int cnt = bas;
    sprite_node_t *psn_o = psn;

    // The initial values are set again here
    pfi = string->state.font_node->font_info;
    ppii = pfi->characters;
    wch = wst = 0;
    val = value;
    bas = value != 0;
    cnt = bas;
    psn_o = psn;

    if (digmin < 0) {
        digmin = 0;
    }
    if (digmin > 10) {
        digmin = 10;
    }
    justify &= 3;

    if (val >= 0) {
        while ((val /= 10) != 0) {
            cnt++;
            bas *= 10;
        }
    } else {
        digmin = 1;
    }

    while (cnt || digmin) {
        if (val >= 0) {
            if (justify == 1) {
                if (cnt == 0 && digmin) {
                    val = 0;
                    cnt++;
                } else {
                    val = value % 10;
                    value /= 10;
                    bas /= 10;
                }
            } else {
                if (cnt < digmin) {
                    val = 0;
                    cnt++;
                } else {
                    val = value / bas;
                    value -= val * bas;
                    bas /= 10;
                }
            }
        }

        while (psn) {
            sprite_info_t *psi = psn->si;

            psn = psn->next;
            if (psi->parent == string) {
                if (val >= 0) {
                    psi->ii = ppii[val + '0' - pfi->start_character];
                } else {
                    psi->ii = ppii[(val == -1 ? '.' : ':') - pfi->start_character];
                }
                if (justify == 1) {
                    xpos -= psi->ii->w + pfi->char_space;
                    psi->x = xpos - psi->ii->ax;
                } else {
                    psi->x = xpos - psi->ii->ax;
                    wst += wch = (int) psi->ii->w + pfi->char_space;
                    xpos += wch;
                }
                unhide_sprite(psi);
                break;
            }
        }

        if (!psn) {
            break;
        }

        if (digmin) {
            digmin--;
        }
        if (cnt) {
            cnt--;
        }
    }

    while (psn) {
        if (psn->si->parent == string) {
            hide_sprite(psn->si);
        }
        psn = psn->next;
    }

    psn = psn_o;
    wch = wst >> 1;

    while (psn) {
        if (psn->si->parent == string && !(psn->mode & 2)) {
            if (justify == 2) {
                psn->si->x -= wch;
            }
            generate_sprite_verts(psn->si);
        }
        psn = psn->next;
    }
}
