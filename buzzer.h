#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>
#include "utils.h"

extern bool songEnded;

void startSong();
void playSong(unsigned int gameIntervalMs);
void pauseSong();
void resumeSong();
void playMilestoneCue(int note, unsigned int durationMs);
void stopSong();
bool isSongPlaying();

#endif // BUZZER_H