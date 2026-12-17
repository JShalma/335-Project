#include "Buzzer.h"

struct Note
{
    int frequency;
    int duration;
};

static const Note STARTUP_TUNE[] = {{523, 100}, {659, 100}, {784, 100}, {1047, 200}, {0, 0}};
static const Note SHAKE_TUNE[] = {{880, 40}, {1175, 60}, {0, 0}};
static const Note CORRECT_TUNE[] = {{988, 80}, {1319, 250}, {0, 0}};
static const Note INCORRECT_TUNE[] = {{392, 150}, {0, 30}, {311, 350}, {0, 0}};
static const Note WIN_TUNE[] = {{523, 120}, {659, 120}, {784, 120}, {1047, 200}, {0, 40}, {784, 120}, {1047, 400}, {0, 0}};
static const Note LOSE_TUNE[] = {{494, 200}, {466, 200}, {440, 200}, {415, 500}, {0, 0}};

static const Note *currentNote = nullptr;
static unsigned long noteStart = 0;

void onBuzzer(int frequency, unsigned long duration) { tone(BUZZER_PIN, frequency, duration); }
void offBuzzer() { noTone(BUZZER_PIN); }

static void startNote(const Note *note)
{
    offBuzzer();
    if (note == nullptr || note->duration == 0)
    {
        currentNote = nullptr;
        return;
    }

    currentNote = note;
    noteStart = millis();
    if (note->frequency > 0)
        onBuzzer(note->frequency, note->duration);
}

void playMusic(BuzzerMusic music)
{
    switch (music)
    {
    case BuzzerMusic::STARTUP:
        startNote(STARTUP_TUNE);
        break;
    case BuzzerMusic::SHAKE:
        startNote(SHAKE_TUNE);
        break;
    case BuzzerMusic::CORRECT_ANSWER:
        startNote(CORRECT_TUNE);
        break;
    case BuzzerMusic::INCORRECT_ANSWER:
        startNote(INCORRECT_TUNE);
        break;
    case BuzzerMusic::WIN:
        startNote(WIN_TUNE);
        break;
    case BuzzerMusic::LOSE:
        startNote(LOSE_TUNE);
        break;
    case BuzzerMusic::NONE:
        startNote(nullptr);
        break;
    }
}

void updateBuzzer()
{
    if (currentNote != nullptr && millis() - noteStart >= (unsigned long)currentNote->duration)
        startNote(currentNote + 1);
}

bool isMusicPlaying() { return currentNote != nullptr; }
