#include "interface.h"

#include <ncurses.h>
#include <sys/time.h>
#include <unistd.h>
void initialize_int() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
  timeout(0);

  // рамка
  for (int y = 0; y <= FIELD_HEIGHT + 1; y++) {
    mvaddch(1 + y, 1, '|');
    mvaddch(1 + y, FIELD_WIDTH + 2, '|');
  }
  for (int x = 0; x <= FIELD_WIDTH + 1; x++) {
    mvaddch(1, 1 + x, '-');
    mvaddch(FIELD_HEIGHT + 2, 1 + x, '-');
  }

  return;
}
void clear_start_message() {
  for (int y = 10; y <= 10; y++) {
    for (int x = 4; x <= 23; x++) {
      if (x == 12) {
        mvaddch(y, x, '|');
      } else {
        mvaddch(y, x, ' ');
      }
    }
  }
}
void print_gameover() {
  mvprintw(10, 4, "GAME OVER");
  mvprintw(11, 4, "PRESS ENTER TO START AGAIN");
}
void clear_gameover_message() {
  for (int y = 10; y <= 11; y++) {
    for (int x = 4; x <= 35; x++) {
      if (x == 12) {
        mvaddch(y, x, '|');
      } else {
        mvaddch(y, x, ' ');
      }
    }
  }
}

void draw_active_piece() {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      int y = current.y + i;
      int x = current.x + j;
      if (y >= 0 && y < 20 && x >= 0 && x < 10) {
        if (FIGURES[current.type][current.rotation][i][j])
          mvaddch(y + 2, x + 2, '*');
      }
    }
  }
}
void draw_refreshables() {
  mvprintw(6, FIELD_WIDTH + 5, "HIGH SCORE");
  mvprintw(7, FIELD_WIDTH + 5, "%d", gameInfo.high_score);

  mvprintw(8, FIELD_WIDTH + 5, "SCORE");
  mvprintw(9, FIELD_WIDTH + 5, "%d", current_score);

  mvprintw(10, FIELD_WIDTH + 5, "LEVEL");
  mvprintw(11, FIELD_WIDTH + 5, "%d", gameInfo.speed);
  if (current_state != START && current_state != GAME_OVER) {
    print_next();
    for (int i = 0; i < 20; i++) {
      for (int j = 0; j < 10; j++) {
        mvaddch(i + 2, j + 2, gameInfo.field[i][j] ? '*' : ' ');
      }
    }
    draw_active_piece();
  }
  if (current_state == GAME_OVER) print_gameover();
}
void draw_controls() {
  mvprintw(15, FIELD_WIDTH + 17, "RIGHT/LEFT ARROWS - RIGHT OR LEFT");
  mvprintw(16, FIELD_WIDTH + 17, "DOWN ARROW - DROP PIECE");
  mvprintw(17, FIELD_WIDTH + 17, "Q - ROTATE");
  mvprintw(18, FIELD_WIDTH + 17, "P - PAUSE");
  mvprintw(19, FIELD_WIDTH + 17, "ESC - EXIT");
  mvprintw(20, FIELD_WIDTH + 17, "ENTER - START GAME");
}
void runtime_loop() {
  draw_controls();
  struct timeval last_tick;
  gettimeofday(&last_tick, NULL);
  struct timeval last_key_time;
  gettimeofday(&last_key_time, NULL);
  long tick_delay = 500000;

  int last_key = ERR;
  int last_speed = 1;
  while (1) {
    struct timeval current_time;
    gettimeofday(&current_time, NULL);
    int ch = getch();
    if (ch != ERR) {
      // чтобы не ускоряться при холде
      if (ch != last_key || difference(current_time, last_key_time) > 150000L) {
        UserAction_t action = keyToAction(ch);
        bool hold = (ch == last_key);
        userInput(action, hold);
        if (action == Terminate) break;
        last_key = ch;
        last_key_time = current_time;
      }
    } else {
      last_key = ERR;  // отпускание клавиши
    }
    if (difference(current_time, last_tick) >=
        tick_delay) {  // если пора тикать
      updateCurrentState();
      last_tick = current_time;
      if (gameInfo.speed != last_speed) {  // если изменилась скорость игры
        last_speed = gameInfo.speed;
        if (gameInfo.speed == 1)
          tick_delay = 500000;
        else
          tick_delay = (long)(tick_delay * 0.7);
      }
    }
    draw_refreshables();
    if (current_state == START) {
      mvprintw(10, 4, "PRESS ENTER TO START");
    }
    if (current_state != START && current_state != GAME_OVER &&
        gameInfo.pause == 1) {
      mvprintw(10, 4, "PAUSED");
    }
    refresh();
  }
  return;
}
UserAction_t keyToAction(int ch) {
  switch (ch) {
    case '\n':
      return Start;
    case 'p':
    case 'P':
      return Pause;
    case 27:
      return Terminate;  // ESC
    case KEY_LEFT:
      return Left;
    case KEY_RIGHT:
      return Right;
    case KEY_UP:
      return Up;
    case KEY_DOWN:
      return Down;
    case 'q':
    case 'Q':
      return Action;
    default:
      return -1;
  }
}
long difference(struct timeval t1, struct timeval t2) {
  return (t1.tv_sec - t2.tv_sec) * 1000000L + (t1.tv_usec - t2.tv_usec);
}
void print_next() {
  int start_y = 1;
  int start_x = FIELD_WIDTH + 5;
  mvprintw(start_y, start_x, "NEXT:");
  mvprintw(start_y + 1, start_x, "+----+");

  for (int i = 0; i < 2; i++) {
    mvaddch(start_y + i + 2, start_x, '|');
    for (int j = 0; j < 4; j++) {
      mvaddch(start_y + i + 2, start_x + j + 1,
              gameInfo.next[i][j] ? '*' : ' ');
    }
    mvaddch(start_y + i + 2, start_x + 5, '|');
  }

  mvprintw(start_y + 4, start_x, "+----+");
}