
#ifndef INTERFACE_H
#define INTERFACE_H
#include <sys/time.h>

#include "../../brick_game/tetris/console.h"
void initialize_int();
void runtime_loop();
UserAction_t keyToAction(int ch);
void print_next();
void draw_active_piece();
void print_gameover();
void clear_start_message();
void clear_gameover_message();
void draw_refreshables();
void draw_controls();
long difference(struct timeval t1, struct timeval t2);
#endif
