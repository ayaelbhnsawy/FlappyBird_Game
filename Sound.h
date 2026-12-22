#ifndef SOUND_H
#define SOUND_H

#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

inline void playBackground() {
    PlaySound(TEXT("Game.wav"), NULL,
        SND_FILENAME | SND_ASYNC | SND_LOOP);
}

inline void playGameOver() {
    PlaySound(TEXT("GameOver.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

#endif
