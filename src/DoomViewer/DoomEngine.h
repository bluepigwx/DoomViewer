#pragma once

#include "SDL.h"
#include "DataTypes.h"
#include "Map.h"

class DoomEngine
{
public:
    DoomEngine();
    ~DoomEngine();

    int32_t Init(uint16_t width, uint16_t height);
    void Release();

    int32_t LoadMap(const char* Name);

    void Tick();

private:
    void Render();

    class Player* CreatePlayer(int32_t type);

    void KeyPress(int32_t key);

private:
    Map* m_Map;
    bool m_Running = false;

    SDL_Window* m_pWindow;
    SDL_Renderer* m_pRender;

    class Player* m_Player;
};
