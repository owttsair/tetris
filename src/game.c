#include <ncurses.h>

#include "./brick_game/tetris/console.h"
#include "./gui/cli/interface.h"
int main() {
  initialize_game();
  gameInfo.high_score = load_high_score();
  initialize_int();
  runtime_loop();

  endwin();
  cleanup_game();
  return 0;
}
