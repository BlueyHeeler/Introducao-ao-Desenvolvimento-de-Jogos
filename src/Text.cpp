#include "Text.h"
#include "GameObject.h"
#include "Game.h"
#include "Camera.h"
#include "Resources.h"

Text::Text(GameObject& associated,
           std::string fontFile,
           int fontSize,
           TextStyle style,
           std::string text,
           SDL_Color color,
           float blinkPeriod)
    : Component(associated),
      font(nullptr),
      texture(nullptr),
      text(text),
      style(style),
      fontFile(fontFile),
      fontSize(fontSize),
      color(color),
      blinkPeriod(blinkPeriod),
      visible(true) {
    RemakeTexture();
}

Text::~Text() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void Text::Update(float dt) {
    if (blinkPeriod > 0.0f) {
        blinkTimer.Update(dt);
        if (blinkTimer.Get() >= blinkPeriod) {
            visible = !visible;
            blinkTimer.Restart();
        }
    }
}

void Text::Render() {
    if (texture != nullptr && visible) {
        SDL_Rect clipRect;
        clipRect.x = 0;
        clipRect.y = 0;
        clipRect.w = static_cast<int>(associated.box.w);
        clipRect.h = static_cast<int>(associated.box.h);

        SDL_Rect dstRect;
        dstRect.x = static_cast<int>(associated.box.x - Camera::pos.x);
        dstRect.y = static_cast<int>(associated.box.y - Camera::pos.y);
        dstRect.w = clipRect.w;
        dstRect.h = clipRect.h;

        SDL_RenderCopyEx(Game::GetInstance().GetRenderer(),
                         texture,
                         &clipRect,
                         &dstRect,
                         associated.angleDeg,
                         nullptr,
                         SDL_FLIP_NONE);
    }
}

bool Text::Is(std::string type) {
    return type == "Text";
}

void Text::SetText(std::string text) {
    this->text = text;
    RemakeTexture();
}

void Text::SetColor(SDL_Color color) {
    this->color = color;
    RemakeTexture();
}

void Text::SetStyle(TextStyle style) {
    this->style = style;
    RemakeTexture();
}

void Text::SetFontFile(std::string fontFile) {
    this->fontFile = fontFile;
    RemakeTexture();
}

void Text::SetFontSize(int fontSize) {
    this->fontSize = fontSize;
    RemakeTexture();
}

void Text::RemakeTexture() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    font = Resources::GetFont(fontFile, fontSize);
    if (!font || text.empty()) {
        return;
    }

    SDL_Surface* surface = nullptr;
    switch (style) {
        case SOLID:
            surface = TTF_RenderText_Solid(font.get(), text.c_str(), color);
            break;
        case SHADED: {
            SDL_Color bg = {0, 0, 0, 255};
            surface = TTF_RenderText_Shaded(font.get(), text.c_str(), color, bg);
            break;
        }
        case BLENDED:
            surface = TTF_RenderText_Blended(font.get(), text.c_str(), color);
            break;
    }

    if (surface == nullptr) {
        return;
    }

    texture = SDL_CreateTextureFromSurface(Game::GetInstance().GetRenderer(), surface);
    SDL_FreeSurface(surface);

    if (texture != nullptr) {
        int w = 0, h = 0;
        SDL_QueryTexture(texture, nullptr, nullptr, &w, &h);
        associated.box.w = static_cast<float>(w);
        associated.box.h = static_cast<float>(h);
    }
}
