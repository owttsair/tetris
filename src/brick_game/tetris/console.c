#include "console.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../../gui/cli/interface.h"
#include "fsm.h"
#include "highscore.h"

GameInfo_t gameInfo;
tetris_state current_state = START;
ActivePiece current;
int next_figure_type = 9;
int current_score = 0;

void try_fall() {
  if (can_place(current.x, current.y + 1, current.rotation)) {
    current.y++;
  } else {
    current_state = ATTACHING;
  }
}
int can_place(int new_x, int new_y, int new_rot) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (FIGURES[current.type][new_rot][i][j]) {
        int fx = new_x + j;
        int fy = new_y + i;
        // границы
        if (fx < 0 || fx >= 10 || fy < 0 || fy >= 20) return 0;
        // столкновение с уже упавшими
        if (gameInfo.field[fy][fx]) return 0;
      }
    }
  }
  return 1;
}
void userInput(UserAction_t action, bool hold) {
  (void)hold;  // не нужен, чтобы -wextra не ругался
  switch (current_state) {
    case START:
      if (action == Start) {
        roll_next();
        current_state = SPAWN;
        clear_start_message();
      }
      break;

    case MOVING:
      switch (action) {
        case Left:
          if (!gameInfo.pause) {
            if (can_place(current.x - 1, current.y, current.rotation)) {
              current.x--;
            }
          }
          break;
        case Right:
          if (!gameInfo.pause) {
            if (can_place(current.x + 1, current.y, current.rotation)) {
              current.x++;
            }
          }
          break;
        case Down:
          if (!gameInfo.pause) {
            while (can_place(current.x, current.y + 1, current.rotation)) {
              current.y++;
            }
          }
          current_state = ATTACHING;
          break;
        case Pause:
          gameInfo.pause = !gameInfo.pause;
          break;
        case Action:;
          if (!gameInfo.pause) {
            int new_rot = (current.rotation + 1) % 4;
            if (can_place(current.x, current.y, new_rot)) {
              current.rotation = new_rot;
            }
          }
          break;
        default:
          break;
      }
      break;

    case GAME_OVER:
      if (action == Start) {
        cleanup_game();
        initialize_game();
        current_score = 0;
        gameInfo.pause = 0;
        roll_next();
        clear_gameover_message();
        gameInfo.speed = 1;
        current_state = SPAWN;
      }
      break;
    default:
      break;
  }
}
GameInfo_t updateCurrentState() {
  switch (current_state) {
    case START:

      break;
    case SPAWN:
      init_first_piece();
      if (!can_place(current.x, current.y, current.rotation)) {
        current_state = GAME_OVER;
      } else {
        roll_next();
        current_state = MOVING;
      }
      break;
    case MOVING:
      if (!gameInfo.pause) {
        try_fall();
      }
      break;

    case SHIFTING:
      shift_lines();
      current_state = SPAWN;
      break;

    case ATTACHING:
      attach_piece();
      current_state = SHIFTING;
      break;

    case GAME_OVER:
      gameInfo.pause = 1;

      break;
  }

  return gameInfo;
}
void initialize_game() {
  srand(time(NULL));
  gameInfo.field = (int **)malloc(20 * sizeof(int *));
  for (int i = 0; i < 20; i++) {
    gameInfo.field[i] = (int *)malloc(10 * sizeof(int));
    for (int j = 0; j < 10; j++) {
      gameInfo.field[i][j] = 0;
    }
  }

  gameInfo.next = (int **)malloc(2 * sizeof(int *));
  for (int i = 0; i < 2; i++) {
    gameInfo.next[i] = (int *)malloc(4 * sizeof(int));
    for (int j = 0; j < 4; j++) {
      gameInfo.next[i][j] = 0;
    }
  }

  gameInfo.score = 0;
  gameInfo.level = 1;
  gameInfo.speed = 1;
  gameInfo.pause = 0;
}
void init_first_piece() {
  current.type = next_figure_type;
  current.rotation = 0;
  current.x = 4;
  current.y = 0;
}
void cleanup_game() {
  for (int i = 0; i < 20; i++) {
    free(gameInfo.field[i]);
  }
  free(gameInfo.field);

  for (int i = 0; i < 2; i++) {
    free(gameInfo.next[i]);
  }
  free(gameInfo.next);
}
void shift_lines() {
  int rows_amount = 0;
  for (int y = 19; y >= 0; y--) {
    int full = 1;
    int all_zeroes = 0;
    for (int x = 0; x < 10; x++) {
      if (gameInfo.field[y][x] == 0) {
        full = 0;
        break;
      }
    }
    if (!full) {
      all_zeroes = 1;
      for (int x = 0; x < 10; x++) {
        if (gameInfo.field[y][x] == 1) {
          all_zeroes = 0;
          break;
        }
      }
    }
    if (all_zeroes == 1) break;
    if (full) {
      rows_amount += 1;
      for (int yy = y; yy > 0; yy--) {
        for (int x = 0; x < 10; x++) {
          gameInfo.field[yy][x] = gameInfo.field[yy - 1][x];
        }
      }
      for (int x = 0; x < 10; x++) {
        gameInfo.field[0][x] = 0;
      }
      y++;
    }
  }
  current_score += calculate_score(rows_amount);
  if (current_score > gameInfo.high_score) {
    gameInfo.high_score = current_score;
    save_high_score(gameInfo.high_score);
  }
  if (current_score <= 5400) {
    gameInfo.speed = current_score / 600 + 1;
  }
}
int calculate_score(int row_number) {
  if (row_number == 1)
    return 100;
  else if (row_number == 2)
    return 300;
  else if (row_number == 3)
    return 700;
  else if (row_number > 3)
    return 1500;
  else
    return 0;
}
void attach_piece() {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (FIGURES[current.type][current.rotation][i][j]) {
        int fy = current.y + i;
        int fx = current.x + j;

        if (fy >= 0 && fy < 20 && fx >= 0 && fx < 10) {
          gameInfo.field[fy][fx] = 1;
        }
      }
    }
  }
}
void roll_next() {
  int dice_roll = (rand() % 7);
  next_figure_type = dice_roll;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 4; j++) {
      gameInfo.next[i][j] = FIGURES[dice_roll][0][i][j];
    }
  }
}