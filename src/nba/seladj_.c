// seladj_.c -- the screen where a player's attributes are adjusted

#include "common.h"

char *pAttributeItems[11] =
        { "HEIGHT", "WEIGHT", "POWER", "SPEED", "2 PTRS", "3 PTRS", "STEAL", "BLOCK", "DUNKS", "DRIBBLE", "EXIT" };
short AttributeYs[] = { 274, 239, 204, 169, 134, 274, 239, 204, 169, 134, 94 };
short AttributeXs[] = { 94, 94, 94, 94, 94, 264, 264, 264, 264, 264, 190 };
short AttributeBarYs[] = { 290, 255, 220, 185, 150, 290, 255, 220, 185, 150, 110 };
ostring_t *hoopz_attribute_pmsg[11] = { NULL };
ostring_t *hoopz_attribute_ptoggle[11] = { NULL };
ostring_t *hoopz_attribute_points_pmsg = NULL;
sprite_info_t *hoopz_attribute_boxsprs[11] = { NULL };
int ExtraAttributePoints = 0;
int MaximumAllowedAttributePoints = 0;
struct process_node *HoopzAttribSelectProc;
char szadjust_select_strings[64][32];
int adjust_select_x;
int adjust_select_y;
int adjust_select_viewall;
int num_view_adjust_select;
void *pszattrib_select_func;
void *pszattrib_push_func;
int nExitHoopzSelAttrib;
int nChosenHoopzAttributeOption;
struct process_node *HoopzAttribPlayerProc;
int nExitHoopzAttribPlayer;
char orig_tall;
int orig_weight;
struct stat_plyr_data *p_adj_spd;
int AttribLeft;
int AttribColourOverride;
int AttribChanged;
static sprite_info_t *attrib_mug;
int attrib_team;

static ostring_t *attrib_select_names[12];
static float city_names_ys[7];

/*
================
calc_height_weight

Copies a player's height and weight into the two output variables
================
*/
void calc_height_weight(char cp_height, unsigned char cp_weight, char *height, int *weight)
{
    *height = cp_height;
    *weight = cp_weight;
}

/*
================
hoopz_update_attribute_points_display

Redraws the remaining attribute points at the top of the screen, showing any extra points from lowered attributes beside them
================
*/
void hoopz_update_attribute_points_display(void)
{
    if (hoopz_attribute_points_pmsg) {
        delete_string(hoopz_attribute_points_pmsg);
    }
    set_text_font(8);
    set_text_justification_mode(10);
    set_text_color(-1);
    set_text_position(200, 309, 2.9f);
    if (ExtraAttributePoints) {
        sprintf(str_buffer, "ATTRIBUTE POINTS %d(+%d)", Conference.AttributePoints * 5, ExtraAttributePoints * 5);
        hoopz_attribute_points_pmsg = oputs(str_buffer);
    } else {
        sprintf(str_buffer, "ATTRIBUTE POINTS %d", Conference.AttributePoints * 5);
        hoopz_attribute_points_pmsg = oputs(str_buffer);
    }
}

/*
================
hoopz_adjust_attrib

Raises or lowers a player attribute by one step within 0 to 19, updating the remaining and extra attribute points. Returns the new value.
================
*/
int hoopz_adjust_attrib(int value)
{
    if (AttribLeft) {
        if (value > 0) {
            value--;
            Conference.AttributePoints++;
            if (Conference.AttributePoints > MaximumAllowedAttributePoints) {
                Conference.AttributePoints--;
                ExtraAttributePoints++;
            }
            AttribChanged = 1;
        }
    } else {
        if (value < 19 && (Conference.AttributePoints > 0 || ExtraAttributePoints > 0)) {
            value++;
            if (ExtraAttributePoints > 0) {
                ExtraAttributePoints--;
            } else {
                Conference.AttributePoints--;
            }
            AttribChanged = 1;
        }
    }
    return value;
}

/*
================
hoopz_adjust_height_attrib

Raises or lowers a player's height by one inch within 5 to 8 feet, charging or refunding attribute points only above the original height.
Returns the new height in inches.
================
*/
int hoopz_adjust_height_attrib(int value)
{
    if (AttribLeft) {
        if (value > 60) {
            if (value > orig_tall) {
                Conference.AttributePoints++;
                if (Conference.AttributePoints > MaximumAllowedAttributePoints) {
                    Conference.AttributePoints--;
                    ExtraAttributePoints++;
                }
            }
            AttribChanged = 1;
            value--;
        }
    } else if (value < 96) {
        if (value < orig_tall || Conference.AttributePoints > 0 || ExtraAttributePoints > 0) {
            if (value >= orig_tall) {
                if (ExtraAttributePoints > 0) {
                    ExtraAttributePoints--;
                } else {
                    Conference.AttributePoints--;
                }
            }
            value++;
            AttribChanged = 1;
        }
    }
    return value;
}

/*
================
hoopz_adjust_weight_attrib

Raises or lowers a player's weight by 5 pounds within 140 to 320 pounds, charging or refunding attribute points only above the original weight.
Returns the new weight in pounds.
================
*/
int hoopz_adjust_weight_attrib(int value)
{
    value = value / 5 * 5;
    if (AttribLeft) {
        if (value > 140) {
            if (value > orig_weight) {
                Conference.AttributePoints++;
                if (Conference.AttributePoints > MaximumAllowedAttributePoints) {
                    Conference.AttributePoints--;
                    ExtraAttributePoints++;
                }
            }
            AttribChanged = 1;
            value -= 5;
        }
    } else if (value < 320) {
        if (value < orig_weight || Conference.AttributePoints > 0 || ExtraAttributePoints > 0) {
            if (value >= orig_weight) {
                if (ExtraAttributePoints > 0) {
                    ExtraAttributePoints--;
                } else {
                    Conference.AttributePoints--;
                }
            }
            value += 5;
            AttribChanged = 1;
        }
    }
    return value;
}

/*
================
hoopz_set_for_attrib

Deletes the old text for an attribute value and prepares the text settings to draw the updated value in its place
================
*/
void hoopz_set_for_attrib(int index)
{
    delete_string(hoopz_attribute_ptoggle[index]);
    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_justification_mode(8);
    set_text_color(-256);
    set_text_position(AttributeXs[index] + 8, AttributeYs[index], 2.8f);
}

/*
================
hoopz_set_attrib_colour

Sets the text colour for an attribute value: green for high, white for middle, red for low
================
*/
void hoopz_set_attrib_colour(int value)
{
    if (++value > 12) {
        set_text_color(0xFF00FF00);
    } else if (value > 3) {
        set_text_color(-1);
    } else {
        set_text_color(0xFFFF0000);
    }
}

/*
================
hoopz_find_attrib_colour

Stores the text colour for an attribute value in AttribColourOverride: green for high, white for middle, red for low
================
*/
void hoopz_find_attrib_colour(int value)
{
    if (value + 1 > 12) {
        AttribColourOverride = 0xFF00FF00;
    } else if (value + 1 > 3) {
        AttribColourOverride = -1;
    } else {
        AttribColourOverride = 0xFFFF0000;
    }
}

/*
================
hoopz_attrib_player_adjust_height

Adjusts the player's height and redraws the height and weight values on screen
================
*/
void hoopz_attrib_player_adjust_height(void)
{
    char actual_height;    // our name
    int actual_weight;

    p_adj_spd->tall = hoopz_adjust_height_attrib(p_adj_spd->tall);
    actual_height = p_adj_spd->tall;
    actual_weight = p_adj_spd->weight;
    hoopz_set_for_attrib(0);
    sprintf(str_buffer, "%d-%d", actual_height / 12, actual_height % 12);
    hoopz_attribute_ptoggle[0] = oputs(str_buffer);
    hoopz_set_for_attrib(1);
    set_text_color(-1);
    sprintf(str_buffer, "%d", actual_weight);
    hoopz_attribute_ptoggle[1] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_weight

Adjusts the player's weight and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_weight(void)
{
    unsigned int actual_weight;

    p_adj_spd->weight = hoopz_adjust_weight_attrib(p_adj_spd->weight);
    actual_weight = p_adj_spd->weight;
    hoopz_set_for_attrib(1);
    sprintf(str_buffer, "%d", actual_weight);
    hoopz_attribute_ptoggle[1] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_power

Adjusts the player's power rating and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_power(void)
{
    p_adj_spd->power = hoopz_adjust_attrib(p_adj_spd->power);
    hoopz_set_for_attrib(2);
    sprintf(str_buffer, "%d", (p_adj_spd->power + 1) * 5);
    hoopz_attribute_ptoggle[2] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_speed

Adjusts the player's speed rating and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_speed(void)
{
    p_adj_spd->speed = hoopz_adjust_attrib(p_adj_spd->speed);
    hoopz_set_for_attrib(3);
    sprintf(str_buffer, "%d", (p_adj_spd->speed + 1) * 5);
    hoopz_attribute_ptoggle[3] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_2ptrs

Adjusts the player's two-point shooting rating and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_2ptrs(void)
{
    p_adj_spd->shot = hoopz_adjust_attrib(p_adj_spd->shot);
    hoopz_set_for_attrib(4);
    sprintf(str_buffer, "%d", (p_adj_spd->shot + 1) * 5);
    hoopz_attribute_ptoggle[4] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_3ptrs

Adjusts the player's three-point shooting rating, kept in the field rebound, and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_3ptrs(void)
{
    p_adj_spd->rebound = hoopz_adjust_attrib(p_adj_spd->rebound);
    hoopz_set_for_attrib(5);
    sprintf(str_buffer, "%d", (p_adj_spd->rebound + 1) * 5);
    hoopz_attribute_ptoggle[5] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_steal

Adjusts the player's steal rating and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_steal(void)
{
    p_adj_spd->steal = hoopz_adjust_attrib(p_adj_spd->steal);
    hoopz_set_for_attrib(6);
    sprintf(str_buffer, "%d", (p_adj_spd->steal + 1) * 5);
    hoopz_attribute_ptoggle[6] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_block

Adjusts the player's block rating and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_block(void)
{
    p_adj_spd->block = hoopz_adjust_attrib(p_adj_spd->block);
    hoopz_set_for_attrib(7);
    sprintf(str_buffer, "%d", (p_adj_spd->block + 1) * 5);
    hoopz_attribute_ptoggle[7] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_dunks

Adjusts the player's dunk rating and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_dunks(void)
{
    p_adj_spd->dunk = hoopz_adjust_attrib(p_adj_spd->dunk);
    hoopz_set_for_attrib(8);
    sprintf(str_buffer, "%d", (p_adj_spd->dunk + 1) * 5);
    hoopz_attribute_ptoggle[8] = oputs(str_buffer);
}

/*
================
hoopz_attrib_player_adjust_dribble

Adjusts the player's dribbling rating and redraws its value on screen
================
*/
void hoopz_attrib_player_adjust_dribble(void)
{
    p_adj_spd->dribble = hoopz_adjust_attrib(p_adj_spd->dribble);
    hoopz_set_for_attrib(9);
    sprintf(str_buffer, "%d", (p_adj_spd->dribble + 1) * 5);
    hoopz_attribute_ptoggle[9] = oputs(str_buffer);
}

void *hoopz_attrib_player_adjust[] = {
    hoopz_attrib_player_adjust_height, hoopz_attrib_player_adjust_weight, hoopz_attrib_player_adjust_power,
    hoopz_attrib_player_adjust_speed, hoopz_attrib_player_adjust_2ptrs, hoopz_attrib_player_adjust_3ptrs,
    hoopz_attrib_player_adjust_steal, hoopz_attrib_player_adjust_block, hoopz_attrib_player_adjust_dunks,
    hoopz_attrib_player_adjust_dribble, NULL
};

/*
================
hoopz_attrib_player_colour_height

Sets the text colour for the player's height to white
================
*/
void hoopz_attrib_player_colour_height(void)
{
    AttribColourOverride = -1;
}

/*
================
hoopz_attrib_player_colour_weight

Sets the text colour for the player's weight to white
================
*/
void hoopz_attrib_player_colour_weight(void)
{
    AttribColourOverride = -1;
}

/*
================
hoopz_attrib_player_colour_power

Sets the text colour for the player's power rating
================
*/
void hoopz_attrib_player_colour_power(void)
{
    hoopz_find_attrib_colour(p_adj_spd->power);
}

/*
================
hoopz_attrib_player_colour_speed

Sets the text colour for the player's speed rating
================
*/
void hoopz_attrib_player_colour_speed(void)
{
    hoopz_find_attrib_colour(p_adj_spd->speed);
}

/*
================
hoopz_attrib_player_colour_2ptrs

Sets the text colour for the player's two-point shooting rating
================
*/
void hoopz_attrib_player_colour_2ptrs(void)
{
    hoopz_find_attrib_colour(p_adj_spd->shot);
}

/*
================
hoopz_attrib_player_colour_3ptrs

Sets the text colour for the player's three-point shooting rating, kept in the field rebound
================
*/
void hoopz_attrib_player_colour_3ptrs(void)
{
    hoopz_find_attrib_colour(p_adj_spd->rebound);
}

/*
================
hoopz_attrib_player_colour_steal

Sets the text colour for the player's steal rating
================
*/
void hoopz_attrib_player_colour_steal(void)
{
    hoopz_find_attrib_colour(p_adj_spd->steal);
}

/*
================
hoopz_attrib_player_colour_block

Sets the text colour for the player's block rating
================
*/
void hoopz_attrib_player_colour_block(void)
{
    hoopz_find_attrib_colour(p_adj_spd->block);
}

/*
================
hoopz_attrib_player_colour_dunks

Sets the text colour for the player's dunk rating
================
*/
void hoopz_attrib_player_colour_dunks(void)
{
    hoopz_find_attrib_colour(p_adj_spd->dunk);
}

/*
================
hoopz_attrib_player_colour_dribble

Sets the text colour for the player's dribbling rating
================
*/
void hoopz_attrib_player_colour_dribble(void)
{
    hoopz_find_attrib_colour(p_adj_spd->dribble);
}

void *hoopz_attrib_player_colour[] = {
    hoopz_attrib_player_colour_height, hoopz_attrib_player_colour_weight, hoopz_attrib_player_colour_power,
    hoopz_attrib_player_colour_speed, hoopz_attrib_player_colour_2ptrs, hoopz_attrib_player_colour_3ptrs,
    hoopz_attrib_player_colour_steal, hoopz_attrib_player_colour_block, hoopz_attrib_player_colour_dunks,
    hoopz_attrib_player_colour_dribble, NULL
};

/*
================
hoopz_attrib_player_select_process

Runs as a process while the player adjusts attributes, moving the highlight up and down, changing the chosen attribute with left and right,
and leaving on the cancel button, or on any action button while EXIT is chosen. If unspent points
from lowered attributes remain, it asks the player to confirm before exiting.
================
*/
void hoopz_attrib_player_select_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int i;
    int pnum;
    int ret;

    pnum = new_p_status;
    hoopz_cursor_reset();

    while (!nExitHoopzAttribPlayer) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 3) {
            for (i = 0; i < 11; i++) {
                if (hoopz_attribute_pmsg[i]) {
                    hoopz_attribute_pmsg[i]->state.color = -1;
                    change_string_state(hoopz_attribute_pmsg[i]);
                    if (i == 10) {
                        change_img_tmu(hoopz_attribute_boxsprs[i], &cust_player1a, 0x4E36);
                    } else {
                        change_img_tmu(hoopz_attribute_boxsprs[i], &cust_player2a, 0x4E36);
                    }
                }
                if (hoopz_attribute_ptoggle[i]) {
                    ((void (*)(void)) hoopz_attrib_player_colour[i])();
                    hoopz_attribute_ptoggle[i]->state.color = AttribColourOverride;
                    change_string_state(hoopz_attribute_ptoggle[i]);
                }
            }

            if (sw_curr_deb & 1) {
                nChosenHoopzAttributeOption--;
            }
            if (sw_curr_deb & 2) {
                nChosenHoopzAttributeOption++;
            }
            if (nChosenHoopzAttributeOption < 0) {
                nChosenHoopzAttributeOption += 11;
            }
            if (nChosenHoopzAttributeOption >= 11) {
                nChosenHoopzAttributeOption -= 11;
            }
            snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);

            hoopz_attribute_pmsg[nChosenHoopzAttributeOption]->state.color = -256;
            if (nChosenHoopzAttributeOption == 10) {
                change_img_tmu(hoopz_attribute_boxsprs[nChosenHoopzAttributeOption], &cust_player1b, 0x4E36);
            } else {
                change_img_tmu(hoopz_attribute_boxsprs[nChosenHoopzAttributeOption], &cust_player2b, 0x4E36);
            }
            change_string_state(hoopz_attribute_pmsg[nChosenHoopzAttributeOption]);
            if (hoopz_attribute_ptoggle[nChosenHoopzAttributeOption]) {
                hoopz_attribute_ptoggle[nChosenHoopzAttributeOption]->state.color = -256;
                change_string_state(hoopz_attribute_ptoggle[nChosenHoopzAttributeOption]);
            }
        } else if (sw_curr_deb & 0xC) {
            if (sw_curr_deb & 4) {
                AttribLeft = 1;
            } else {
                AttribLeft = 0;
            }
            if (hoopz_attrib_player_adjust[nChosenHoopzAttributeOption]) {
                AttribChanged = 0;
                set_text_z_inc(0.01f);
                ((void (*)(void)) hoopz_attrib_player_adjust[nChosenHoopzAttributeOption])();
                if (AttribChanged) {
                    hoopz_update_attribute_points_display();
                    snd_scall_bank(cursor_bnk_str, 5, 235, 127, 10);
                }
            }
        }

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb) {
            if ((butn_sws & 2) || nChosenHoopzAttributeOption == 10) {
                snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
                while (select_get_but_val_cur(pnum, 3, 0)) {
                    sleep(1);
                }
                if (ExtraAttributePoints > 0) {
                    ret = MemoryCardConfirm("YOU HAVE UNUSED ATTRIBUTE POINTS !",
                            "THESE WILL BE LOST IF YOU CONTINUE.", "CONTINUE?", 2);
                    DeleteCardMessage();
                    if (ret == 1) {
                        nExitHoopzAttribPlayer = 1;
                    }
                } else {
                    nExitHoopzAttribPlayer = 1;
                }
            }
        }

        sleep(1);
    }

    die(0);
}

/*
================
hoopz_adjust_player_cp

Shows the attribute adjustment screen for p_spd, runs hoopz_attrib_player_select_process() until the player leaves, and cleans up the screen.
When bLoad is set, it also creates the backdrop, loads the player model, and tears them down on exit.
================
*/
void hoopz_adjust_player_cp(struct stat_plyr_data *p_spd, int bLoad)
{
    char actual_height;
    int actual_weight;
    int i;

    if (bLoad) {
        hoopz_create_options_backdrop("ADJUST ATTRIBUTES", &blank);
        SetThickieInstructionText(3);
        turn_transit_off(0);
    }

    nChosenHoopzAttributeOption = 0;
    p_adj_spd = p_spd;
    actual_height = p_spd->tall;
    actual_weight = p_spd->weight;
    orig_tall = p_spd->tall;
    orig_weight = p_spd->weight / 5 * 5;

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(8);
    set_text_justification_mode(9);
    for (i = 0; i < 11; i++) {
        if (i == nChosenHoopzAttributeOption) {
            set_text_color(-256);
        } else {
            set_text_color(-1);
        }
        set_text_position(AttributeXs[i], AttributeYs[i], 2.9f);
        sprintf(str_buffer, "%s", pAttributeItems[i]);
        hoopz_attribute_pmsg[i] = oputs(str_buffer);
    }

    set_text_justification_mode(8);
    for (i = 0; i < 10; i++) {
        if (i == nChosenHoopzAttributeOption) {
            set_text_color(-256);
        } else {
            set_text_color(-1);
        }
        set_text_position(AttributeXs[i] + 8, AttributeYs[i], 2.8f);
        set_text_z_inc(0.01f);
        switch (i) {
        case 0:
            sprintf(str_buffer, "%d-%d", actual_height / 12, actual_height % 12);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 1:
            sprintf(str_buffer, "%d", actual_weight);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 2:
            hoopz_set_attrib_colour(p_adj_spd->power);
            sprintf(str_buffer, "%d", (p_adj_spd->power + 1) * 5);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 3:
            hoopz_set_attrib_colour(p_adj_spd->speed);
            sprintf(str_buffer, "%d", (p_adj_spd->speed + 1) * 5);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 4:
            hoopz_set_attrib_colour(p_adj_spd->shot);
            sprintf(str_buffer, "%d", (p_adj_spd->shot + 1) * 5);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 5:
            hoopz_set_attrib_colour(p_adj_spd->rebound);
            sprintf(str_buffer, "%d", (p_adj_spd->rebound + 1) * 5);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 6:
            hoopz_set_attrib_colour(p_adj_spd->steal);
            sprintf(str_buffer, "%d", (p_adj_spd->steal + 1) * 5);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 7:
            hoopz_set_attrib_colour(p_adj_spd->block);
            sprintf(str_buffer, "%d", (p_adj_spd->block + 1) * 5);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 8:
            hoopz_set_attrib_colour(p_adj_spd->dunk);
            sprintf(str_buffer, "%d", (p_adj_spd->dunk + 1) * 5);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        case 9:
            hoopz_set_attrib_colour(p_adj_spd->dribble);
            sprintf(str_buffer, "%d", (p_adj_spd->dribble + 1) * 5);
            hoopz_attribute_ptoggle[i] = oputs(str_buffer);
            break;
        }
    }
    hoopz_attribute_ptoggle[i] = NULL;

    for (i = 0; i < 5; i++) {
        hoopz_attribute_boxsprs[i] = beginobj(&cust_player2a, 15.0f, AttributeBarYs[i], 50.0f, 0x4E36);
    }
    for (i = 5; i < 10; i++) {
        hoopz_attribute_boxsprs[i] = beginobj(&cust_player2a, 185.0f, AttributeBarYs[i], 50.0f, 0x4E36);
    }
    hoopz_attribute_boxsprs[10] = beginobj(&cust_player1a, 55.0f, AttributeBarYs[10], 50.0f, 0x4E36);

    hoopz_attribute_points_pmsg = NULL;
    ExtraAttributePoints = 0;
    MaximumAllowedAttributePoints = Conference.AttributePoints;
    hoopz_update_attribute_points_display();

    if (bLoad) {
        hoopz_create_team_load_player(p_adj_spd);
    }

    nExitHoopzAttribPlayer = 0;
    HoopzAttribPlayerProc = qcreate("mmenu", 601, hoopz_attrib_player_select_process, 0, 0, 0, 0);
    set_process_run_level(HoopzAttribPlayerProc, 2560);

    while (!nExitHoopzAttribPlayer) {
        sleep(1);
    }

    if (bLoad) {
        FreeThickieInstructionText();
        turn_transit_on();
        hoopz_create_team_free_player();
        unload_player_models();
        unload_player_heads();
        delete_multiple_strings(0, -1);
        delete_multiple_strings(1, -1);
        del1c(0, -1);
        del1c(1, -1);
    } else {
        for (i = 0; i < 11; i++) {
            delete_string(hoopz_attribute_pmsg[i]);
        }
        for (i = 0; i < 10; i++) {
            delete_string(hoopz_attribute_ptoggle[i]);
        }
        delete_string(hoopz_attribute_points_pmsg);
        for (i = 0; i < 11; i++) {
            delobj(hoopz_attribute_boxsprs[i]);
        }
    }
}

static ostring_t *attrib_select_names[12] = { NULL };

int adjust_select_index = 0;
int num_adjust_selects = 12;

/*
================
hoopz_adjust_select_for_teams_handler

Updates the mugshot, roster statistics, and full name displayed for the currently highlighted player of attrib_team
================
*/
void hoopz_adjust_select_for_teams_handler(void)
{
    char rname1[40];

    change_img_tmu(attrib_mug, teaminfo[attrib_team].p_spd[adjust_select_index].pii_mug, 0x4E41);
    update_roster_stats(339, 93, &teaminfo[attrib_team].p_spd[adjust_select_index], 0, 0);
    delete_multiple_strings(757, -1);
    sprintf(rname1, "%s %s", teaminfo[attrib_team].p_spd[adjust_select_index].szfirst,
            teaminfo[attrib_team].p_spd[adjust_select_index].szlast);
    set_text_font(7);
    set_string_id(757);
    set_text_position(342, 140, 58.0f);
    sprintf(str_buffer, "\e%dj\e%dc%s", 10, 0xFFFFFFFF, rname1);
    oputs(str_buffer);
}

/*
================
hoopz_adjust_select_for_players

Fills the selection list with the last names of the players on attrib_team and sets up the list position and selection callback
================
*/
void hoopz_adjust_select_for_players(void)
{
    int i;

    for (i = 0; i < teaminfo[attrib_team].num_player; i++) {
        strcpy(szadjust_select_strings[i], teaminfo[attrib_team].p_spd[i].szlast);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 142;
    adjust_select_y = 278;
    adjust_select_viewall = 1;
    num_adjust_selects = teaminfo[attrib_team].num_player;
    pszattrib_select_func = hoopz_adjust_select_for_teams_handler;
    pszattrib_push_func = NULL;
}

static float city_names_ys[7] = { 285.0f, 269.0f, 253.0f, 233.0f, 212.0f, 196.0f, 180.0f };

/*
================
hoopz_adjust_select_for_teams

Fills the selection list with the names of the 29 league teams and sets up the list position
================
*/
void hoopz_adjust_select_for_teams(void)
{
    int i;

    for (i = 0; i < 29; i++) {
        strcpy(szadjust_select_strings[i], teaminfo[i].szSelName);
    }
    num_view_adjust_select = 7;
    adjust_select_index = 0;
    adjust_select_x = 142;
    adjust_select_y = 291;
    adjust_select_viewall = 1;
    num_adjust_selects = 29;
    pszattrib_select_func = NULL;
    pszattrib_push_func = NULL;
}

/*
================
hoopz_adjust_show_select_names

Redraws the visible entries of the selection list around the highlighted middle item
================
*/
void hoopz_adjust_show_select_names(void)
{
    int i;
    int k;
    int l;

    set_string_id(0x4DEB);
    set_text_z_inc(0.01f);
    set_text_font(7);
    k = adjust_select_index - num_view_adjust_select / 2;
    l = k;
    if (k < 0) {
        k += num_adjust_selects;
    }
    for (i = 0; i < num_view_adjust_select; i++) {
        if (attrib_select_names[i]) {
            delete_string(attrib_select_names[i]);
        }
        attrib_select_names[i] = NULL;
        set_text_position(adjust_select_x - 3, (int) (city_names_ys[i] - 8.0f - 6.0f), 25.7f);
        if (adjust_select_viewall || (l >= 0 && l < num_adjust_selects)) {
            sprintf(str_buffer, "\e%dj\e%dc%s", 10, i == num_view_adjust_select / 2 ? 0xFFFFFF00 : 0xFFFFFFFF,
                    szadjust_select_strings[k]);
            attrib_select_names[i] = oputs(str_buffer);
        }
        k++;
        l++;
        if (k >= num_adjust_selects) {
            k -= num_adjust_selects;
        }
    }
}

/*
================
hoopz_adjust_clean_select_process

Clears the stored pointer to the selection list process
================
*/
void hoopz_adjust_clean_select_process(void)
{
    HoopzAttribSelectProc = NULL;
}

/*
================
hoopz_adjust_clean_select_names_only

Deletes the text strings shown in the selection list and clears the selection process pointer
================
*/
void hoopz_adjust_clean_select_names_only(void)
{
    int i;

    for (i = 0; i < num_view_adjust_select; i++) {
        if (attrib_select_names[i]) {
            delete_string(attrib_select_names[i]);
            attrib_select_names[i] = NULL;
        }
    }
    hoopz_adjust_clean_select_process();
}

/*
================
hoopz_adjust_wipe_select_names

Clears the array of selection list string pointers without deleting the strings
================
*/
void hoopz_adjust_wipe_select_names(void)
{
    int i;

    for (i = 0; i < num_view_adjust_select; i++) {
        attrib_select_names[i] = NULL;
    }
}

/*
================
hoopz_adjust_clean_select_names

Deletes the selection list strings and clears the selection process pointer
================
*/
void hoopz_adjust_clean_select_names(void)
{
    hoopz_adjust_clean_select_names_only();
    hoopz_adjust_clean_select_process();
}

/*
================
hoopz_attrib_select_process

Runs as a process to scroll the selection list up and down, trigger callbacks on movement or left and right presses, and leave on a button press.
Sets nExitHoopzSelAttrib to 1 to confirm or 2 to cancel.
================
*/
void hoopz_attrib_select_process(int *null_args)
{
    int sw_curr = 0;
    int sw_curr_old;
    int sw_curr_deb;
    int pnum;

    pnum = new_p_status;
    hoopz_cursor_reset();

    while (!nExitHoopzSelAttrib) {
        sw_curr_old = sw_curr;
        sw_curr = get_joy_val_cur(pnum);
        sw_curr_deb = (hoopz_check_cursor_directions(sw_curr, sw_curr_old) ^ sw_curr) & sw_curr;

        if (sw_curr_deb & 3) {
            if (sw_curr_deb & 1) {
                adjust_select_index--;
                if (adjust_select_index < 0) {
                    adjust_select_index += num_adjust_selects;
                }
                hoopz_adjust_show_select_names();
                if (pszattrib_select_func) {
                    ((void (*)(void)) pszattrib_select_func)();
                }
                snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
            } else if (sw_curr_deb & 2) {
                adjust_select_index++;
                if (adjust_select_index >= num_adjust_selects) {
                    adjust_select_index -= num_adjust_selects;
                }
                hoopz_adjust_show_select_names();
                if (pszattrib_select_func) {
                    ((void (*)(void)) pszattrib_select_func)();
                }
                snd_scall_bank(addition_bnk_str, 22, 185, 127, 10);
            }
        }

        if (sw_curr_deb & 0xC) {
            if (pszattrib_push_func) {
                ((void (*)(void)) pszattrib_push_func)();
            }
        }

        butn_sws_old = butn_sws;
        butn_sws = select_get_but_val_cur(pnum, 3, 0);
        butn_sws_deb = (butn_sws_old ^ butn_sws) & butn_sws;
        if (butn_sws_deb) {
            snd_scall_bank(cursor_bnk_str, 40, 185, 127, 10);
            while (select_get_but_val_cur(pnum, 3, 0)) {
                sleep(1);
            }
            if (butn_sws & 2) {
                nExitHoopzSelAttrib = 2;
            } else {
                nExitHoopzSelAttrib = 1;
            }
        }

        sleep(1);
    }

    die(0);
}

/*
================
hoopz_adjust_player

Shows the roster of Team so the player can pick someone to edit, opening the attribute adjustment screen when bCreateP is 0.
Returns the chosen player index, or -1 if cancelled when bCreateP is set.
================
*/
int hoopz_adjust_player(int bCreateP, int Team)
{
    sprite_info_t *frame_sprs[6];
    sprite_info_t *logo_sprs;
    int i;
    int roster_stat_yoff[8] = { 22, 6, -10, -26, 22, 6, -10, -26 };

    attrib_team = Team;

    if (!bCreateP) {
        hoopz_create_options_backdrop("ADJUST ATTRIBUTES", &blank);
    }
    SetThickieInstructionText(3);

    frame_sprs[0] = beginobj(&tsbx_b, 142.0f, 217.0f, 50.0f, 0x4E38);

    set_string_id(1);
    set_text_font(8);
    set_text_color(-256);
    set_text_justification_mode(6);
    set_text_position(256, 317, 10.0f);
    sprintf(str_buffer, "SELECT PLAYER TO EDIT");
    oputs(str_buffer);

    logo_sprs = beginobj(teaminfo[attrib_team].pii_logo2, 158.0f, 97.0f, 20.0f, 0x4E37);

    frame_sprs[1] = _beginobj(NULL, &plyrfrmb, 344.0f, 220.0f, 80.0f, 0x4E38);
    frame_sprs[2] = _beginobj(NULL, &plyrfrmshdw, 339.0f, 125.0f, 80.0f, 0x4E38);
    frame_sprs[2]->w_scale = 1.1f;
    frame_sprs[2]->h_scale = 4.0f;
    generate_sprite_verts(frame_sprs[2]);
    frame_sprs[3] = _beginobj(NULL, &plyrfrmshdw, 339.0f, 152.0f, 81.0f, 0x4E38);
    frame_sprs[3]->w_scale = 1.2f;
    generate_sprite_verts(frame_sprs[3]);

    set_text_font(7);
    set_text_color(-1);
    set_string_id(6150);
    for (i = 0; i < 8; i++) {
        int xval = 344;    // our name

        set_text_position(i > 3 ? xval : xval - 60, roster_stat_yoff[i] + 93, 59.95f);
        sprintf(str_buffer, "\e%dj\e%dc%s", 8, 0xFFFFFFFF, stattitles[i]);
        oputs(str_buffer);
    }

    {
        int i;
        struct stat_plyr_data *p_spd;

        hoopz_adjust_select_for_players();
        hoopz_adjust_show_select_names();
        p_spd = teaminfo[attrib_team].p_spd;
        i = teaminfo[attrib_team].num_player;
        while (i--) {
            load_mugshot_tpage(p_spd->pii_mug);
            p_spd++;
        }
    }

    attrib_mug = _beginobj(NULL, teaminfo[attrib_team].p_spd[0].pii_mug, 288.0f, 296.0f, 79.0f, 0x4E41);
    hoopz_adjust_select_for_teams_handler();

    turn_transit_off(0);

    nExitHoopzSelAttrib = 0;
    HoopzAttribSelectProc = qcreate("mmenu", 601, hoopz_attrib_select_process, 0, 0, 0, 0);
    set_process_run_level(HoopzAttribSelectProc, 2560);

    while (!nExitHoopzSelAttrib) {
        sleep(1);
    }
    FreeThickieInstructionText();

    hoopz_adjust_clean_select_process();
    if (nExitHoopzSelAttrib == 1) {
        sleep(30);
    } else {
        sleep(2);
    }

    if (!bCreateP) {
        turn_transit_on();
    }

    delete_multiple_textures(0x4E41, -1);
    hoopz_adjust_clean_select_names();
    delete_multiple_strings(6150, -1);
    delete_multiple_strings(757, -1);
    delete_multiple_strings(751, -1);
    delete_multiple_strings(0, -1);
    delete_multiple_strings(1, -1);
    for (i = 0; i < 4; i++) {
        delobj(frame_sprs[i]);
    }
    delobj(attrib_mug);
    delobj(logo_sprs);

    if (!bCreateP && nExitHoopzSelAttrib == 1) {
        del1c(0, -1);
        del1c(1, -1);

        cppnum = adjust_select_index;
        if (cppnum == -1) {
            cppnum = 0;
        }
        hoopz_adjust_player_cp(&teaminfo[attrib_team].p_spd[adjust_select_index], 1);
    }

    if (nExitHoopzSelAttrib == 2 && bCreateP) {
        adjust_select_index = -1;
    }

    return adjust_select_index;
}

/*
================
SRClear

Deletes all attribute screen text strings, box sprites, and selection list names and clears their pointers
================
*/
void SRClear(void)
{
    int i;

    for (i = 0; i < 11; i++) {
        delete_string(hoopz_attribute_pmsg[i]);
        hoopz_attribute_pmsg[i] = NULL;
    }
    for (i = 0; i < 10; i++) {
        delete_string(hoopz_attribute_ptoggle[i]);
        hoopz_attribute_ptoggle[i] = NULL;
    }
    delete_string(hoopz_attribute_points_pmsg);
    hoopz_attribute_points_pmsg = NULL;
    for (i = 0; i < 11; i++) {
        delobj(hoopz_attribute_boxsprs[i]);
        hoopz_attribute_boxsprs[i] = NULL;
    }
    for (i = 0; i < 12; i++) {
        delete_string(attrib_select_names[i]);
        attrib_select_names[i] = NULL;
    }
}
