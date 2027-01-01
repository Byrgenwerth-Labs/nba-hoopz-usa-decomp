// prealloc_sprites (goose/sprites.c, 280 bytes): 14 of 70 instructions differ, only in their registers
/*
OPEN: all instructions and their order are the original's, but three variables stand in other registers: `last` has $a1 in the original and $v1 here, `i` $v1 and $a0, and the value of
free_sprite_node_list that the first loop keeps has $a0 and $a1. In the original something keeps `last` out of $v1, as if it were still needed behind `sn->si = last->si + 1`.
Tried without effect: `last = NULL` in front of the test, in the head of the loop and at the top of the function; `while` for `for`; other orders of the statements in both branches of the
first loop; `sn->prev->next = sn`; `sn = last->next`, `&last->si[1]` and `sn->si++` in the second loop; the second loop with a test in its middle or with `last` set at its end (24 or 25
instructions differ); without `last` in it (9 differ, but the original has the variable); and 250 random combinations of these.
Last in v1 instead of a1. Shared link setup gives 19, testing last for the first node gives 22.
*/
/*
================
prealloc_sprites

Makes count free nodes with their sprites at the start of the program. Flag 4 marks them. Without memory for the nodes the program stops here.
================
*/
void prealloc_sprites(int count)
{
    int i;
    sprite_node_t *sn;
    sprite_node_t *last;

    if (resource_mode == 0) {
        if (!free_sprite_node_list) {
            sn = memalign(64, count * sizeof(sprite_node_t));
            if (!sn) {
                while (1) {
                }
            }

            last = NULL;
            for (i = 0; i < count; i++, sn++) {
                if (i == 0) {
                    free_sprite_node_list = sn;
                    sn->prev = NULL;
                    sn->next = NULL;
                } else {
                    sn->prev = last;
                    sn->next = NULL;
                    last->next = sn;
                }
                sn->mode = 4;
                last = sn;
            }

            sn = free_sprite_node_list;
            sn->si = memalign(64, count * sizeof(sprite_info_t));
            while (sn->next) {
                last = sn;
                sn = sn->next;
                sn->si = last->si + 1;
            }
        }
    }
}
