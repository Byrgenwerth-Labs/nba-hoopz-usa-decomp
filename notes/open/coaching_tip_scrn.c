// coaching_tip_scrn (nba/select.c, 740 bytes): 11 of 185 instructions differ: where the constants 0.0f and 16.0f are loaded, and their registers
/*
OPEN: all of the function and its texts are the original's. The original loads 0.0f for the end of the loop on its own ($f21, 16.0f in $f22); here the compiler takes it from the
register of beginobj()'s first argument and gives the two constants the other way round. Tried: `!= 0` and no comparison for `!= 0.0f`, `for (;;)` with a break, i++ on its own
line, `ypos = ypos + 16`, 0 for beginobj()'s 0.0f, ypos set earlier.
Constants 0 and 16 use different saved registers. Advancing on the y offset load gives 23, double zero 17.
*/
/*
================
coaching_tip_scrn

Displays a randomly chosen coaching tip screen, waits for any active player to press an action button, reloads the
in-game music if the quarter is in range, and cleans up the screen
================
*/
void coaching_tip_scrn(void)
{
    static coach_msg_t hint2_txt[6] = {
        { "super dunks", -50.0f },
        { "press the turbo and shoot buttons", -20.0f },
        { "while running toward the basket.", -20.0f },
        { " ", -20.0f },
        { "remember, some players have more", -20.0f },
        { "spectacular dunks than others!", 0.0f }
    };
    static coach_msg_t hint4_txt[8] = {
        { "jump shot pass", -50.0f },
        { "press and hold the shoot button,", -20.0f },
        { "then press the pass button.  this", -20.0f },
        { "allows you to dish off to your", -20.0f },
        { "teammate.", -20.0f },
        { " ", -20.0f },
        { "this is most effective when you are", -20.0f },
        { "about to be rejected!", 0.0f }
    };
    static coach_msg_t hint5_txt[8] = {
        { "accurate jump shots", -50.0f },
        { "increase the chances of a jump", -20.0f },
        { "shot going in by releasing the shoot", -20.0f },
        { "button at the peak of your jump.", -20.0f },
        { " ", -20.0f },
        { "avoid being rejected by holding on", -20.0f },
        { "to the ball until the defender is", -20.0f },
        { "out of position.", 0.0f }
    };
    static coach_msg_t hint6_txt[7] = {
        { "juke move", -50.0f },
        { "when running, quickly tap the", -20.0f },
        { "turbo button twice. this will cause", -20.0f },
        { "you to juke around your opponent.", -20.0f },
        { " ", -20.0f },
        { "while spinning you're less likely to", -20.0f },
        { "get cleared out by an opponent!", 0.0f }
    };
    static coach_msg_t hint7_txt[7] = {
        { "clearing out", -50.0f },
        { "when facing your opponent, press", -20.0f },
        { "the turbo and pass buttons at the", -20.0f },
        { "same time. this will clear him out!", -20.0f },
        { " ", -20.0f },
        { "remember, small players can't", -20.0f },
        { "clear out big players!", 0.0f }
    };
    static coach_msg_t hint8_txt[5] = {
        { "protect the ball", -50.0f },
        { "when standing in position with", -20.0f },
        { "the ball, quickly tap the turbo", -20.0f },
        { "button. this will cause the player", -20.0f },
        { "to protect the ball!", 0.0f }
    };
    static coach_msg_t hint9_txt[6] = {
        { "turbo pass", -50.0f },
        { "press the turbo and pass buttons at", -20.0f },
        { "the same time for a fast pass.", -20.0f },
        { " ", -20.0f },
        { "turbo passes are less likely to be", -20.0f },
        { "intercepted by the defense!", 0.0f }
    };
    static coach_msg_t hint10_txt[5] = {
        { "super jumps", -50.0f },
        { "jump extra high when shooting,", -20.0f },
        { "blocking, or rebounding by pressing", -20.0f },
        { "the turbo and shoot buttons at the", -20.0f },
        { "same time!", 0.0f }
    };
    static coach_msg_t hint11_txt[7] = {
        { "dunk pass", -50.0f },
        { "to avoid having your dunk blocked,", -20.0f },
        { "pass off to your teammate.", -20.0f },
        { " ", -20.0f },
        { "this is most effective when your", -20.0f },
        { "teammate is open for a three point", -20.0f },
        { "shot!", 0.0f }
    };
    static coach_msg_t hint12_txt[7] = {
        { "layups", -50.0f },
        { "when running at the hoop, quickly", -20.0f },
        { "press the turbo and shoot buttons!", -20.0f },
        { " ", -20.0f },
        { "holding the shoot button delays", -20.0f },
        { "the release of the ball. use this", -20.0f },
        { "to fake out your opponent!", 0.0f }
    };
    static coach_msg_t hint13_txt[5] = {
        { "hotspots", -50.0f },
        { "each player has a secret hotspot!", -20.0f },
        { " ", -20.0f },
        { "shooting from a hotspot greatly", -20.0f },
        { "increases the shot percentage!", 0.0f }
    };
    static coach_msg_t hint14_txt[7] = {
        { "lean-out jumper", -50.0f },
        { "if you are facing straight up or", -20.0f },
        { "down, press the directional button", -20.0f },
        { "to the left or right!", -20.0f },
        { " ", -20.0f },
        { "holding the shoot button delays the", -20.0f },
        { "release of the ball!", 0.0f }
    };
    static coach_msg_t hint15_txt[8] = {
        { "hot streak", -50.0f },
        { "when a player scores 3 consecutive", -20.0f },
        { "baskets, he is on fire!", -20.0f },
        { " ", -20.0f },
        { "when a player goes on a hot streak,", -20.0f },
        { "give him the ball!  he will remain", -20.0f },
        { "hot for several shots or until the", -20.0f },
        { "other team scores.", 0.0f }
    };
    static coach_msg_t hint16_txt[8] = {
        { "double-dunks", -50.0f },
        { "when a player is in a dunk, his", -20.0f },
        { "teammate can also start a dunk.", -20.0f },
        { "the player with the ball can then", -20.0f },
        { "press the pass button to lob the", -20.0f },
        { "ball to his teammate.", -20.0f },
        { "", -20.0f },
        { "try for 3 in a row!", 0.0f }
    };
    static coach_msg_t hint17_txt[7] = {
        { "drone control", -50.0f },
        { "cause a teammate controlled by the", -20.0f },
        { "cpu to shoot or pass by pressing", -20.0f },
        { "your own shoot or pass buttons.", -20.0f },
        { " ", -20.0f },
        { "pass to your drone when he is under", -20.0f },
        { "the hoop for a quick dunk.", 0.0f }
    };
    static coach_msg_t hint18_txt[7] = {
        { "fade-away jumper", -50.0f },
        { "just as you jump up for a shot, press", -20.0f },
        { "the directional button in the opposite", -20.0f },
        { "direction your player is facing.", -20.0f },
        { " ", -20.0f },
        { "holding the shoot button delays the", -20.0f },
        { "release of the ball!", 0.0f }
    };
    static coach_msg_t hint19_txt[7] = {
        { "player attributes", -50.0f },
        { "for maximum success, pay attention", -20.0f },
        { "to your player's strengths and", -20.0f },
        { "weaknesses.  play big guys near the", -20.0f },
        { "hoop, and small guys outside.", -20.0f },
        { " ", -20.0f },
        { "big guys are poor 3 point shooters!", 0.0f }
    };
    static coach_msg_t hint20_txt[8] = {
        { "power attribute", -50.0f },
        { "the greater a player's power rating,", -20.0f },
        { "the harder it is to clear him out", -20.0f },
        { "or to block his dunks.  try to avoid", -20.0f },
        { "size mismatches. ", -20.0f },
        { " ", -20.0f },
        { "powerful guys tend to hold on to", -20.0f },
        { "the ball when cleared out!", 0.0f }
    };
    static coach_msg_t hint21_txt[8] = {
        { "alley-oop play", -50.0f },
        { "when your teammate has the ball,", -20.0f },
        { "drive the open lane toward the hoop", -20.0f },
        { "and press turbo and shoot.", -20.0f },
        { "once airborne, your teammate must", -20.0f },
        { "quickly pass you the ball!", -20.0f },
        { "", -20.0f },
        { "try for 3 in a row!", 0.0f }
    };
    static coach_msg_t hint22_txt[6] = {
        { "teamwork", -50.0f },
        { "a combination of 3 consecutive", -20.0f },
        { "alley-oops or double-dunks will", -20.0f },
        { "put your team in the zone!", -20.0f },
        { " ", -20.0f },
        { "don't be a ball hog!", 0.0f }
    };
    static coach_msg_t hint23_txt[8] = {
        { "steal attribute", -50.0f },
        { "the greater a player's steal rating,", -20.0f },
        { "the more effective his swiping", -20.0f },
        { "becomes. he will also intercept", -20.0f },
        { "more passes!", -20.0f },
        { " ", -20.0f },
        { "smaller, quicker players are very", -20.0f },
        { "skilled at stealing the ball.", 0.0f }
    };
    static coach_msg_t hint24_txt[8] = {
        { "dunk attribute", -50.0f },
        { "the greater a player's dunk rating,", -20.0f },
        { "the more spectacular his dunks. a", -20.0f },
        { "player with a five dunk rating will", -20.0f },
        { "perform just layups.", -20.0f },
        { " ", -20.0f },
        { "layups are generally less", -20.0f },
        { "successful than dunks.", 0.0f }
    };
    static coach_msg_t hint25_txt[7] = {
        { "speed attribute", -50.0f },
        { "the greater a player's speed rating,", -20.0f },
        { "the faster he moves.  usually, the", -20.0f },
        { "faster players are less powerful", -20.0f },
        { "and therefore get cleared out more.", -20.0f },
        { " ", -20.0f },
        { "match speed against speed.", 0.0f }
    };
    static coach_msg_t hint27_txt[6] = {
        { "power-ups", -50.0f },
        { "on the versus screen, press the", -20.0f },
        { "controller buttons to select an", -20.0f },
        { "icon combination. to enter the", -20.0f },
        { "combo, move the controller up,", -20.0f },
        { "down, left, or right.", 0.0f }
    };
    static coach_msg_t hint28_txt[7] = {
        { "lean-in jumper", -50.0f },
        { "just as you jump up for a shot, push", -20.0f },
        { "the directional button in the", -20.0f },
        { "direction your player is facing!", -20.0f },
        { " ", -20.0f },
        { "holding the shoot button delays the", -20.0f },
        { "release of the ball!", 0.0f }
    };
    static coach_msg_t hint29_txt[7] = {
        { "smart turbo usage", -50.0f },
        { "the amount of turbo remaining is", -20.0f },
        { "displayed with each human player.", -20.0f },
        { " ", -20.0f },
        { "all turbo actions deplete this", -20.0f },
        { "amount, so conserve just enough for", -20.0f },
        { "that all important next move!", 0.0f }
    };
    static coach_msg_t hint30_txt[6] = {
        { "substitutions", -50.0f },
        { "some players may become fatigued", -20.0f },
        { "during the second half!  try", -20.0f },
        { "substituting those players with", -20.0f },
        { "fresh players at halftime.", -20.0f },
        { " ", 0.0f }
    };
    static coach_msg_t hint31_txt[4] = {
        { "burst of speed", -50.0f },
        { "avoid pesky defenders and increase", -20.0f },
        { "the speed of your player by holding", -20.0f },
        { "down the turbo button.", 0.0f }
    };
    static coach_msg_t hint32_txt[7] = {
        { "court awareness", -50.0f },
        { "locate a player's position when he", -20.0f },
        { "is off screen by watching for his", -20.0f },
        { "arrow.  try to anticipate his moves.", -20.0f },
        { " ", -20.0f },
        { "even when off screen, try to stay", -20.0f },
        { "away from opposing players!", 0.0f }
    };
    static coach_msg_t hint33_txt[7] = {
        { "smart play", -50.0f },
        { "an open player is more likely to", -20.0f },
        { "make a basket, so pass to your open", -20.0f },
        { "teammate whenever possible!", -20.0f },
        { " ", -20.0f },
        { "try to anticipate your opponent's", -20.0f },
        { "next move before he makes it!", 0.0f }
    };
    static coach_msg_t hint34_txt[5] = {
        { "secret power-ups", -50.0f },
        { "the players can be powered-up with", -20.0f },
        { "super human abilities.  try special", -20.0f },
        { "button combinations", -20.0f },
        { "during the versus screen!", 0.0f }
    };
    static coach_msg_t hint35_txt[6] = {
        { "strong defense", -50.0f },
        { "you can decrease the chances of", -20.0f },
        { "an opponent's shot going in by", -20.0f },
        { "getting real close to him!", -20.0f },
        { " ", -20.0f },
        { "clear him out, steal the ball!", 0.0f }
    };
    static coach_msg_t hint36_txt[7] = {
        { "passing attribute", -50.0f },
        { "the greater a player's pass", -20.0f },
        { "rating, the faster he passes.", -20.0f },
        { " ", -20.0f },
        { "it is more difficult to intercept a", -20.0f },
        { "quick pass than a slow pass.  you", -20.0f },
        { "should always try a turbo pass.", 0.0f }
    };
    static coach_msg_t hint37_txt[7] = {
        { "blocking attribute", -50.0f },
        { "the greater a player's block", -20.0f },
        { "rating, the better he is at blocking", -20.0f },
        { "dunks and regular jump shots.", -20.0f },
        { " ", -20.0f },
        { "it is also harder for someone to", -20.0f },
        { "drive by him for a dunk.", 0.0f }
    };
    static coach_msg_t hint38_txt[5] = {
        { "hidden clutch attribute", -50.0f },
        { "the greater a player's hidden", -20.0f },
        { "clutch rating, the more chance", -20.0f },
        { "he will make a great play in the", -20.0f },
        { "final seconds of any period!", 0.0f }
    };
    static coach_msg_t hint39_txt[7] = {
        { "stats pages", -50.0f },
        { "on the stats page, the steals", -20.0f },
        { "category includes slap-aways and", -20.0f },
        { "clear-outs of ball handlers.", -20.0f },
        { " ", -20.0f },
        { "the injured category represents how", -20.0f },
        { "many times you were cleared out!", 0.0f }
    };
    static coach_msg_t hint40_txt[7] = {
        { "layup out of dunks", -50.0f },
        { "when a player is in a dunk, he can", -20.0f },
        { "press the shoot button to lob the", -20.0f },
        { "the ball toward the hoop.", -20.0f },
        { "", -20.0f },
        { "this is most effective if your dunk", -20.0f },
        { "is about to get blocked.", 0.0f }
    };
    static coach_msg_t hint41_txt[6] = {
        { "on demand layups", -50.0f },
        { "run toward the basket without", -20.0f },
        { "holding down the turbo button.", -20.0f },
        { "then press the turbo and shoot", -20.0f },
        { "buttons.  release shoot button", -20.0f },
        { "to layup the ball.", 0.0f }
    };
    static coach_msg_t hint42_txt[8] = {
        { "stronger customized players", -50.0f },
        { "you can use awarded trivia", -20.0f },
        { "points to increase your players", -20.0f },
        { "attributes.", -20.0f },
        { " ", -20.0f },
        { "You receive 5 attribute points", -20.0f },
        { "for every 20 trivia points", -20.0f },
        { "awarded!", 0.0f }
    };
    static coach_msg_t hint43_txt[6] = {
        { "shot swatting", -50.0f },
        { "when swatting at a jump shot, hold", -20.0f },
        { "the block button down until your", -20.0f },
        { "opponent releases the ball, then", -20.0f },
        { "release the block button to follow", -20.0f },
        { "through with the swat.", 0.0f }
    };
    static coach_msg_t hint44_txt[7] = {
        { "hidden rebound attribute", -50.0f },
        { "the greater a player's hidden", -20.0f },
        { "rebound rating, the more chance", -20.0f },
        { "that he will snag the rebound", -20.0f },
        { "from a crowd of players. he", -20.0f },
        { "will also jump higher when", -20.0f },
        { "trying to rebound.", 0.0f }
    };
    static coach_msg_t hint45_txt[7] = {
        { "successful rebounding", -50.0f },
        { "wait until the ball has hit the rim", -20.0f },
        { "before pressing the block button.", -20.0f },
        { "", -20.0f },
        { "auto rebounding may also occur", -20.0f },
        { "if you are near the basket for a", -20.0f },
        { "missed shot.", 0.0f }
    };
    static coach_msg_t hint46_txt[9] = {
        { "speeding up play", -50.0f },
        { "players can usually advance through", -20.0f },
        { "non-game screens or sequences by", -20.0f },
        { "pushing one or more of their action", -20.0f },
        { "buttons.", -20.0f },
        { "", -20.0f },
        { "be sure to try various button and", -20.0f },
        { "stick combos on the versus screen", -20.0f },
        { "to find cool power ups!", 0.0f }
    };
    static coach_msg_t *hint_list[43] = {
        hint2_txt, hint4_txt, hint5_txt, hint6_txt, hint7_txt, hint8_txt, hint9_txt, hint10_txt, hint11_txt,
        hint12_txt, hint13_txt, hint14_txt, hint15_txt, hint16_txt, hint17_txt, hint18_txt, hint19_txt, hint20_txt,
        hint21_txt, hint22_txt, hint23_txt, hint24_txt, hint25_txt, hint27_txt, hint28_txt, hint29_txt, hint30_txt,
        hint31_txt, hint32_txt, hint33_txt, hint34_txt, hint35_txt, hint36_txt, hint37_txt, hint38_txt, hint39_txt,
        hint40_txt, hint41_txt, hint42_txt, hint43_txt, hint44_txt, hint45_txt, hint46_txt
    };
    coach_msg_t *phint;
    sprite_info_t *obj;
    float ypos;
    int i;

    normal_screen();
    obj = beginobj(&coach, 0.0f, 416.0f, 100.0f, 20);
    obj->id = 50;
    obj->h_scale = 1.17f;
    generate_sprite_verts(obj);

    set_string_id(5);
    set_text_z_inc(0.01f);
    set_text_font(15);
    set_text_color(-1);
    set_text_position(20, 349, 40.1f);
    sprintf(str_buffer, "\e%djCOACHING TIPS", 8);
    oputs(str_buffer);
    SetThickieInstructionText(6);

    phint = hint_list[_convrandrng(43)];
    ypos = 286.0f;
    i = 0;
    set_string_id(5);
    set_text_z_inc(-0.01f);

    do {
        set_text_position(40, (int) ypos, 40.1f);
        if (i == 0) {
            set_text_color(0xFFFF8000);
            set_text_font(10);
            sprintf(str_buffer, "\e%dj%s", 0, phint->msg);
            oputs(str_buffer);
            set_text_color(-1);
            set_text_font(8);
            ypos += 16.0f;
        } else {
            sprintf(str_buffer, "\e%dj\e%dc%s", 4, 0xFFFFFFFF, phint[i].msg);
            oputs(str_buffer);
        }
        ypos += phint[i].yoff;
    } while (phint[i++].yoff != 0.0f);

    set_text_z_inc(0.0f);
    SS_BankLoad(4, "after3");
    turn_transit_off(1);

    while (1) {
        int sw; // our name

        sw = get_all_player_sw_current_active();
        if (sw & 0xF0) {
            break;
        }
        sleep(1);
    }

    turn_transit_on();
    SS_BankFree(game_tune_bnk_str);
    if (game_info.game_quarter >= 0 && game_info.game_quarter < 7) {
        select_game_tune();
        SS_BankLoad(4, game_tune_bnk_str);
        SS_MidiPlay(4);
    }

    FreeThickieInstructionText();
    nbakill(NULL, 0);
    delete_multiple_strings(5, -1);
    del1c(50, -1);
    delete_multiple_textures(20, -1);
}
