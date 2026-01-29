#include "highscore.h"

#include <stdio.h>

int load_high_score() {
  FILE *f = fopen("highscore.dat", "rb");
  if (!f) return 0;
  HighScore hs;
  if (fread(&hs, sizeof(HighScore), 1, f) != 1) {
    fclose(f);
    return 0;
  }
  fclose(f);
  if (hs.checksum != calc_checksum(hs.score)) {
    return 0;  // файл подменили или битый
  }
  return hs.score;
}

void save_high_score(int score) {
  HighScore hs;
  hs.score = score;
  hs.checksum = calc_checksum(score);

  FILE *f = fopen("highscore.dat", "wb");
  if (!f) return;

  fwrite(&hs, sizeof(HighScore), 1, f);
  fclose(f);
}
int calc_checksum(int score) { return score ^ 0x5A5A5A5A; }