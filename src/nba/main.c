// main.c -- the start of the game itself

#include "common.h"

/*
================
nba_main

Makes room for everything that is made while the game runs, starts its first process and hands over to process_dispatch()
================
*/
void nba_main(int *args)
{
    switch_init();
    init_sprites();

    prealloc_processes(60);
    prealloc_objects(30);
    prealloc_textures(230);
    prealloc_sprites(600);

    qcreate("main", 0, main_proc, 0, 0, 0, 0);
    process_dispatch();
}
