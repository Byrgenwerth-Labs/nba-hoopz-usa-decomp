// ptl_draw (nba/particle.c, 2412 bytes): 12 of 603 instructions differ
/*
OPEN: one decision of the compiler: in the original the address of drwtmp_grvx[1] stands in a variable of the compiler's own that found no register, so it is loaded twice again for `mv_p =
&drwtmp_grvx[1]` and for v3_p and v4_p; here it is still in mv_p and used from there. Two values exchange their registers because of that. Tried: mv_p, v2_p, v3_p and v4_p from the table or
from each other, in four orders, or from a pointer that is set once at the top; the corners written through drwtmp_grvx[1] to [4], through m_p, v2_p or v_p; casts.
Vertex base survives instead of being reloaded. Array addition ties, pointer walking gives 146.
*/
/*
================
ptl_draw

Moves all particles one step on, sorts them by their distance, and draws them, the farthest first. Each is a picture that always faces the camera.
The bits of flgs: 1 light that is added to what is behind it, 2 one colour instead of those of the picture, 4 only one half of the picture, 8 not drawn when its middle lies outside of the screen,
0x10 made while a replay is shown.
================
*/
void ptl_draw(void)
{
    PTL *pt_p;
    PTLSRT *psrt_p, *psrt2_p, *psrtend_p;
    VERTEX vt;
    float *m_p;
    ReducedVertex *mv_p;
    float oow;
    int clmode, blenda;
    texture_node_t *txn_p;
    PTLIMG *img_p;
    image_info_t *imgi_p;
    ST *st_p;
    ReducedVertex *v2_p, *v3_p, *v4_p;
    void *v_p;
    int n, i, i2, i3, i4;
    float f, f2;
    float fx, fy, fz;
    float fx0, fy0, fx1, fy1, fx2, fy2;
    float fw, fh;

    pt_p = ptllst_p;
    if (!pt_p) {
        return;
    }

    GLIDE_grColorCombine(1, 1, 1);
    clmode = 0;
    GLIDE_grChromakeyMode(0);
    GLIDE_guAlphaSource(4);
    GLIDE_grAlphaBlendFunction(1, 5, 4, 0);
    blenda = 0;
    GLIDE_grAlphaTestFunction(6);
    GLIDE_grAlphaTestReferenceValue(16);
    GLIDE_grTexCombineFunction(1);
    GLIDE_grTexClampMode(1);
    GLIDE_grDepthBufferMode(2);
    GLIDE_grDepthBufferFunction(3);
    GLIDE_grDepthMask(1);
    GLIDE_grCullMode(0);

    ptlst_t[0].s = 0.0f;
    ptlst_t[0].t = 0.0f;
    ptlst_t[2].s = 1.0f;
    ptlst_t[2].t = 1.0f;

    psrt_p = ptlsrt_t;
    while (pt_p) {
        if ((!playback && !(pt_p->flgs & 0x10)) || (playback && (pt_p->flgs & 0x10))) {
            pt_p->fuel--;
        }
        if (pt_p->fuel < 0 || (!playback && (pt_p->flgs & 0x10))) {
            v_p = pt_p->nxt_p;
            ptl_free(pt_p);
            pt_p = v_p;
            continue;
        }

        if ((playback != 0) != (pt_p->flgs & 0x10)) {      // BUG: 1 is compared with 0x10, so no particle is ever seen in a replay
            goto next;
        }

        fx = pt_p->x;
        fy = pt_p->y;
        fz = pt_p->z;

        f = pt_p->drag;
        pt_p->vx *= f;
        pt_p->vy = pt_p->vy * f + pt_p->ay;
        pt_p->vz *= f;
        pt_p->x = fx + pt_p->vx;
        pt_p->y = fy + pt_p->vy;
        pt_p->z = fz + pt_p->vz;
        if (pt_p->y < 0.0f) {                          // it jumps up again from the floor
            pt_p->y = 0.0f;
            pt_p->vy *= -0.8f;
        }

        f = pt_p->rad + pt_p->radv;
        if (f < 0.01f) {
            f = 0.01f;
        }
        pt_p->rad = f;
        f = pt_p->alpha + pt_p->alphav;
        if (f < 1.0f) {
            f = 1.0f;
        }
        pt_p->alpha = f;
        if (pt_p->func_p) {
            pt_p->func_p(pt_p);
        }

        m_p = cambot.xform;
        vt.x = fx - cambot.x;
        vt.y = fy - cambot.y;
        vt.z = fz - cambot.z;
        fx = vt.x * m_p[0] + vt.y * m_p[1] + vt.z * m_p[2];
        fy = vt.x * m_p[4] + vt.y * m_p[5] + vt.z * m_p[6];
        fz = vt.x * m_p[8] + vt.y * m_p[9] + vt.z * m_p[10];
        fz -= pt_p->rad * 0.5f;
        if (fz < 1.0f) {
            goto next;
        }
        oow = 1.0f / fz;
        f2 = oow * fovval;
        fx = -fx * f2;
        fy = fy * f2;
        if (pt_p->flgs & 8) {
            if (fx < -258.0f || fx > 258.0f || fy < -194.0f || fy > 194.0f) {
                goto next;
            }
        }
        pt_p->tx = fx + 256.0f;
        pt_p->ty = fy + 192.0f;
        psrt_p->pt_p = pt_p;
        psrt_p->z = fz;
        psrt_p++;
next:
        pt_p = pt_p->nxt_p;
    }

    psrt_p->pt_p = NULL;
    psrtend_p = psrt_p;
    n = psrtend_p - ptlsrt_t;
    if (n > 1) {
        i2 = n >> 5;
        if (i2 < 1) {
            i2 = 1;
        }
        i4 = 0;
        do {
            i3 = 0;
            i4--;
            if (i4 <= 0) {
                i4 = 1;
                n >>= 1;
                if (n == 1) {
                    i4 = 3;
                }
                if (n < 1) {
                    n = i2;
                }
            }

            psrt_p = ptlsrt_t;
            psrt2_p = psrt_p + n;
            do {
                if (psrt_p->z < psrt2_p->z) {
                    f = psrt_p->z;
                    i3 = 1;
                    pt_p = psrt_p->pt_p;
                    psrt_p->pt_p = psrt2_p->pt_p;
                    psrt_p->z = psrt2_p->z;
                    psrt2_p->pt_p = pt_p;
                    psrt2_p->z = f;
                }
                psrt_p++;
                psrt2_p++;
            } while (psrt2_p < psrtend_p);
        } while (i3 || n > 1);
    }

    psrt_p = ptlsrt_t;
    for (pt_p = psrt_p->pt_p; pt_p; psrt_p++, pt_p = psrt_p->pt_p) {
        if ((playback != 0) != (pt_p->flgs & 0x10)) {
            continue;
        }

        fx = pt_p->tx;
        fy = pt_p->ty;
        fz = psrt_p->z;
        oow = 1.0f / fz;
        f2 = oow * fovval;

        fh = 1.0f;
        fw = 1.0f;
        fx1 = 0.5f;
        fy1 = -0.5f;
        imgi_p = NULL;
        img_p = pt_p->img_p;
        if (img_p) {
            i = pt_p->frm;
            imgi_p = img_p->imgi_p[i];
            if (imgi_p) {
                fw = imgi_p->w / 32.0f;
                fh = imgi_p->h / 32.0f;
                fx1 = imgi_p->ax / 32.0f;
                fy1 = imgi_p->ay / 32.0f;
            }
        }

        f = pt_p->rad * 2.0f;
        f *= f2;
        fw *= f;
        fh *= f;
        fx -= fx1 * f;
        fy += fy1 * f;
        fx0 = fx + fw;
        fy0 = fy;
        fy += fh;

        mv_p = &drwtmp_grvx[1];
        mv_p[0].x = fx;
        mv_p[0].y = fy * 1.16667;
        mv_p[0].oow = oow;
        if (fx >= 512.0f) {
            continue;
        }
        mv_p[1].x = fx0;
        mv_p[1].y = fy * 1.16667;
        mv_p[1].oow = oow;
        if (fx0 <= 0.0f) {
            continue;
        }
        mv_p[2].x = fx0;
        mv_p[2].y = fy0 * 1.16667;
        mv_p[2].oow = oow;
        if (fy <= 0.0f) {
            continue;
        }
        mv_p[3].x = fx;
        mv_p[3].y = fy0 * 1.16667;
        mv_p[3].oow = oow;
        if (fy0 >= 384.0f) {
            continue;
        }

        mv_p = &drwtmp_grvx[1];
        v2_p = mv_p + 1;
        v3_p = &drwtmp_grvx[3];
        v4_p = &drwtmp_grvx[4];

        i = pt_p->flgs & 2;
        if (clmode != i) {
            clmode = i;
            if (i) {
                GLIDE_grColorCombine(3, 1, 1);
            } else {
                GLIDE_grColorCombine(1, 1, 1);
            }
        }
        i = pt_p->flgs & 1;
        if (blenda != i) {
            blenda = i;
            if (i) {
                GLIDE_grAlphaBlendFunction(1, 4, 4, 0);
            } else {
                GLIDE_grAlphaBlendFunction(1, 5, 4, 0);
            }
        }

        i = pt_p->color | (int) pt_p->alpha << 24;
        GLIDE_grConstantColorValue(i);
        txn_p = pt_p->txn_p;
        if (!txn_p) {
            txn_p = pt_p->img_p->txn_p;
        }
        if (txn_p) {
            GLIDE_guTexSource(txn_p->texture_handle);
        }

        if (imgi_p) {
            fx1 = imgi_p->s_start;
            fy1 = imgi_p->t_start;
            fx2 = imgi_p->s_end;
            fy2 = imgi_p->t_end;
        } else {
            st_p = ptlst_t;
            fx1 = st_p[0].s;
            fy1 = st_p[0].t;
            fx2 = st_p[2].s;
            fy2 = st_p[2].t;
        }
        mv_p->sow = fx1 * mv_p->oow;
        mv_p->tow = fy1 * mv_p->oow;
        v2_p->sow = fx2 * v2_p->oow;
        v2_p->tow = fy1 * v2_p->oow;
        v3_p->sow = fx2 * v3_p->oow;
        v3_p->tow = fy2 * v3_p->oow;
        v4_p->sow = fx1 * v4_p->oow;
        v4_p->tow = fy2 * v4_p->oow;
        mv_p->qval = mv_p->oow;
        mv_p->qpad = 0.0f;
        mv_p->vpad = 0.0f;
        v2_p->qval = v2_p->oow;
        v2_p->qpad = 0.0f;
        v2_p->vpad = 0.0f;
        v3_p->qval = v3_p->oow;
        v3_p->qpad = 0.0f;
        v3_p->vpad = 0.0f;
        v4_p->qval = v4_p->oow;
        v4_p->qpad = 0.0f;
        v4_p->vpad = 0.0f;

        if (fx > -50.0f && fx0 < 562.0f && fy0 > -50.0f && fy < 434.0f) {
            GS_RenderTri((float *) mv_p, (float *) v2_p, (float *) v4_p);
            if (!(pt_p->flgs & 4)) {
                GS_RenderTri((float *) v2_p, (float *) v3_p, (float *) v4_p);
            }
        }
    }

    GLIDE_grColorCombine(3, 8, 0);
    GLIDE_grConstantColorValue(0xFFFFFFFF);
}
