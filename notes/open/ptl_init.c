// ptl_init (nba/particle.c, 316 bytes): 36 of 79 instructions differ
/*
OPEN: nearly all of them only in a register: the original has i in $v1 and the address of the next particle in $a0, here it is the other way round; in the second loop n * 16 stays in one register
from round to round, here it is copied once. Tried: `while`, `for`, `do while` and an endless loop with a break for the second loop; n++ inside of the statement; (ptlimg_t + n)->; txn_p for
particletxnp; the first loop downwards, with pt_p++ in its head, with an index, and with pt_p = pt_p->nxt_p.
First loop counter and pointer exchanged. Advancing before linking scores 34 but contradicts lines 213 and 214. Chained setup scores 48.
*/
/*
================
ptl_init

Gets the memory for 1200 particles and the picture that they all come from, and starts to draw them. When one of the two fails there simply are no particles.
================
*/
void ptl_init(void)
{
    PTL *pt_p;
    texture_node_t *txn_p;
    int n, i;

    ptllst_p = NULL;
    ptlfree_p = NULL;
    if (!ptlmem_p) {
        ptlmem_p = memalign(64, 1200 * sizeof(PTL));
        if (!ptlmem_p) {
            return;
        }
    }

    pt_p = ptlmem_p;
    ptlfree_p = pt_p;
    for (i = 0; i < 1199; i++) {
        pt_p->nxt_p = pt_p + 1;
        pt_p++;
    }
    pt_p->nxt_p = NULL;

    txn_p = create_texture("ptl.img", 10, 0, 0, 1);
    particletxnp = txn_p;
    if (!txn_p) {
        ptlfree_p = NULL;
        return;
    }
    n = 0;
    while (ptlimg_t[n].txnum >= 0) {
        ptlimg_t[n].txn_p = particletxnp;
        n++;
    }
    create_object("ptl", 0x500, 0, 0xF0000, NULL, ptl_draw);
}
