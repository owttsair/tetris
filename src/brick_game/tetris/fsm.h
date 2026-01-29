
#ifndef FSM_H
#define FSM_H
typedef enum {
  START = 0,
  SPAWN,
  MOVING,
  SHIFTING,
  ATTACHING,
  GAME_OVER
} tetris_state;
#endif
