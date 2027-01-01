// change_ostring_value (nba/plyrinfox.c, 1508 bytes): 445 of 377 instructions, parameters and locals on the stack in the original
// OPEN: 445 differences comparing 377 original instructions with 224 here. All six parameters and the locals live in a 112-byte stack
// frame in the original, versus registers and a 208-byte frame here. Lines 31 to 38 and 40 to 46 really set the initial values twice.
// Removing either set gave 445 differences. Tried a for loop for the digit count, another character index and division for centering.
// Clamping digmin with MAX and MIN still gave 445 differences.
// The frame pointer and repeated loads from the stack indicate that the original was compiled without optimisation.
// This is the only function in plyrinfox.c and the only one of 1,724 with a frame pointer. The command line is unknown.
// We have only built it with the project's usual optimisation so far.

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
                    psi->ii = ppii[val - (pfi->start_character - '0')];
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
