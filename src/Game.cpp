#include "Game.h"
#include "Resources.h"
#include "InputManager.h"
#include <stdexcept>
#include <cstdlib>
#include <ctime>

Game* Game::instance = nullptr;

Game& Game::GetInstance()
{
    if (instance == nullptr)
        instance = new Game("Erick Taira - 222011525", 1200, 900);
    return *instance;
}

Game::Game(std::string title, int width, int height)
    : frameStart(0), dt(0.0f), storedState(nullptr), window(nullptr), renderer(nullptr)
{
    if (instance)
        throw std::logic_error("Game ja foi instanciado.");
    instance = this;
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    try {
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0)
            throw std::runtime_error(SDL_GetError());

        const int imageFlags = IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_TIF;
        if ((IMG_Init(imageFlags) & imageFlags) != imageFlags)
            throw std::runtime_error(IMG_GetError());

        const int mixFlags = MIX_INIT_OGG | MIX_INIT_MP3;
        if ((Mix_Init(mixFlags) & mixFlags) != mixFlags)
            throw std::runtime_error(Mix_GetError());

        if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) != 0)
            throw std::runtime_error(Mix_GetError());
        Mix_AllocateChannels(32);

        if (TTF_Init() != 0)
            throw std::runtime_error(TTF_GetError());

        window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED,
                                  SDL_WINDOWPOS_CENTERED, width, height, 0);
        if (!window)
            throw std::runtime_error(SDL_GetError());

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        // Permite executar tambem sem aceleracao grafica (inclusive nos testes).
        if (!renderer)
            renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);

        if (!renderer)
            throw std::runtime_error(SDL_GetError());

        frameStart = SDL_GetTicks();
    } catch (...) {
        if (storedState != nullptr) {
            delete storedState;
            storedState = nullptr;
        }
        while (!stateStack.empty()) {
            stateStack.pop();
        }
        Resources::ClearSounds();
        Resources::ClearMusics();
        Resources::ClearImages();
        Resources::ClearFonts();
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        if (TTF_WasInit()) TTF_Quit();
        Mix_CloseAudio();
        Mix_Quit();
        IMG_Quit();
        SDL_Quit();
        instance = nullptr;
        throw;
    }
}

Game::~Game()
{
    if (storedState != nullptr) {
        delete storedState;
        storedState = nullptr;
    }
    while (!stateStack.empty()) {
        stateStack.pop();
    }
    Resources::ClearSounds();
    Resources::ClearMusics();
    Resources::ClearImages();
    Resources::ClearFonts();
    Mix_CloseAudio();
    Mix_Quit();
    if (TTF_WasInit()) TTF_Quit();
    IMG_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    instance = nullptr;
}

State& Game::GetCurrentState()
{
    return *stateStack.top();
}

SDL_Renderer* Game::GetRenderer()
{
    return renderer;
}

void Game::Push(State* state)
{
    if (storedState != nullptr) {
        delete storedState;
    }
    storedState = state;
}

void Game::Run()
{
    if (storedState == nullptr) {
        return;
    }

    stateStack.emplace(storedState);
    storedState = nullptr;
    stateStack.top()->Start();
    frameStart = SDL_GetTicks();

    while (!stateStack.empty() && !stateStack.top()->QuitRequested()) {
        if (stateStack.top()->PopRequested()) {
            stateStack.pop();
            Resources::ClearImages();
            Resources::ClearMusics();
            Resources::ClearSounds();
            Resources::ClearFonts();
            if (!stateStack.empty()) {
                stateStack.top()->Resume();
            }
        }

        if (storedState != nullptr) {
            if (!stateStack.empty()) {
                stateStack.top()->Pause();
            }
            stateStack.emplace(storedState);
            storedState = nullptr;
            stateStack.top()->Start();
        }

        if (stateStack.empty()) {
            break;
        }

        CalculateDeltaTime();
        InputManager::GetInstance().Update();
        stateStack.top()->Update(dt);
        SDL_RenderClear(renderer);
        stateStack.top()->Render();
        SDL_RenderPresent(renderer);
        SDL_Delay(33);
    }

    if (storedState != nullptr) {
        delete storedState;
        storedState = nullptr;
    }
    while (!stateStack.empty()) {
        stateStack.pop();
    }

    Resources::ClearImages();
    Resources::ClearMusics();
    Resources::ClearSounds();
    Resources::ClearFonts();
}

void Game::CalculateDeltaTime()
{
    const Uint32 now = SDL_GetTicks();
    // A subtracao sem sinal tambem trata a volta do contador SDL_GetTicks.
    dt = static_cast<float>(now - frameStart) / 1000.0f;
    frameStart = now;
}

float Game::GetDeltaTime() const
{
    return dt;
}
