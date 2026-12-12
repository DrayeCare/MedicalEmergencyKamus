#pragma once

#include <SDL.h>
#include "../libs/imgui/imgui.h"

class EasterEgg
{
public:
    enum SoundMode
    {
        SOUND_SILENT = 0,
        SOUND_BEEP = 1,
        SOUND_FLATLINE = 2
    };

    virtual ~EasterEgg() = default;
    virtual void renderUI(SDL_Renderer *renderer) = 0;

    virtual void onActivate() {}
    virtual int soundMode() const { return SOUND_SILENT; }
};
