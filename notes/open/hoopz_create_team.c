// hoopz_create_team (nba/seltm_.c, 1488 bytes): two stores of the inlined hoopz_create_team_load_player() come in another order
// OPEN: 6 of 372 instructions differ, all from hoopz_create_team_load_player() (see there); the original's records also have one empty block
// more than ours. Without that function in the file the call isn't inlined.

/*
================
hoopz_create_team

Runs the customize-team screen: loads its textures, draws the menu, logo and preview player, runs the selection
process until exit, applies the chosen uniforms to the rosters, and cleans up
================
*/
void hoopz_create_team(void)
{
    int i;

    load_textures_into_tmu(team_select_textures_tbl);
    hoopz_create_options_backdrop("CUSTOMIZE TEAM", &blank);
    turn_transit_off(0);

    nChosenHoopzCreateTeamOption = 0;

    set_string_id(1);
    set_text_z_inc(0.01f);
    set_text_font(7);
    set_text_justification_mode(9);
    for (i = 0; i < 7; i++) {
        if (i == nChosenHoopzCreateTeamOption) {
            set_text_color(0xFFFFFF00);
        } else {
            set_text_color(0xFFFFFFFF);
        }
        set_text_position(123, CreatePlayYs[i], 2.9f);
        sprintf(str_buffer, "%s", pCreateTeamsItems[i]);
        hoopz_createteam_pmsg[i] = oputs(str_buffer);
    }

    set_text_justification_mode(8);
    for (i = 0; i < 5; i++) {
        if (i == nChosenHoopzCreateTeamOption) {
            set_text_color(0xFFFFFF00);
        } else {
            set_text_color(0xFFFFFFFF);
        }
        set_text_position(133, CreatePlayYs[i], 2.9f);
        switch (i) {
        case 0:
            sprintf(str_buffer, "%s", teaminfo[31].szhome);
            hoopz_createteam_ptoggle[i] = oputs(str_buffer);
            break;
        case 1:
            sprintf(str_buffer, "%s", teaminfo[31].szname);
            hoopz_createteam_ptoggle[i] = oputs(str_buffer);
            break;
        case 2:
            sprintf(str_buffer, "%s", teaminfo[31].szarenaname);
            hoopz_createteam_ptoggle[i] = oputs(str_buffer);
            break;
        case 3:
            sprintf(str_buffer, "%s",
                    CreateTeamUniformsStrings[hoopz_create_team_find_uniform_by_geoid(1, teaminfo[31].unihome)]);
            hoopz_createteam_ptoggle[i] = oputs(str_buffer);
            break;
        case 4:
            sprintf(str_buffer, "%s",
                    CreateTeamUniformsStrings[hoopz_create_team_find_uniform_by_geoid(0, teaminfo[31].uniaway)]);
            hoopz_createteam_ptoggle[i] = oputs(str_buffer);
            break;
        }
    }
    hoopz_createteam_ptoggle[i] = NULL;

    for (i = 0; i < 6; i++) {
        hoopz_options_bars[i] = beginobj(&cust_team1a, 10.0f, CreatePlayBarsYs[i], 20.0f, 0x4E36);
        hoopz_options_bars[i]->w_scale = 1.1f;
        generate_sprite_verts(hoopz_options_bars[i]);
    }

    hoopz_options_bars[6] = beginobj(&cust_team2a, 15.0f, 92.0f, 20.0f, 0x4E36);
    team1logo = beginobj(teaminfo[31].pii_logo2, 265.0f, 120.0f, 2.0f, 0x4E40);
    team1logo->id = 1;

    hoopz_create_team_load_player(&player_roster_shaq);
    hoopz_create_team_set_uniform(1, 0);

    nChosenHoopzCreateTeamOption = 0;
    nExitHoopzCreateTeam = 0;
    HoopzCreateTeamProc = qcreate("mmenu", 601, hoopz_create_team_select_process, 0, 0, 0, 0);
    set_process_run_level(HoopzCreateTeamProc, 0xA00);

    while (!nExitHoopzCreateTeam) {
        sleep(1);
    }

    hoopz_create_team_unload_uniforms();
    turn_transit_on();
    hoopz_create_team_set_uniforms();
    hoopz_create_team_free_player();
    unload_player_models();
    unload_player_heads();

    delete_multiple_textures(0x4E37, -1);
    delete_multiple_textures(0x4E38, -1);
    delete_multiple_strings(0, -1);
    delete_multiple_strings(1, -1);
    del1c(0, -1);
    del1c(1, -1);
}
