// object.c -- the list of everything in 3D that is drawn: players, ball, court, shadows

#include "common.h"

#define OBJECTS_IN_BLOCK 32                                // our name

static void add_object_block(void);
static void insert_object(struct object_node *pobj);

struct object_node *olist = NULL;                          // the objects in use, in the order in which they are drawn
struct object_node *ofree = NULL;                          // nodes that wait for a use
struct object_node *current_3dobj = NULL;                  // the one that is being drawn

/*
================
add_object_block

Makes new free nodes when none is left: a block of 32, or a single one, as resource_mode says
================
*/
static void add_object_block(void)
{
    struct object_node *on;
    int i;

    if (resource_mode == 0) {
        ofree = memalign(64, OBJECTS_IN_BLOCK * sizeof(struct object_node));
        if (ofree) {
            on = ofree;
            for (i = 0; i < OBJECTS_IN_BLOCK; i++, on = on->next) {
                if (i == 0) {
                    on->prev = NULL;
                    on->next = on + 1;
                } else if (i == OBJECTS_IN_BLOCK - 1) {
                    on->next = NULL;
                    on->prev = on - 1;
                } else {
                    on->prev = on - 1;
                    on->next = on + 1;
                }
                strcpy(on->object_name, "NO OBJECT");
                on->object_flags = 0;
                on->object_id = 0;
            }
        }
    } else {
        ofree = memalign(64, sizeof(struct object_node));
        if (ofree) {
            on = ofree;
            on->prev = NULL;
            on->next = NULL;
            strcpy(on->object_name, "NO OBJECT");
            on->object_flags = 0;
            on->object_id = 0;
        }
    }
}

/*
================
create_object

Puts something new into the picture: from now on object_draw_func(object_data) is called in every frame. id says which kind of thing it is, for hiding and deleting several at once.
Things with a small draw_order are drawn first, the court before the shadows and these before the players. Of flags, 1 stands for hidden. Returns NULL when there is no memory.
================
*/
struct object_node *create_object(char *name, int id, int flags, int draw_order, void *object_data, void (*object_draw_func)())
{
    struct object_node *on;

    if (!ofree) {
        add_object_block();
        if (!ofree) {
            return NULL;
        }
    }
    on = ofree;

    ofree = on->next;
    if (ofree) {
        ofree->prev = NULL;
    }

    on->object_id = id;
    on->object_flags &= 2;
    on->object_flags |= flags;
    on->object_data = object_data;
    on->draw_order = draw_order;
    on->object_draw_func = object_draw_func;
    strncpy(on->object_name, name, sizeof(on->object_name));
    insert_object(on);
    return on;
}

/*
================
insert_object

Puts pobj into the list of the objects in use, behind those with the same draw_order
================
*/
static void insert_object(struct object_node *pobj)
{
    struct object_node *sn_list;
    struct object_node *last_sn;

    last_sn = olist;
    sn_list = olist;
    if (!sn_list) {
        pobj->next = NULL;
        pobj->prev = NULL;
        olist = pobj;
        return;
    }

    while (sn_list && sn_list->draw_order <= pobj->draw_order) {
        last_sn = sn_list;
        sn_list = sn_list->next;
    }

    if (sn_list == olist) {
        pobj->next = sn_list;
        pobj->prev = NULL;
        if (sn_list) {
            sn_list->prev = pobj;
        }
        olist = pobj;
    } else if (sn_list) {
        pobj->next = sn_list;
        pobj->prev = sn_list->prev;
        sn_list->prev = pobj;
        if (pobj->prev) {
            pobj->prev->next = pobj;
        }
    } else {
        last_sn->next = pobj;
        pobj->prev = last_sn;
        pobj->next = NULL;
    }
}

/*
================
delete_object

Takes an object out of the picture. Its node becomes free again; when nodes are made one by one, those that prealloc_objects() didn't make are given back to the memory.
================
*/
void delete_object(struct object_node *on)
{
    if (on == olist) {
        olist = on->next;
        if (on->next) {
            on->next->prev = NULL;
        }
    } else if (!on->next) {
        on->prev->next = NULL;
    } else {
        on->prev->next = on->next;
        on->next->prev = on->prev;
    }

    if (resource_mode == 0 || (on->object_flags & 2)) {
        on->next = ofree;
        on->prev = NULL;
        if (ofree) {
            ofree->prev = on;
        }
        ofree = on;
    } else {
        free(on);
    }
}

/*
================
delete_object_id

Deletes the first object with this id
================
*/
void delete_object_id(int id)
{
    struct object_node *on;

    on = olist;
    while (on) {
        if (id == on->object_id) {
            delete_object(on);
            return;
        }
        on = on->next;
    }
}

/*
================
delete_multiple_objects

Deletes all objects whose id is the given one in the bits of mask. A mask of -1 compares the whole id.
================
*/
void delete_multiple_objects(int id, int mask)
{
    struct object_node *on;
    struct object_node *os;

    on = olist;
    while (on) {
        os = on->next;
        if ((on->object_id & mask) == id) {
            delete_object(on);
        }
        on = os;
    }
}

/*
================
clear_object_list

Deletes all objects at once: their nodes go in front of the free ones
================
*/
void clear_object_list(void)
{
    struct object_node *on;

    if (olist) {
        if (ofree) {
            on = olist;
            while (on->next) {
                on = on->next;
            }
            on->next = ofree;
            ofree->prev = on;
        }
        ofree = olist;
        olist = NULL;
    }
}

/*
================
hide_multiple_objects

Hides all objects whose id is the given one in the bits of mask
================
*/
void hide_multiple_objects(int id, int mask)
{
    struct object_node *on;

    on = olist;
    while (on) {
        if ((on->object_id & mask) == id) {
            on->object_flags |= 1;
        }
        on = on->next;
    }
}

/*
================
unhide_multiple_objects

Shows them again
================
*/
void unhide_multiple_objects(int id, int mask)
{
    struct object_node *on;

    on = olist;
    while (on) {
        if ((on->object_id & mask) == id) {
            on->object_flags &= ~1;
        }
        on = on->next;
    }
}

/*
================
draw_3d_objects

Draws all objects that aren't hidden. process_dispatch() calls it once for each frame.
================
*/
void draw_3d_objects(void)
{
    struct object_node *pobj;

    pobj = olist;
    current_3dobj = pobj;
    while (pobj) {
        if (!(pobj->object_flags & 1)) {
            pobj->object_draw_func(pobj->object_data);
        }
        pobj = pobj->next;
        current_3dobj = pobj;
    }
}

/*
================
hide_all_3d_objects
================
*/
void hide_all_3d_objects(void)
{
    struct object_node *pobj;

    pobj = olist;
    while (pobj) {
        pobj->object_flags |= 1;
        pobj = pobj->next;
    }
}

/*
================
unhide_all_3d_objects
================
*/
void unhide_all_3d_objects(void)
{
    struct object_node *pobj;

    pobj = olist;
    while (pobj) {
        pobj->object_flags &= ~1;
        pobj = pobj->next;
    }
}

/*
================
prealloc_objects

Makes count free nodes at the start of the program, for a resource_mode of 0. Without memory for them the program stops here.
================
*/
void prealloc_objects(int count)
{
    struct object_node *on;
    struct object_node *last;
    int i;

    if (resource_mode == 0) {
        if (!ofree) {
            on = memalign(64, count * sizeof(struct object_node));
            if (on) {
                last = NULL;
                for (i = 0; i < count; i++, on++) {
                    if (i == 0) {
                        ofree = on;
                        on->prev = NULL;
                        on->next = NULL;
                    } else {
                        on->prev = last;
                        on->next = NULL;
                        last->next = on;
                    }
                    strcpy(on->object_name, "NO OBJECT");
                    on->object_flags = 2;
                    on->object_id = 0;
                    last = on;
                }
            } else {
                while (1) {
                }
            }
        }
    }
}
