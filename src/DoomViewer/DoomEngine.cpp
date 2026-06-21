#include <SDL.h>
#include <iostream>

#include "DoomEngine.h"
#include "WADLoader.h"
#include "Player.h"


DoomEngine::DoomEngine():
m_Running(false),
m_pWindow(nullptr),
m_pRender(nullptr),
m_Map(nullptr)
{

}


DoomEngine::~DoomEngine()
{
    Release();
}


int32_t DoomEngine::Init(uint16_t width, uint16_t height)
{
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
    {
        std::cout << "SDL init failed SDL_Error: " << SDL_GetError() << std::endl;
        return -1;
    }

    m_pWindow = SDL_CreateWindow("DoomViewer", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN);
    if (!m_pWindow)
    {
        std::cout << "SDL create window failed SDL_Error: " << SDL_GetError() << std::endl;
        return -2;
    }

    m_pRender = SDL_CreateRenderer(m_pWindow, -1, SDL_RENDERER_SOFTWARE);
    if (!m_pRender)
    {
        std::cout << "SDL create render failed SDL_Error: " << SDL_GetError() << std::endl;
        return -3;
    }

    if (SDL_RenderSetLogicalSize(m_pRender, width, height) != 0)
    {
        std::cout << "SDL fail to set logical size SDL_Error: " << SDL_GetError() << std::endl;
        return -4;
    }

    SDL_SetRenderDrawColor(m_pRender, 0, 0, 0, 0);

    LoadMap("E1M1");

    m_Running = true;

    return 0;
}


void DoomEngine::Release()
{
    if (m_Map)
    {
        m_Map->Reset();
        delete m_Map;
        m_Map = nullptr;
    }

    if (m_pRender)
    {
        SDL_DestroyRenderer(m_pRender);
        m_pRender = nullptr;
    }

    if (m_pWindow)
    {
        SDL_DestroyWindow(m_pWindow);
        m_pWindow = nullptr;
    }
}


int32_t DoomEngine::LoadMap(const char* Name)
{
    WADLoader wadloader("..\\..\\assets\\DOOM.WAD");
    wadloader.LoadWAD();

    m_Map = new Map(Name);
    m_Map->Init(m_pRender);

    wadloader.LoadMapData(*m_Map);

    m_Player = CreatePlayer(1);
    m_Map->m_pPlayer = m_Player;

    return 0;
}


void DoomEngine::Tick()
{
    while (m_Running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                m_Running = false;
                break;
            case SDL_KEYDOWN:
                KeyPress(event.key.keysym.sym);
                break;
            default:
                break;
            }
        }

        Render();
    }
}


void DoomEngine::KeyPress(int32_t key)
{
    switch (key)
    {
    case SDLK_n:
        m_Map->StepDebugNodeID();
        break;
    default:
        break;
    }
}


Player* DoomEngine::CreatePlayer(int32_t type)
{
    for (auto thing : m_Map->GetThings())
    {
        if (thing.Type == type && (type <= MAX_PLAYER_INDEX))
        {
            Player* NewPlayer = new Player();
            NewPlayer->XPosition = thing.XPosition;
            NewPlayer->YPosition = thing.YPosition;
            NewPlayer->Angle = thing.Angle;

            return NewPlayer;
        }
    }

    return nullptr;
}


void DoomEngine::Render()
{
    SDL_SetRenderDrawColor(m_pRender, 0, 0, 0, 0);

    SDL_RenderClear(m_pRender);

    m_Map->RenderAutoMap(m_pRender);

    SDL_RenderPresent(m_pRender);
}