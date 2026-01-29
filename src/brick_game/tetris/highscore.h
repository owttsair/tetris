#ifndef HIGHSCORE_H
#define HIGHSCORE_H

typedef struct {
  int score;
  int checksum;
} HighScore;

int load_high_score();
void save_high_score(int score);
int calc_checksum(int score);
#endif
