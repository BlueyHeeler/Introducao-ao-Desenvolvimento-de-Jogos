#ifndef TEXT_H
#define TEXT_H

#pragma once
#define INCLUDE_SDL
#define INCLUDE_SDL_TTF
#include "SDL_include.h"
#include <memory>
#include <string>
#include "Component.h"
#include "Timer.h"

class Text : public Component {
public:
    enum TextStyle { SOLID, SHADED, BLENDED };

    Text(GameObject& associated,
         std::string fontFile,
         int fontSize,
         TextStyle style,
         std::string text,
         SDL_Color color,
         float blinkPeriod = 0.0f);
    ~Text() override;

    void Update(float dt) override;
    void Render() override;
    bool Is(std::string type) override;

    void SetText(std::string text);
    void SetColor(SDL_Color color);
    void SetStyle(TextStyle style);
    void SetFontFile(std::string fontFile);
    void SetFontSize(int fontSize);

private:
    void RemakeTexture();

    std::shared_ptr<TTF_Font> font;
    SDL_Texture* texture;

    std::string text;
    TextStyle style;
    std::string fontFile;
    int fontSize;
    SDL_Color color;

    Timer blinkTimer;
    float blinkPeriod;
    bool visible;
};

#endif // TEXT_H
