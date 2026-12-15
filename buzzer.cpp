#include "buzzer.h"
#include "pitches.h"

const int buzzerPin = 7;
bool songEnded = true;

// da music 🎵 🥔
// temu mario

int melody[] = {
  E5, E5, REST, E5,
  REST, C5, E5, REST,
  G5, REST, REST, REST,
  G4, REST, REST, REST,

  C5, REST, G4, REST,
  E4, REST, A4, REST,
  B4, A4, G4, E5,
  G5, A5, REST
};


int durations[] = {
  800, 800, 800, 800,
  800, 800, 800, 800,
  400, 400, 400, 400,
  400, 400, 400, 400,

  400, 400, 400, 400,
  400, 400, 400, 400,
  800, 800, 800, 800,
  800, 800, 400
};

const byte melodyLength = sizeof(melody) / sizeof(melody[0]);

static byte step = 0;
static bool noteStarted = false;
static bool songPaused = false;
static unsigned long noteStartTime = 0;
static unsigned int activeNoteMs = 0;
static unsigned int activeGapMs = 0;

void startSong() {
  noTone(buzzerPin);
  step = 0;
  noteStarted = false;
  songPaused = false;
  songEnded = false;
}

void playSong() {
  if (songEnded || songPaused) return;

  if (!noteStarted) {
    unsigned long scaledDuration =
      (unsigned long)durations[step] * 500 / 1000UL;

    if (scaledDuration < 60) scaledDuration = 60;

    activeNoteMs = (unsigned int)scaledDuration;
    activeGapMs = activeNoteMs / 8;
    if (activeGapMs < 15) activeGapMs = 15;

    if (melody[step] == REST) {
      noTone(buzzerPin);
    } else {
      tone(buzzerPin, melody[step], activeNoteMs);
    }
    noteStartTime = millis();
    noteStarted = true;
    return;
  }

  unsigned long totalNoteTime = activeNoteMs + activeGapMs;
  if ((unsigned long)(millis() - noteStartTime) < totalNoteTime) return;

  noTone(buzzerPin);
  step = (step + 1) % melodyLength;
  noteStarted = false;
}

void pauseSong() {
  if (songEnded || songPaused) return;

  noTone(buzzerPin);
  noteStarted = false;
  songPaused = true;
}

void resumeSong() {
  if (songEnded) return;

  songPaused = false;
  noteStarted = false;
}

void playMilestoneCue(int note, unsigned int durationMs) {
  tone(buzzerPin, note, durationMs);
}

void stopSong() {
  noTone(buzzerPin);
  step = 0;
  noteStarted = false;
  songPaused = false;
  songEnded = true;
}

bool isSongPlaying() {
  return !songEnded && !songPaused;
}