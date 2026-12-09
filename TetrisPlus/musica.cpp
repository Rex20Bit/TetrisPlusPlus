#include "musica.h"
#include <windows.h>
#include <mmsystem.h>

// Collega automaticamente la libreria audio di Windows
#pragma comment(lib, "winmm.lib")

void AvviaMusicaSottofondo(const std::wstring& percorsoFile) {
    // SND_ASYNC avvia la musica in parallelo senza bloccare Immediate2D
    // SND_LOOP ripete la traccia in loop
    PlaySound(percorsoFile.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
}

void FermaMusica() {
    PlaySound(NULL, 0, 0);
}