// setblockshotvels (nba/player.c, 1668 bytes): 88 of 417 instructions differ
/*
OPEN: 88 of 417 instructions differ, including 35 register and 18 stack slot differences.
The frame takes 272 bytes instead of 256. No close relative was found. Setting tz to 15 before the distance test at 4531 improved 137 to 88.
Using the literal in place of a gave 143 and 94. A possible overwritten x target before
the z load at 4552 made no difference in any of the four versions and was discarded.
The full quadratic as in setshotvels tied at 88, as did grouping the wrist coordinates, declaring rim_pt first or using a player alias.
Multiplying gravity by time first gave 109.
*/

/*
================
setblockshotvels

Aims a block 21 frames ahead using the requested joint or the midpoint of the wrists.
Limits the jump speed and estimates the time to land.
================
*/
void setblockshotvels(obj_3d *pobj, int seq, int frame, int joint)
{
    float ax;
    float ax2;
    float ay;
    float ay2;
    float az;
    float az2;
    float tx;
    float ty;
    float tz;
    float time;
    float vxz;
    float min_xzv;
    float max_xzv;
    float min_yv;
    float max_yv;
    float rim_pt[3];
    float a;                                               // our name
    float b;
    float root1;
    float root2;
    int angle_to_rim;
    int air_time;

    time = 21.0f;
    max_xzv = 0.55f;
    min_xzv = 0.0f;
    min_yv = 1.25f;

    switch (game_info.ball_mode) {
    case 1:
        max_yv = (player_blocks[ball_obj.int_receiver].odata.flags & PF_ALLYDUNKER) ? 1.45f : 1.3f;
        break;
    case -1:
        max_yv = (player_blocks[game_info.ball_handler].odata.flags & PF_SHOOTING) ? 1.45f : 1.3f;
        break;
    case 0:
    case 3:
    case 4:
    case -2:
    default:
        max_yv = 1.7f;
        break;
    }

    if (pobj->flags & PF_TURBO) {
        min_yv *= 1.2;
        max_yv *= 1.1;
    }

    if (joint == JOINT_BWRIST) {
        get_joint_position_rel(pobj, seq, frame, JOINT_LWRIST, pobj->tgt_fwd, &ax, &ay, &az, 0.0f, 0.0f, 0.0f);
        get_joint_position_rel(pobj, seq, frame, JOINT_RWRIST, pobj->tgt_fwd, &ax2, &ay2, &az2, 0.0f, 0.0f, 0.0f);
        ax = (ax + ax2) * 0.5f;
        ay = (ay + ay2) * 0.5f;
        az = (az + az2) * 0.5f;
    } else {
        get_joint_position_rel(pobj, seq, frame, joint, pobj->tgt_fwd, &ax, &ay, &az, 0.0f, 0.0f, 0.0f);
    }

    ax += pobj->x;
    az += pobj->z;

    rim_pt[0] = game_info.active_goal ? 123.38261f : -123.38261f;
    rim_pt[1] = 0.0f;
    rim_pt[2] = 0.0f;

    tx = ball_obj.odata.x + time * ball_obj.odata.vx;
    tz = ball_obj.odata.z + time * ball_obj.odata.vz;
    ty = ball_obj.odata.y + time * ball_obj.odata.vy + (time * time) * -0.025f;

    if (game_info.ball_handler != -1
            && !(player_blocks[game_info.ball_handler].odata.flags & (PF_SHOOTING | PF_DUNKER | PF_LAYUP))) {
        angle_to_rim = ptangle(&player_blocks[game_info.ball_handler].odata.x, rim_pt);
        tz = 15.0f;
        if (distxz[((bbplyr_data *) pobj)->plyrnum][game_info.ball_handler] < 15.0f) {
            max_xzv *= 0.5f;
            tz = 18.0f;
        }

        tx = ball_obj.odata.x + isin(angle_to_rim) * tz;
        tz = ball_obj.odata.z + icos(angle_to_rim) * tz;

        if (distxz[((bbplyr_data *) pobj)->plyrnum][game_info.ball_handler] <= 8.0f
                && plyr_bearing(player_blocks[game_info.ball_handler].plyrnum, ((bbplyr_data *) pobj)->plyrnum) <= 256) {
            max_xzv *= 0.25f;
            // The x target comes from the player's z coordinate.
            tx = player_blocks[((bbplyr_data *) pobj)->plyrnum].odata.z;
        }

        ty = ball_obj.odata.y + 20.0f;
    } else if (plyr_behind_backboard(pobj) == 1) {
        min_xzv = 0.6f;
        max_xzv = 0.6f;
        max_yv = 1.5f;
        min_yv = 1.5f;
    }

    pobj->vx = (tx - ax) / time;
    pobj->vy = (ty - ay) / time - time * -0.0275f;
    pobj->vz = (tz - az) / time;

    vxz = sqrtf(pobj->vx * pobj->vx + pobj->vz * pobj->vz);

    if (pobj->vy > max_yv) {
        pobj->vy = max_yv;
    }
    if (pobj->vy < min_yv) {
        pobj->vy = min_yv;
    }

    if (vxz > max_xzv) {
        pobj->vx = pobj->vx / vxz * max_xzv;
        pobj->vz = pobj->vz / vxz * max_xzv;
        pobj->vy = max_yv;
    }

    if (vxz < min_xzv) {
        pobj->vx = 0.0f * icos(pobj->tgt_fwd) + min_xzv * isin(pobj->tgt_fwd);
        pobj->vz = 0.0f * isin(pobj->tgt_fwd) + min_xzv * icos(pobj->tgt_fwd);
        pobj->vy = max_yv;
    }

    a = -0.0275f;
    b = pobj->vy;
    root1 = (-b + sqrtf(b * b)) / (2.0f * a);
    root2 = (-b - sqrtf(b * b)) / (2.0f * a);
    air_time = 1;
    if (root1 > 1.0f) {
        air_time = (int) (root1 + 0.9f);
    }
    if (root2 > 1.0f) {
        air_time = (int) (root2 + 0.9f);
    }

    ((bbplyr_data *) pobj)->flight_time = 0;
    ((bbplyr_data *) pobj)->total_time = air_time;
}
