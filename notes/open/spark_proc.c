// spark_proc (nba/sel_.c, 312 bytes): 29 of 78 instructions differ: a second copy of the sprite id and with it the stack frame
/*
OPEN: the original reads args[2] into $s0 once (original line 115), adds 0x6543 to it in front of beginobj() and copies the sum to $s4, which is what del1c() gets. The records
have no local for it. Tried: args[2] written in the three places (46 differ), `id + 0x6543` written twice (38), the same with the sum the other way round or with flash_obj->id for del1c (41 to 57), id set and then
added to in several ways (29 to 38), `w = id = args[2]` (29). The local `id` of this version is ours and isn't in the records.
The draft lacks the saved copy of id. Earlier addition ties. Chaining gives 38 and deriving from width gives 51.
*/
/*
================
spark_proc

Plays the nine-frame spark animation on a chosen menu item and ends itself. Its process arguments are x, y, width scale and height
scale; the third argument also offsets the sprite id.
================
*/
void spark_proc(int *null_args)
{
    sprite_info_t *flash_obj;
    int i;
    float ax;
    float ay;
    float x;
    float y;
    float w;
    float h;
    int *args;
    int id;                                                // our name

    args = cur_proc->pargs;
    x = args[0];
    y = args[1];
    id = args[2];
    w = id;
    h = args[3];
    ax = 16.0f;
    ay = -16.0f;

    flash_obj = beginobj(spark_imgs[0], x - ax + 16.5f, y + ay + 17.0f, 5.0f, 10);
    id += 0x6543;
    flash_obj->id = id;
    flash_obj->w_scale = w;
    flash_obj->h_scale = h;
    flash_obj->state.alpha_rgb_dst_function = 4;
    generate_sprite_verts(flash_obj);

    for (i = 0; i < sizeof(spark_imgs) / sizeof(spark_imgs[0]) - 1; i++) {
        change_img_tmu(flash_obj, spark_imgs[i], 10);
        sleep(2);
    }

    del1c(id, -1);
    die(0);
}
