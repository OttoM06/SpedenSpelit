#include "pitches.h"

const int buzzerPin = 7;

void playNote(int note, int ms) {
  tone(buzzerPin, note, ms);
  delay(ms * 1.3);
  noTone(buzzerPin);
}

void playSong() {
  playNote(NOTE_C4, 400);
  playNote(NOTE_C4, 400);
  playNote(NOTE_G4, 400);
  playNote(NOTE_G4, 400);
  playNote(NOTE_A4, 400);
  playNote(NOTE_A4, 400);
  playNote(NOTE_G4, 800);

  playNote(NOTE_F4, 400);
  playNote(NOTE_F4, 400);
  playNote(NOTE_E4, 400);
  playNote(NOTE_E4, 400);
  playNote(NOTE_D4, 400);
  playNote(NOTE_D4, 400);
  playNote(NOTE_C4, 800);
}
