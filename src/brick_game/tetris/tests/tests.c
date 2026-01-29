#include <check.h>
#include <stdio.h>
#include <stdlib.h>

#include "../../../gui/cli/interface.h"
#include "../console.h"
Suite *game_suite(void);
START_TEST(test_two_row_score) {
  // check that two lines give 300 points
  initialize_game();
  gameInfo.high_score = load_high_score();
  for (int i = 19; i >= 18; i--) {
    for (int j = 0; j < 10; j++) {
      gameInfo.field[i][j] = 1;
    }
  }

  shift_lines();

  ck_assert_int_eq(current_score, 300);
  ck_assert_int_eq(gameInfo.level, 1);
  ck_assert_int_eq(gameInfo.pause, 0);
  cleanup_game();
}
END_TEST

START_TEST(test_generation_and_falling) {
  initialize_game();
  while (next_figure_type != 0) {
    roll_next();  // roll till long 4x1 piece
  }
  ck_assert_int_eq(gameInfo.next[1][0], 1);
  ck_assert_int_eq(gameInfo.next[1][1], 1);
  ck_assert_int_eq(gameInfo.next[1][2], 1);
  ck_assert_int_eq(gameInfo.next[1][3], 1);  // check
  current_state = SPAWN;
  updateCurrentState();
  userInput(Down, false);                 // fall the piece
  ck_assert(current_state == ATTACHING);  // check that game went to attaching
  updateCurrentState();
  int count_ones = 0;
  for (int j = 0; j < 10; j++) {
    if (gameInfo.field[19][j] == 1) count_ones += 1;
  }  // check that the piece is on the field
  ck_assert_int_eq(count_ones, 4);
  cleanup_game();
}
END_TEST

START_TEST(check_after_game_over) {
  initialize_game();
  current_state = GAME_OVER;
  updateCurrentState();
  ck_assert_int_eq(gameInfo.pause, 1);  // check that its paused (it should be)
  userInput(Pause, false);
  ck_assert_int_eq(gameInfo.pause, 1);  // check that user can't unpause
  userInput(Right, true);
  updateCurrentState();
  ck_assert(current_state ==
            GAME_OVER);  // check that nothing happens with random input
  userInput(Start, false);
  ck_assert(current_state == SPAWN);  // check we went into spawning
  for (int i = 0; i >= 19; i++) {
    for (int j = 0; j < 10; j++) {
      ck_assert(gameInfo.field[i][j] == 0);
    }
  }  // field exists and empty
  cleanup_game();
}
END_TEST

START_TEST(check_falling) {
  initialize_game();
  for (int i = 4; i <= 19; i++) {
    for (int j = 1; j < 10; j++) {
      gameInfo.field[i][j] = 1;  // can fall for a bit
    }
  }

  while (next_figure_type != 0) {
    roll_next();  // roll till long 4x1 piece
  }               // for predictability
  current_state = SPAWN;
  updateCurrentState();
  ck_assert(current_state == MOVING);
  updateCurrentState();
  ck_assert(current_state == MOVING);
  updateCurrentState();
  ck_assert(current_state == MOVING);
  updateCurrentState();
  ck_assert(current_state == ATTACHING);
  updateCurrentState();
  int count_ones = 0;
  for (int j = 0; j < 10; j++) {
    if (gameInfo.field[3][j] == 1) count_ones += 1;
  }  // check that the piece is on the field
  ck_assert_int_eq(count_ones, 4);
  cleanup_game();
}
END_TEST

START_TEST(four_rows) {
  initialize_game();
  for (int i = 7; i <= 19; i++) {
    for (int j = 1; j < 10; j++) {
      gameInfo.field[i][j] = 1;
    }
  }
  while (next_figure_type != 0) {
    roll_next();  // roll till long 4x1 piece
  }               // for predictability
  current_state = SPAWN;
  updateCurrentState();
  userInput(Action, false);
  ck_assert_int_eq(current.rotation, 1);  // check that piece rotated
  for (int i = 0; i < 15; i++) {
    userInput(Left, false);
  }
  ck_assert_int_eq(current.x, -2);  // piece at the very left
  userInput(Down, true);
  updateCurrentState();
  updateCurrentState();
  ck_assert_int_eq(current_score, 1500);
  ck_assert_int_eq(gameInfo.speed, 3);
  for (int i = 0; i <= 10; i++) {
    for (int j = 0; j < 10; j++) {
      ck_assert_int_eq(gameInfo.field[i][j], 0);
    }
  }
  cleanup_game();
}
END_TEST

START_TEST(test_high_score) {
  initialize_game();
  gameInfo.high_score = load_high_score();
  ck_assert_int_eq(gameInfo.high_score, 1500);
  current_score = 30000;
  shift_lines();
  ck_assert_int_eq(gameInfo.high_score, 30000);
  cleanup_game();
  initialize_game();
  gameInfo.high_score = load_high_score();
  ck_assert_int_eq(gameInfo.high_score, 30000);
}
END_TEST

Suite *game_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("Game");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_two_row_score);
  tcase_add_test(tc_core, test_generation_and_falling);
  tcase_add_test(tc_core, check_after_game_over);
  tcase_add_test(tc_core, check_falling);
  tcase_add_test(tc_core, four_rows);
  tcase_add_test(tc_core, test_high_score);
  suite_add_tcase(s, tc_core);
  return s;
}

int main() {
  int number_failed;
  Suite *s;
  SRunner *sr;

  s = game_suite();
  sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}