#include "Resources.h"
#include "Game.h"
#include <iostream>

std::unordered_map<std::string, std::shared_ptr<SDL_Texture>> Resources::imageTable;
std::unordered_map<std::string, std::shared_ptr<Mix_Music>> Resources::musicTable;
std::unordered_map<std::string, std::shared_ptr<Mix_Chunk>> Resources::soundTable;
std::unordered_map<std::string, std::shared_ptr<TTF_Font>> Resources::fontTable;

std::shared_ptr<SDL_Texture> Resources::GetImage(std::string file)
{
    const auto found = imageTable.find(file);
    if (found != imageTable.end())
        return found->second;

    SDL_Texture* rawImage = IMG_LoadTexture(Game::GetInstance().GetRenderer(), file.c_str());
    if (!rawImage)
    {
        std::cerr << "Erro ao carregar imagem " << file << ": " << IMG_GetError() << '\n';
        return nullptr;
    }

    std::shared_ptr<SDL_Texture> image(rawImage, [](SDL_Texture* ptr) {
        SDL_DestroyTexture(ptr);
    });
    imageTable.emplace(file, image);
    return image;
}

std::shared_ptr<Mix_Music> Resources::GetMusic(std::string file)
{
    const auto found = musicTable.find(file);
    if (found != musicTable.end())
        return found->second;

    Mix_Music* rawMusic = Mix_LoadMUS(file.c_str());
    if (!rawMusic)
    {
        std::cerr << "Erro ao carregar musica " << file << ": " << Mix_GetError() << '\n';
        return nullptr;
    }

    std::shared_ptr<Mix_Music> music(rawMusic, [](Mix_Music* ptr) {
        Mix_FreeMusic(ptr);
    });
    musicTable.emplace(file, music);
    return music;
}

std::shared_ptr<Mix_Chunk> Resources::GetSound(std::string file)
{
    const auto found = soundTable.find(file);
    if (found != soundTable.end())
        return found->second;

    Mix_Chunk* rawSound = Mix_LoadWAV(file.c_str());
    if (!rawSound)
    {
        std::cerr << "Erro ao carregar som " << file << ": " << Mix_GetError() << '\n';
        return nullptr;
    }

    std::shared_ptr<Mix_Chunk> sound(rawSound, [](Mix_Chunk* ptr) {
        Mix_FreeChunk(ptr);
    });
    soundTable.emplace(file, sound);
    return sound;
}

std::shared_ptr<TTF_Font> Resources::GetFont(std::string file, int size)
{
    const std::string key = file + std::to_string(size);
    const auto found = fontTable.find(key);
    if (found != fontTable.end())
        return found->second;

    TTF_Font* rawFont = TTF_OpenFont(file.c_str(), size);
    if (!rawFont)
    {
        std::cerr << "Erro ao carregar fonte " << file << ": " << TTF_GetError() << '\n';
        return nullptr;
    }

    std::shared_ptr<TTF_Font> font(rawFont, [](TTF_Font* ptr) {
        TTF_CloseFont(ptr);
    });
    fontTable.emplace(key, font);
    return font;
}

void Resources::ClearImages()
{
    for (auto it = imageTable.begin(); it != imageTable.end(); )
    {
        if (it->second.unique())
            it = imageTable.erase(it);
        else
            ++it;
    }
}

void Resources::ClearMusics()
{
    for (auto it = musicTable.begin(); it != musicTable.end(); )
    {
        if (it->second.unique())
            it = musicTable.erase(it);
        else
            ++it;
    }
}

void Resources::ClearSounds()
{
    for (auto it = soundTable.begin(); it != soundTable.end(); )
    {
        if (it->second.unique())
            it = soundTable.erase(it);
        else
            ++it;
    }
}

void Resources::ClearFonts()
{
    for (auto it = fontTable.begin(); it != fontTable.end(); )
    {
        if (it->second.unique())
            it = fontTable.erase(it);
        else
            ++it;
    }
}
