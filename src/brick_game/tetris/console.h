
#ifndef CONSOLE_H
#define CONSOLE_H
#include <stdbool.h>

#include "figures.h"
#include "fsm.h"
#include "highscore.h"
#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20

typedef enum {
  Start,      // Enter
  Pause,      // P
  Terminate,  // Esc
  Left,
  Right,
  Up,
  Down,
  Action  // Q
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

extern GameInfo_t gameInfo;
extern int next_figure_type;
extern tetris_state current_state;
extern int current_score;
extern ActivePiece current;

void userInput(UserAction_t action, bool hold);
void initialize_game();
int can_place(int new_x, int new_y, int new_rot);
void try_fall();
void init_first_piece();
GameInfo_t updateCurrentState();
void cleanup_game();
void roll_next();
void attach_piece();
void shift_lines();
int calculate_score(int row_number);
#endif
