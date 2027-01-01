// pipe3d.c -- skeleton matrices, limb drawing, textures and 3D math

#include "common.h"

void mxm(float *m1, float *m2, float *m3);

float trigs[256] = {                                       // quarter-turn sine table, 0 to pi/2
    0.0f, 0.00616f, 0.01232f, 0.018479f, 0.024637f, 0.030795f, 0.036952f, 0.043107f, 0.04926f, 0.055411f,
    0.061561f, 0.067708f, 0.073853f, 0.079994f, 0.086133f, 0.092268f, 0.0984f, 0.104528f, 0.110653f, 0.116773f,
    0.122888f, 0.128999f, 0.135105f, 0.141206f, 0.147302f, 0.153392f, 0.159476f, 0.165554f, 0.171626f, 0.177691f,
    0.18375f, 0.189801f, 0.195845f, 0.201882f, 0.207912f, 0.213933f, 0.219946f, 0.225951f, 0.231948f, 0.237935f,
    0.243914f, 0.249883f, 0.255843f, 0.261793f, 0.267733f, 0.273663f, 0.279583f, 0.285492f, 0.29139f, 0.297277f,
    0.303153f, 0.309017f, 0.31487f, 0.32071f, 0.326539f, 0.332355f, 0.338158f, 0.343949f, 0.349727f, 0.355491f,
    0.361242f, 0.366979f, 0.372702f, 0.378411f, 0.384106f, 0.389786f, 0.395451f, 0.401102f, 0.406737f, 0.412356f,
    0.41796f, 0.423549f, 0.429121f, 0.434676f, 0.440216f, 0.445738f, 0.451244f, 0.456733f, 0.462204f, 0.467658f,
    0.473094f, 0.478512f, 0.483911f, 0.489293f, 0.494656f, 0.5f, 0.505325f, 0.510631f, 0.515918f, 0.521185f,
    0.526432f, 0.531659f, 0.536867f, 0.542053f, 0.54722f, 0.552365f, 0.557489f, 0.562593f, 0.567675f, 0.572735f,
    0.577774f, 0.582791f, 0.587785f, 0.592758f, 0.597707f, 0.602635f, 0.607539f, 0.61242f, 0.617278f, 0.622113f,
    0.626924f, 0.631711f, 0.636474f, 0.641213f, 0.645928f, 0.650618f, 0.655284f, 0.659925f, 0.66454f, 0.669131f,
    0.673696f, 0.678235f, 0.682749f, 0.687237f, 0.691698f, 0.696134f, 0.700543f, 0.704926f, 0.709281f, 0.71361f,
    0.717912f, 0.722186f, 0.726434f, 0.730653f, 0.734845f, 0.739009f, 0.743145f, 0.747253f, 0.751332f, 0.755383f,
    0.759405f, 0.763398f, 0.767363f, 0.771298f, 0.775204f, 0.779081f, 0.782928f, 0.786745f, 0.790532f, 0.79429f,
    0.798017f, 0.801714f, 0.805381f, 0.809017f, 0.812622f, 0.816197f, 0.81974f, 0.823253f, 0.826734f, 0.830184f,
    0.833602f, 0.836989f, 0.840344f, 0.843667f, 0.846958f, 0.850217f, 0.853444f, 0.856638f, 0.8598f, 0.862929f,
    0.866025f, 0.869089f, 0.87212f, 0.875117f, 0.878081f, 0.881012f, 0.88391f, 0.886774f, 0.889604f, 0.892401f,
    0.895163f, 0.897892f, 0.900587f, 0.903247f, 0.905873f, 0.908465f, 0.911023f, 0.913545f, 0.916034f, 0.918487f,
    0.920906f, 0.923289f, 0.925638f, 0.927951f, 0.930229f, 0.932472f, 0.93468f, 0.936852f, 0.938988f, 0.941089f,
    0.943154f, 0.945184f, 0.947177f, 0.949135f, 0.951057f, 0.952942f, 0.954791f, 0.956604f, 0.958381f, 0.960122f,
    0.961826f, 0.963493f, 0.965124f, 0.966718f, 0.968276f, 0.969797f, 0.971281f, 0.972728f, 0.974139f, 0.975512f,
    0.976848f, 0.978148f, 0.97941f, 0.980635f, 0.981823f, 0.982973f, 0.984086f, 0.985162f, 0.986201f, 0.987202f,
    0.988165f, 0.989092f, 0.98998f, 0.990831f, 0.991645f, 0.99242f, 0.993159f, 0.993859f, 0.994522f, 0.995147f,
    0.995734f, 0.996284f, 0.996795f, 0.997269f, 0.997705f, 0.998103f, 0.998464f, 0.998786f, 0.99907f, 0.999317f,
    0.999526f, 0.999696f, 0.999829f, 0.999924f, 0.999981f, 1.0f
};

/*
================
load_textures

Loads the textures in the NULL-terminated tex_list under id and stores their handles in decals, or NULL on failure. Stops forever if the list has
more than max_decals entries.
================
*/
void load_textures(char **tex_list, void **decals, int max_decals, int id)
{
    int i;
    struct texture_node *pnode;

    for (i = 0; tex_list[i]; i++) {
        if (i >= max_decals) {
            while (1) {
            }
        }
        pnode = create_texture(tex_list[i], id, 0, 0, 1);
        if (pnode) {
            decals[i] = pnode->texture_handle;
        } else {
            decals[i] = NULL;
        }
    }
}

/*
================
load_head_textures

Loads a player's head textures in the NULL-terminated tex_list under id, enabling S clamping on entries index and index2. Stops forever if the list
has more than max_decals entries.
================
*/
void load_head_textures(char **tex_list, void **decals, int max_decals, int id, int index, int index2)
{
    int i;
    int mode;
    struct texture_node *pnode;

    for (i = 0; tex_list[i]; i++) {
        if (i >= max_decals) {
            while (1) {
            }
        }
        mode = 0;
        if (i == index || i == index2) {
            mode = 1;
        }
        pnode = create_texture(tex_list[i], id, 0, mode, 1);
        if (pnode) {
            decals[i] = pnode->texture_handle;
        } else {
            decals[i] = NULL;
        }
    }
}

/*
================
render_node

Computes the transform and joint position for a skeleton node, draws its limb unless flag 2 is set, and recurses on its children. Flag 1 draws the
limb double-sided.
================
*/
void render_node(SNODE *limb, LIMB **model, float *parent_matrix, float *fp, void **decal_array, float *jpos)
{
    float lxform[12];
    float matrix[12];
    float tx;
    float ty;
    float tz;
    jonhey_t jh_obj;

    tx = limb->x;
    ty = limb->y;
    tz = limb->z;
    lxform[3] = tx;
    lxform[7] = ty;
    lxform[11] = tz;
    jpos[0] = parent_matrix[0] * tx + parent_matrix[1] * ty + parent_matrix[2] * tz + parent_matrix[3];
    jpos[1] = parent_matrix[4] * tx + parent_matrix[5] * ty + parent_matrix[6] * tz + parent_matrix[7];
    jpos[2] = parent_matrix[8] * tx + parent_matrix[9] * ty + parent_matrix[10] * tz + parent_matrix[11];

    quat2mat(fp, lxform);
    mxm(parent_matrix, lxform, matrix);
    matrix[3] -= matrix[0] * tx + matrix[1] * ty + matrix[2] * tz;
    matrix[7] -= matrix[4] * tx + matrix[5] * ty + matrix[6] * tz;
    matrix[11] -= matrix[8] * tx + matrix[9] * ty + matrix[10] * tz;

    convert_2_jonhey(&jh_obj, *model, matrix, decal_array);
    if (!(limb->flags & 2)) {
        if (limb->flags & 1) {
            jh_obj.mode |= 2;
        }
        draw_jh_object(&jh_obj);
    }

    if (limb->children[0]) {
        render_node(&limb[limb->children[0]], &model[limb->children[0]], matrix,
                &fp[limb->children[0] * 4], decal_array, &jpos[limb->children[0] * 3]);
        if (limb->children[1]) {
            render_node(&limb[limb->children[1]], &model[limb->children[1]], matrix,
                    &fp[limb->children[1] * 4], decal_array, &jpos[limb->children[1] * 3]);
            if (limb->children[2]) {
                render_node(&limb[limb->children[2]], &model[limb->children[2]], matrix,
                        &fp[limb->children[2] * 4], decal_array, &jpos[limb->children[2] * 3]);
            }
        }
    }
}

/*
================
fgenerate_matrices

Walks a skeleton script to build each limb's world matrix and joint position in ppdata until opcode 0x200. Bit 7 of a command switches the parent
matrix to that joint; head nodes (flag 4) are unscaled by the size of player number fs and scaled by hs.
================
*/
void fgenerate_matrices(short *script, SNODE *toplimb, bbplyr_data *ppdata, float *parent_matrix, float *quats, float hs, float fs)
{
    float *lxform;
    float tx;
    float ty;
    float tz;
    float sx;
    float sy;
    float sz;
    float *matrix;
    float *jpos;
    SNODE *limb;
    short cmd;

    while (*script != 0x200) {
        if (*script & 0x80) {
            cmd = *script & 0x7F;
            parent_matrix = ppdata->matrices[cmd];
            script++;
        } else {
            cmd = *script & 0x3F;
            matrix = ppdata->matrices[cmd];
            lxform = ppdata->matrices_flipped[cmd];
            limb = &toplimb[cmd];
            jpos = ppdata->jpos[cmd];

            tx = limb->x;
            ty = limb->y;
            tz = limb->z;
            lxform[3] = tx;
            lxform[7] = ty;
            lxform[11] = tz;
            jpos[0] = parent_matrix[0] * tx + parent_matrix[1] * ty + parent_matrix[2] * tz + parent_matrix[3];
            jpos[1] = parent_matrix[4] * tx + parent_matrix[5] * ty + parent_matrix[6] * tz + parent_matrix[7];
            jpos[2] = parent_matrix[8] * tx + parent_matrix[9] * ty + parent_matrix[10] * tz + parent_matrix[11];

            quat2mat(&quats[cmd * 4], lxform);
            mxm(parent_matrix, lxform, matrix);
            if (limb->flags & 4) {
                sx = 1.0f / player_blocks[(int) fs].odata.xscale;
                sy = 1.0f / player_blocks[(int) fs].odata.yscale;
                sz = 1.0f / player_blocks[(int) fs].odata.zscale;
                if (pup_no_tinyhead) {
                    sx *= 0.5f;
                    sy *= 0.5f;
                    sz *= 0.5f;
                }
                matrix[0] *= sx;
                matrix[1] *= sy;
                matrix[2] *= sz;
                matrix[4] *= sx;
                matrix[5] *= sy;
                matrix[6] *= sz;
                matrix[8] *= sx;
                matrix[9] *= sy;
                matrix[10] *= sz;

                sx = hs;
                matrix[0] *= sx;
                matrix[1] *= sx;
                matrix[2] *= sx;
                matrix[4] *= sx;
                matrix[5] *= sx;
                matrix[6] *= sx;
                matrix[8] *= sx;
                matrix[9] *= sx;
                matrix[10] *= sx;
            }

            matrix[3] -= matrix[0] * tx + matrix[1] * ty + matrix[2] * tz;
            matrix[7] -= matrix[4] * tx + matrix[5] * ty + matrix[6] * tz;
            matrix[11] -= matrix[8] * tx + matrix[9] * ty + matrix[10] * tz;
            parent_matrix = matrix;
            script++;
        }
    }
}

/*
================
generate_matrices

Recursively computes the world transform matrix and joint position for each limb in a skeleton tree. Head nodes (flag 4) are unscaled by the
player's body scale and scaled by hs.
================
*/
void generate_matrices(SNODE *limb, float *parent_matrix, float *fp, float *matrix, float *jpos, float hs, float fs)
{
    float lxform[12];
    float tx;
    float ty;
    float tz;
    float sx;
    float sy;
    float sz;

    tx = limb->x;
    ty = limb->y;
    tz = limb->z;
    lxform[3] = tx;
    lxform[7] = ty;
    lxform[11] = tz;
    jpos[0] = parent_matrix[0] * tx + parent_matrix[1] * ty + parent_matrix[2] * tz + parent_matrix[3];
    jpos[1] = parent_matrix[4] * tx + parent_matrix[5] * ty + parent_matrix[6] * tz + parent_matrix[7];
    jpos[2] = parent_matrix[8] * tx + parent_matrix[9] * ty + parent_matrix[10] * tz + parent_matrix[11];

    quat2mat(fp, lxform);
    mxm(parent_matrix, lxform, matrix);
    if (limb->flags & 4) {
        sx = 1.0f / player_blocks[(int) fs].odata.xscale;
        sy = 1.0f / player_blocks[(int) fs].odata.yscale;
        sz = 1.0f / player_blocks[(int) fs].odata.zscale;
        if (pup_no_tinyhead) {
            sx *= 0.5f;
            sy *= 0.5f;
            sz *= 0.5f;
        }
        matrix[0] *= sx;
        matrix[1] *= sy;
        matrix[2] *= sz;
        matrix[4] *= sx;
        matrix[5] *= sy;
        matrix[6] *= sz;
        matrix[8] *= sx;
        matrix[9] *= sy;
        matrix[10] *= sz;

        matrix[0] *= hs;
        matrix[1] *= hs;
        matrix[2] *= hs;
        matrix[4] *= hs;
        matrix[5] *= hs;
        matrix[6] *= hs;
        matrix[8] *= hs;
        matrix[9] *= hs;
        matrix[10] *= hs;
    }

    matrix[3] -= matrix[0] * tx + matrix[1] * ty + matrix[2] * tz;
    matrix[7] -= matrix[4] * tx + matrix[5] * ty + matrix[6] * tz;
    matrix[11] -= matrix[8] * tx + matrix[9] * ty + matrix[10] * tz;

    if (limb->children[0]) {
        generate_matrices(&limb[limb->children[0]], matrix, &fp[limb->children[0] * 4],
                &matrix[limb->children[0] * 12], &jpos[limb->children[0] * 3], hs, fs);
        if (limb->children[1]) {
            generate_matrices(&limb[limb->children[1]], matrix, &fp[limb->children[1] * 4],
                    &matrix[limb->children[1] * 12], &jpos[limb->children[1] * 3], hs, fs);
            if (limb->children[2]) {
                generate_matrices(&limb[limb->children[2]], matrix, &fp[limb->children[2] * 4],
                        &matrix[limb->children[2] * 12], &jpos[limb->children[2] * 3], hs, fs);
            }
        }
    }
}

/*
================
generate_matrices_flipy

Recursively computes the flipped reflection matrices for a skeleton tree and copies inv_m into each limb's slot in inv_camera. jpos is only
handed on to the children. Head nodes (flag 4) are unscaled by the player's body scale and scaled by hs.
================
*/
void generate_matrices_flipy(SNODE *limb, float *parent_matrix, float *fp, float *matrix, float *jpos, float hs, float fs, float *inv_m,
        float *inv_camera)
{
    float lxform[12];
    float tx;
    float ty;
    float tz;
    float sx;
    float sy;
    float sz;

    tx = limb->x;
    ty = limb->y;
    tz = limb->z;
    quat2mat(fp, lxform);
    lxform[3] = tx;
    lxform[7] = ty;
    lxform[11] = tz;
    mxm(parent_matrix, lxform, matrix);
    if (limb->flags & 4) {
        sx = 1.0f / player_blocks[(int) fs].odata.xscale;
        sy = 1.0f / player_blocks[(int) fs].odata.yscale;
        sz = 1.0f / player_blocks[(int) fs].odata.zscale;
        if (pup_no_tinyhead) {
            sx *= 0.5f;
            sy *= 0.5f;
            sz *= 0.5f;
        }
        matrix[0] *= sx;
        matrix[1] *= sy;
        matrix[2] *= sz;
        matrix[4] *= sx;
        matrix[5] *= sy;
        matrix[6] *= sz;
        matrix[8] *= sx;
        matrix[9] *= sy;
        matrix[10] *= sz;

        matrix[0] *= hs;
        matrix[1] *= hs;
        matrix[2] *= hs;
        matrix[4] *= hs;
        matrix[5] *= hs;
        matrix[6] *= hs;
        matrix[8] *= hs;
        matrix[9] *= hs;
        matrix[10] *= hs;
    }

    matrix[3] -= matrix[0] * tx + matrix[1] * ty + matrix[2] * tz;
    matrix[7] -= matrix[4] * tx + matrix[5] * ty + matrix[6] * tz;
    matrix[11] -= matrix[8] * tx + matrix[9] * ty + matrix[10] * tz;

    inv_camera[0] = inv_m[0];
    inv_camera[1] = inv_m[1];
    inv_camera[2] = inv_m[2];
    inv_camera[3] = inv_m[3];
    inv_camera[4] = inv_m[4];
    inv_camera[5] = inv_m[5];
    inv_camera[6] = inv_m[6];
    inv_camera[7] = inv_m[7];
    inv_camera[8] = inv_m[8];
    inv_camera[9] = inv_m[9];
    inv_camera[10] = inv_m[10];
    inv_camera[11] = inv_m[11];
    inv_camera[12] = inv_m[12];
    inv_camera[13] = inv_m[13];
    inv_camera[14] = inv_m[14];
    inv_camera[15] = inv_m[15];

    if (limb->children[0]) {
        generate_matrices_flipy(&limb[limb->children[0]], matrix, &fp[limb->children[0] * 4],
                &matrix[limb->children[0] * 12], &jpos[limb->children[0] * 3], hs, fs, inv_m,
                &inv_camera[limb->children[0] * 16]);
        if (limb->children[1]) {
            generate_matrices_flipy(&limb[limb->children[1]], matrix, &fp[limb->children[1] * 4],
                    &matrix[limb->children[1] * 12], &jpos[limb->children[1] * 3], hs, fs, inv_m,
                    &inv_camera[limb->children[1] * 16]);
            if (limb->children[2]) {
                generate_matrices_flipy(&limb[limb->children[2]], matrix, &fp[limb->children[2] * 4],
                        &matrix[limb->children[2] * 12], &jpos[limb->children[2] * 3], hs, fs, inv_m,
                        &inv_camera[limb->children[2] * 16]);
            }
        }
    }
}

/*
================
render_node_mpc

Draws a skeleton tree using precomputed matrices, applying optional constant-color tint flags (bits 4 to 10) and setting GS_HeadFlag for head nodes
unless HeadOverride is set
================
*/
void render_node_mpc(SNODE *limb, LIMB **model, float *matrix, void **decal_array, float *jpos)
{
    jonhey_t jh_obj;

    if (!(limb->flags & 2)) {
        convert_2_jonhey(&jh_obj, *model, matrix, decal_array);
        GS_HeadFlag = 0;
        if ((limb->flags & 4) && !HeadOverride) {
            GS_HeadFlag = 1;
        }
        HeadOverride = 0;

        if (limb->flags & 1) {
            if (limb->flags & 0x10) {
                if (limb->flags & 0x7E0) {
                    if (limb->flags & 0x20) {
                        GLIDE_grConstantColorValue(0xD02020);
                    }
                    if (limb->flags & 0x40) {
                        GLIDE_grConstantColorValue(0xFFFF00);
                    }
                    if (limb->flags & 0x80) {
                        GLIDE_grConstantColorValue(0x4040FF);
                    }
                    if (limb->flags & 0x100) {
                        GLIDE_grConstantColorValue(0xFF00);
                    }
                    if (limb->flags & 0x200) {
                        GLIDE_grConstantColorValue(0xFF20FF);
                    }
                    if (limb->flags & 0x400) {
                        GLIDE_grConstantColorValue(0xFFFF);
                    }
                    GLIDE_guColorCombineFunction(5);
                }
            }
            jh_obj.mode = 2;
            draw_jh_object(&jh_obj);
            if (limb->flags & 0x10) {
                GLIDE_grConstantColorValue(0xFF << 24);
                GLIDE_guColorCombineFunction(9);
            }
        } else {
            if (limb->flags & 0x10) {
                if (limb->flags & 0x7E0) {
                    if (limb->flags & 0x20) {
                        GLIDE_grConstantColorValue(0xD02020);
                    }
                    if (limb->flags & 0x40) {
                        GLIDE_grConstantColorValue(0xFFFF00);
                    }
                    if (limb->flags & 0x80) {
                        GLIDE_grConstantColorValue(0x4040FF);
                    }
                    if (limb->flags & 0x100) {
                        GLIDE_grConstantColorValue(0xFF00);
                    }
                    if (limb->flags & 0x200) {
                        GLIDE_grConstantColorValue(0xFF20FF);
                    }
                    if (limb->flags & 0x400) {
                        GLIDE_grConstantColorValue(0xFFFF);
                    }
                    GLIDE_guColorCombineFunction(5);
                }
            }
            draw_jh_object(&jh_obj);
            if (limb->flags & 0x10) {
                GLIDE_grConstantColorValue(0xFF << 24);
                GLIDE_guColorCombineFunction(9);
            }
        }
    }

    if (limb->children[0]) {
        render_node_mpc(&limb[limb->children[0]], &model[limb->children[0]],
                &matrix[limb->children[0] * 12], decal_array, &jpos[limb->children[0] * 3]);
        if (limb->children[1]) {
            render_node_mpc(&limb[limb->children[1]], &model[limb->children[1]],
                    &matrix[limb->children[1] * 12], decal_array, &jpos[limb->children[1] * 3]);
            if (limb->children[2]) {
                render_node_mpc(&limb[limb->children[2]], &model[limb->children[2]],
                        &matrix[limb->children[2] * 12], decal_array, &jpos[limb->children[2] * 3]);
            }
        }
    }
}

/*
================
render_node_mpc_reflect

Draws a skeleton tree's court reflection using precomputed matrices, skipping limbs whose matrix[2] exceeds 100 in magnitude. Fades each
single-sided limb's alpha inversely with the square of its highest bounding-box height.
================
*/
void render_node_mpc_reflect(SNODE *limb, LIMB **model, float *matrix, void **decal_array, float *jpos, float *inv_camera)
{
    jonhey_t jh_obj;
    int i;
    float y;
    float y_seed;
    float alpha;
    int alpha_int;
    float result[16];

    if (!(limb->flags & 2)) {
        if (fabsf(matrix[2]) > 100.0f) {
            goto render_children;
        }
        convert_2_jonhey(&jh_obj, *model, matrix, decal_array);
        if (limb->flags & 1) {
            if (limb->flags & 0x10) {
                if (limb->flags & 0x7E0) {
                    if (limb->flags & 0x20) {
                        GLIDE_grConstantColorValue(0xD02020);
                    }
                    if (limb->flags & 0x40) {
                        GLIDE_grConstantColorValue(0xFFFF00);
                    }
                    if (limb->flags & 0x80) {
                        GLIDE_grConstantColorValue(0x4040FF);
                    }
                    if (limb->flags & 0x100) {
                        GLIDE_grConstantColorValue(0xFF00);
                    }
                    if (limb->flags & 0x200) {
                        GLIDE_grConstantColorValue(0xFF20FF);
                    }
                    if (limb->flags & 0x400) {
                        GLIDE_grConstantColorValue(0xFFFF);
                    }
                    GLIDE_guColorCombineFunction(5);
                }
            }
            jh_obj.mode = 2;
            draw_jh_object(&jh_obj);
            if (limb->flags & 0x10) {
                GLIDE_grConstantColorValue(0xFF << 24);
                GLIDE_guColorCombineFunction(9);
            }
        } else {
            if (limb->flags & 0x10) {
                if (limb->flags & 0x7E0) {
                    if (limb->flags & 0x20) {
                        GLIDE_grConstantColorValue(0xD02020);
                    }
                    if (limb->flags & 0x40) {
                        GLIDE_grConstantColorValue(0xFFFF00);
                    }
                    if (limb->flags & 0x80) {
                        GLIDE_grConstantColorValue(0x4040FF);
                    }
                    if (limb->flags & 0x100) {
                        GLIDE_grConstantColorValue(0xFF00);
                    }
                    if (limb->flags & 0x200) {
                        GLIDE_grConstantColorValue(0xFF20FF);
                    }
                    if (limb->flags & 0x400) {
                        GLIDE_grConstantColorValue(0xFFFF);
                    }
                    GLIDE_guColorCombineFunction(5);
                }
            }

            result[4] = inv_camera[4] * matrix[0] + inv_camera[5] * matrix[4] + inv_camera[6] * matrix[8];
            result[5] = inv_camera[4] * matrix[1] + inv_camera[5] * matrix[5] + inv_camera[6] * matrix[9];
            result[6] = inv_camera[4] * matrix[2] + inv_camera[5] * matrix[6] + inv_camera[6] * matrix[10];
            result[7] = inv_camera[4] * matrix[3] + inv_camera[5] * matrix[7] + inv_camera[6] * matrix[11] + inv_camera[7];

            y_seed = -100.0f;
            for (i = 0; i < 8; i++) {
                y = result[4] * jh_obj.limb->bbox[i].x + result[5] * jh_obj.limb->bbox[i].y
                        + result[6] * jh_obj.limb->bbox[i].z + result[7];
                if (y > y_seed) {
                    y_seed = y;
                }
            }

            if (y_seed < 1.0f) {
                y_seed = 1.0f;
            }
            y_seed *= y_seed;
            y_seed *= 0.04f;
            alpha = 255.0f / y_seed;
            if (alpha > 255.0f) {
                alpha = 255.0f;
            }
            alpha_int = alpha;

            GLIDE_grConstantColorValue((alpha_int << 24) | 0xFFFFFF);
            if (game_mode == GAMEMODE_PRACTICE) {
                Practice_SetConstantColor(alpha_int);
            }

            GS_SetForceToTrans(1);
            draw_jh_object(&jh_obj);
            GS_SetForceToTrans(0);
            if (limb->flags & 0x10) {
                GLIDE_grConstantColorValue(0xFF << 24);
                GLIDE_guColorCombineFunction(9);
            }
        }
    }

render_children:
    if (limb->children[0]) {
        render_node_mpc_reflect(&limb[limb->children[0]], &model[limb->children[0]],
                &matrix[limb->children[0] * 12], decal_array, &jpos[limb->children[0] * 3],
                &inv_camera[limb->children[0] * 16]);
        if (limb->children[1]) {
            render_node_mpc_reflect(&limb[limb->children[1]], &model[limb->children[1]],
                    &matrix[limb->children[1] * 12], decal_array, &jpos[limb->children[1] * 3],
                    &inv_camera[limb->children[1] * 16]);
            if (limb->children[2]) {
                render_node_mpc_reflect(&limb[limb->children[2]], &model[limb->children[2]],
                        &matrix[limb->children[2] * 12], decal_array, &jpos[limb->children[2] * 3],
                        &inv_camera[limb->children[2] * 16]);
            }
        }
    }
}

/*
================
render_limb

Draws a single limb with the given transform matrix and texture decal table
================
*/
void render_limb(LIMB *limb, float *xform, void **decals)
{
    jonhey_t jh_obj;

    convert_2_jonhey(&jh_obj, limb, xform, decals);
    draw_jh_object(&jh_obj);
}

/*
================
mxm

Multiplies two 3x4 transform matrices, storing m1 * m2 in m3
================
*/
void mxm(float *m1, float *m2, float *m3)
{
    m3[0] = m1[0] * m2[0] + m1[1] * m2[4] + m1[2] * m2[8];
    m3[1] = m1[0] * m2[1] + m1[1] * m2[5] + m1[2] * m2[9];
    m3[2] = m1[0] * m2[2] + m1[1] * m2[6] + m1[2] * m2[10];
    m3[3] = m1[0] * m2[3] + m1[1] * m2[7] + m1[2] * m2[11] + m1[3];
    m3[4] = m1[4] * m2[0] + m1[5] * m2[4] + m1[6] * m2[8];
    m3[5] = m1[4] * m2[1] + m1[5] * m2[5] + m1[6] * m2[9];
    m3[6] = m1[4] * m2[2] + m1[5] * m2[6] + m1[6] * m2[10];
    m3[7] = m1[4] * m2[3] + m1[5] * m2[7] + m1[6] * m2[11] + m1[7];
    m3[8] = m1[8] * m2[0] + m1[9] * m2[4] + m1[10] * m2[8];
    m3[9] = m1[8] * m2[1] + m1[9] * m2[5] + m1[10] * m2[9];
    m3[10] = m1[8] * m2[2] + m1[9] * m2[6] + m1[10] * m2[10];
    m3[11] = m1[8] * m2[3] + m1[9] * m2[7] + m1[10] * m2[11] + m1[11];
}

/*
================
quat2mat

Converts a unit quaternion (x, y, z, w) into the upper 3x3 rotation of a 3x4 matrix
================
*/
void quat2mat(float *q, float *mat)
{
    float xs;
    float ys;
    float zs;
    float wx;
    float wy;
    float wz;
    float xx;
    float xy;
    float xz;
    float yy;
    float yz;
    float zz;

    xs = q[0] + q[0];
    ys = q[1] + q[1];
    zs = q[2] + q[2];

    wx = q[3] * xs;
    wy = q[3] * ys;
    wz = q[3] * zs;

    xx = q[0] * xs;
    xy = q[0] * ys;
    xz = q[0] * zs;

    yy = q[1] * ys;
    yz = q[1] * zs;
    zz = q[2] * zs;

    mat[0] = 1.0f - (yy + zz);
    mat[1] = xy - wz;
    mat[2] = xz + wy;

    mat[4] = xy + wz;
    mat[5] = 1.0f - (xx + zz);
    mat[6] = yz - wx;

    mat[8] = xz - wy;
    mat[9] = yz + wx;
    mat[10] = 1.0f - (xx + yy);
}

/*
================
qxq

Multiplies two quaternions q1 and q2, storing the product in q
================
*/
void qxq(float *q1, float *q2, float *q)
{
    q[3] = q1[3] * q2[3] - q1[0] * q2[0] - q1[1] * q2[1] - q1[2] * q2[2];
    q[0] = q1[1] * q2[2] - q1[2] * q2[1] + q1[3] * q2[0] + q2[3] * q1[0];
    q[1] = q1[2] * q2[0] - q1[0] * q2[2] + q1[3] * q2[1] + q2[3] * q1[1];
    q[2] = q1[0] * q2[1] - q1[1] * q2[0] + q1[3] * q2[2] + q2[3] * q1[2];
}

/*
================
slerp

Spherically interpolates between unit quaternions p and q by t (0 to 1), storing the result in qt. Snaps t within 0.01 of either end and falls back
to linear interpolation or a perpendicular axis when p and q are nearly identical or opposite.
================
*/
void slerp(float *p, float *q, float t, float *qt)
{
    int i;
    float omega;
    float sinom;
    float cosom;
    float sclp;
    float sclq;

    if (t < 0.01f) {
        t = 0.0f;
    }
    if (t > 0.99f) {
        t = 1.0f;
    }

    if (t == 0.0f) {
        qt[0] = p[0];
        qt[1] = p[1];
        qt[2] = p[2];
        qt[3] = p[3];
        return;
    }
    if (t == 1.0f) {
        qt[0] = q[0];
        qt[1] = q[1];
        qt[2] = q[2];
        qt[3] = q[3];
        return;
    }

    cosom = p[0] * q[0] + p[1] * q[1] + p[2] * q[2] + p[3] * q[3];
    if (1.0f + cosom > 0.00001f) {
        if (1.0f - cosom > 0.00001f) {
            omega = acos_rad(cosom);
            sinom = 1.0f / sin_rad(omega);
            sclp = sin_rad((1.0f - t) * omega) * sinom;
            sclq = sin_rad(t * omega) * sinom;
        } else {
            sclp = 1.0f - t;
            sclq = t;
        }
        for (i = 0; i < 4; i++) {
            qt[i] = sclp * p[i] + sclq * q[i];
        }
    } else {
        qt[0] = -p[1];
        qt[1] = p[0];
        qt[2] = -p[3];
        qt[3] = p[2];
        sclp = sin_rad((1.0f - t) * 1.5707963f);
        sclq = sin_rad(t * 1.5707963f);
        for (i = 0; i < 4; i++) {
            qt[i] = sclp * p[i] + sclq * qt[i];
        }
    }
}

/*
================
adjust_quat

Negates quaternion p in place if -p is closer to q than p so later interpolation takes the shorter arc
================
*/
void adjust_quat(float *p, float *q)
{
    float pdq;
    float npdq;

    pdq = (p[0] - q[0]) * (p[0] - q[0]) + (p[1] - q[1]) * (p[1] - q[1])
            + (p[2] - q[2]) * (p[2] - q[2]) + (p[3] - q[3]) * (p[3] - q[3]);
    npdq = (p[0] + q[0]) * (p[0] + q[0]) + (p[1] + q[1]) * (p[1] + q[1])
            + (p[2] + q[2]) * (p[2] + q[2]) + (p[3] + q[3]) * (p[3] + q[3]);

    if (npdq < pdq) {
        p[0] = -p[0];
        p[1] = -p[1];
        p[2] = -p[2];
        p[3] = -p[3];
    }
}

/*
================
isin

Returns the sine of angle t, where 1024 is a full turn
================
*/
float isin(int t)
{
    t &= 0x3FF;

    if (t < 256) {
        return trigs[t];
    }
    if (t < 512) {
        return trigs[511 - t];
    }
    if (t < 768) {
        return -trigs[t - 512];
    }
    return -trigs[1023 - t];
}

/*
================
icos

Returns the cosine of angle t, where 1024 is a full turn
================
*/
float icos(int t)
{
    t = (t + 256) & 0x3FF;

    if (t < 256) {
        return trigs[t];
    }
    if (t < 512) {
        return trigs[511 - t];
    }
    if (t < 768) {
        return -trigs[t - 512];
    }
    return -trigs[1023 - t];
}

/*
================
iasin

Returns the arcsine of x as a 1024-step angle by binary search in the trigs table
================
*/
int iasin(float x)
{
    int low;
    int high;
    int mid;
    int nflag;
    float ld;
    float hd;

    nflag = 0;
    if (x < 0.0f) {
        x = -x;
        nflag = 1;
    }

    low = 0;
    high = 255;
    while (low < high) {
        mid = (low + high) / 2;
        if (trigs[mid] <= x) {
            if (x < trigs[mid + 1]) {
                break;
            } else {
                low = mid + 1;
            }
        } else if (trigs[mid - 1] <= x) {
            mid--;
            break;
        } else {
            high = mid + 1;
        }
    }

    ld = trigs[mid] - x;
    hd = trigs[mid + 1] - x;
    ld *= ld;
    hd *= hd;

    if (ld < hd) {
        return nflag ? -mid : mid;
    } else {
        return nflag ? -(mid + 1) : mid + 1;
    }
}

/*
================
asin_rad

Returns the arcsine of x in radians by interpolating between entries in the trigs table
================
*/
float asin_rad(float x)
{
    int low;
    int high;
    int mid;
    int nflag;
    float d;

    nflag = 0;
    if (x < 0.0f) {
        x = -x;
        nflag = 1;
    }

    low = 0;
    high = 255;
    while (low < high) {
        mid = (low + high) / 2;
        if (trigs[mid] < x) {
            if (x < trigs[mid + 1]) {
                break;
            } else {
                low = mid + 1;
            }
        } else if (trigs[mid - 1] <= x) {
            mid--;
            break;
        } else {
            high = mid + 1;
        }
    }

    d = (x - trigs[mid]) / (trigs[mid + 1] - trigs[mid]);
    d = ((float) mid + d) * 0.006135923f;

    return nflag ? -d : d;
}

/*
================
iacos

Returns the arccosine of x as a 1024-step angle
================
*/
int iacos(float x)
{
    return 256 - iasin(x);
}

/*
================
norm

Normalizes the 3D vector v in place using its homogeneous divisor w
================
*/
void norm(vec3d *v)
{
    float m;

    m = 1.0f / sqrtf((v->x * v->x + v->y * v->y + v->z * v->z) / v->w);
    v->x *= m;
    v->y *= m;
    v->z *= m;
}

/*
================
vxv

Computes the cross product of v1 and v2 into v3, multiplying their w components
================
*/
void vxv(vec3d *v1, vec3d *v2, vec3d *v3)
{
    v3->x = v1->y * v2->z - v1->z * v2->y;
    v3->y = v1->z * v2->x - v1->x * v2->z;
    v3->z = v1->x * v2->y - v1->y * v2->x;
    v3->w = v1->w * v2->w;
}

/*
================
magv

Returns the length of vector v, dividing the squared components by v->w before taking the square root
================
*/
float magv(vec3d *v)
{
    float f;

    f = v->x * v->x;
    f += v->y * v->y;
    f += v->z * v->z;
    f /= v->w;

    return sqrtf(f);
}

/*
================
det

Returns the determinant of the upper 3x3 submatrix of the 3x4 matrix m
================
*/
float det(float *m)
{
    float d;                                               // our name

    d = m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8])
            + m[2] * (m[4] * m[9] - m[5] * m[8]);

    return d;
}

/*
================
cos_rad

Returns an approximation of the cosine of x in radians (for x in [-pi, pi]) using a sixth-order polynomial
================
*/
float cos_rad(float x)
{
    static float result;
    static float x_2;
    static float x_4;
    static float x_6;

    if (x < 0.0001 && x >= 0.0f) {
        x = 0.0001f;
    }
    if (x > -0.0001f && x < 0.0f) {
        x = 0.0001f;
    }

    if (x >= 0.0f && x < 1.5707963f) {
        x_2 = x * x;
        x_4 = x_2 * x_2;
        x_6 = x_4 * x_2;
        result = 1.0f - x_2 * 0.5f + x_4 * 0.04167f - x_6 * 0.00139f;
        return result;
    }
    if (x >= 1.5707963f && x <= 3.1415925f) {
        x = 3.1415925f - x;
        x_2 = x * x;
        x_4 = x_2 * x_2;
        x_6 = x_4 * x_2;
        result = 1.0f - x_2 * 0.5f + x_4 * 0.04167f - x_6 * 0.00139f;
        return -result;
    }
    if (x < 0.0f && x >= -1.5707963f) {
        x = -x;
        x_2 = x * x;
        x_4 = x_2 * x_2;
        x_6 = x_4 * x_2;
        result = 1.0f - x_2 * 0.5f + x_4 * 0.04167f - x_6 * 0.00139f;
        return result;
    }

    x = -x;
    x = 3.1415925f - x;
    x_2 = x * x;
    x_4 = x_2 * x_2;
    x_6 = x_4 * x_2;
    result = 1.0f - x_2 * 0.5f + x_4 * 0.04167f - x_6 * 0.00139f;
    return -result;
}

/*
================
sin_rad

Returns an approximation of the sine of x in radians (for x in [-pi, pi]) using a seventh-order polynomial
================
*/
float sin_rad(float x)
{
    static float result;
    static float x_2;
    static float x_3;
    static float x_5;
    static float x_7;

    if (x < 0.0001f && x >= 0.0f) {
        x = 0.0001f;
    }
    if (x > -0.0001f && x < 0.0f) {
        x = -0.0001f;
    }

    if (x >= 0.0f && x < 1.5707963f) {
        x_2 = x * x;
        x_3 = x * x_2;
        x_5 = x_3 * x_2;
        x_7 = x_5 * x_2;
        result = x - x_3 * 0.166666f + x_5 * 0.0083333f - x_7 * 0.0002f;
        return result;
    }
    if (x >= 1.5707963f && x <= 3.1415925f) {
        x = 3.1415925f - x;
        x_2 = x * x;
        x_3 = x * x_2;
        x_5 = x_3 * x_2;
        x_7 = x_5 * x_2;
        result = x - x_3 * 0.166666f + x_5 * 0.0083333f - x_7 * 0.0002f;
        return result;
    }
    if (x < 0.0f && x >= -1.5707963f) {
        x = -x;
        x_2 = x * x;
        x_3 = x * x_2;
        x_5 = x_3 * x_2;
        x_7 = x_5 * x_2;
        result = x - x_3 * 0.166666f + x_5 * 0.0083333f - x_7 * 0.0002f;
        return -result;
    }

    x = -x;
    x = 3.1415925f - x;
    x_2 = x * x;
    x_3 = x * x_2;
    x_5 = x_3 * x_2;
    x_7 = x_5 * x_2;
    result = x - x_3 * 0.166666f + x_5 * 0.0083333f - x_7 * 0.0002f;
    return -result;
}

/*
================
acos_rad

Returns the arccosine of x in radians via asin_rad, valid for non-negative x
================
*/
float acos_rad(float x)
{
    return asin_rad(sqrtf(1.0f - x * x));
}

/*
================
rotx

Fills the upper 3x3 submatrix of the 3x4 matrix m with a rotation of angle t (1024 steps per full turn) around the X axis
================
*/
void rotx(int t, float *m)
{
    float ic;
    float is;

    ic = icos(t);
    is = isin(t);

    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;

    m[4] = 0.0f;
    m[5] = ic;
    m[6] = -is;

    m[8] = 0.0f;
    m[9] = is;
    m[10] = ic;
}

/*
================
roty

Fills the upper 3x3 submatrix of the 3x4 matrix m with a rotation of angle t (1024 steps per full turn) around the Y axis
================
*/
void roty(int t, float *m)
{
    float ic;
    float is;

    ic = icos(t);
    is = isin(t);

    m[0] = ic;
    m[1] = 0.0f;
    m[2] = is;

    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;

    m[8] = -is;
    m[9] = 0.0f;
    m[10] = ic;
}

/*
================
rotz

Fills the upper 3x3 submatrix of the 3x4 matrix m with a rotation of angle t (1024 steps per full turn) around the Z axis
================
*/
void rotz(int t, float *m)
{
    float ic;
    float is;

    ic = icos(t);
    is = isin(t);

    m[0] = ic;
    m[1] = -is;
    m[2] = 0.0f;

    m[4] = is;
    m[5] = ic;
    m[6] = 0.0f;

    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
}

/*
================
rotxyz

Builds a combined Z * Y * X rotation 3x4 matrix in m from the 1024-step angles x, y and z, with zero translation
================
*/
void rotxyz(int x, int y, int z, float *m)
{
    float xm[12];
    float ym[12];
    float zm[12];
    float cm[12];

    xm[3] = 0.0f;
    xm[7] = 0.0f;
    xm[11] = 0.0f;
    ym[3] = 0.0f;
    ym[7] = 0.0f;
    ym[11] = 0.0f;
    zm[3] = 0.0f;
    zm[7] = 0.0f;
    zm[11] = 0.0f;

    rotx(x, xm);
    roty(y, ym);
    rotz(z, zm);

    mxm(zm, ym, cm);
    mxm(cm, xm, m);
}
