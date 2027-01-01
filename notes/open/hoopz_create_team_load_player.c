// hoopz_create_team_load_player (nba/seltm_.c, 192 bytes): the stores to creatp_obj_data, createp_p_spd and p_spd come in another order
// OPEN: 13 of 48 instructions differ. Tried more than 50 forms: the three assignments in every order, chained and inside of one another, the
// player block reached through player_blocks, player_blocks[0] or creatp_obj_data. The best (9 of 49) reads p_spd again and makes
// hoopz_create_team worse.

/*
================
hoopz_create_team_load_player

Loads the head, body and textures for previewing p_spd and starts the display process
================
*/
void hoopz_create_team_load_player(struct stat_plyr_data *p_spd)
{
    creatp_obj_data = &player_blocks[0];
    createp_p_spd = creatp_obj_data->p_spd = p_spd;

    load_player_head(1, 0, p_spd, &creatp_obj_data->head_model, &creatp_obj_data->f_headsc);
    load_player_model(p_spd->HoopzModel, &creatp_obj_data->body_model, &creatp_obj_data->jnum_model, &creatp_obj_data->reflect_model);
    load_player_textures();

    PlayerProcFlag = 0;
    HoopzDrawPlayerProc = qcreate("player", 4007, proc_player_display, 0, 0, 0, 0);
    ShowCreatedPlayer = 1;
}
