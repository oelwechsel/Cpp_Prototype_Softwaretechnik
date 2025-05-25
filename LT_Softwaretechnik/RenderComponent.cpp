#include "RenderComponent.h"

RenderComponent::RenderComponent(SDL_Renderer* renderer)
    : m_Renderer(renderer) {}

void RenderComponent::DrawCirclePoints(int centerX, int centerY, int x, int y, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    RenderLine(centerX - x, centerY - y, centerX + x, centerY - y, r, g, b, a);
    RenderLine(centerX - x, centerY + y, centerX + x, centerY + y, r, g, b, a);
    RenderLine(centerX - y, centerY - x, centerX + y, centerY - x, r, g, b, a);
    RenderLine(centerX - y, centerY + x, centerX + y, centerY + x, r, g, b, a);
}

void RenderComponent::RenderLine(int startX, int startY, int endX, int endY, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    SDL_SetRenderDrawColor(m_Renderer, r, g, b, a);
    SDL_RenderDrawLine(m_Renderer, startX, startY, endX, endY);
}

void RenderComponent::RenderRect(int centerX, int centerY, int width, int height, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool filled)
{
    int x = centerX - width / 2;
    int y = centerY - height / 2;
    SDL_Rect rect = { x, y, width, height };
    SDL_SetRenderDrawColor(m_Renderer, r, g, b, a);
    if (filled)
        SDL_RenderFillRect(m_Renderer, &rect);
    else
        SDL_RenderDrawRect(m_Renderer, &rect);
}

void RenderComponent::RenderCircle(int centerX, int centerY, int radius, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool filled)
{
    int x = centerX - radius;
    int y = centerY - radius;
    SDL_SetRenderDrawColor(m_Renderer, r, g, b, a);
    int d = (5 - radius * 4) / 4;
    int posX = 0;
    int posY = radius;

    do {
        if (filled) {
            RenderLine(centerX - posX, centerY + posY, centerX + posX, centerY + posY, r, g, b, a);
            RenderLine(centerX - posX, centerY - posY, centerX + posX, centerY - posY, r, g, b, a);
            RenderLine(centerX - posY, centerY + posX, centerX + posY, centerY + posX, r, g, b, a);
            RenderLine(centerX - posY, centerY - posX, centerX + posY, centerY - posX, r, g, b, a);
        }
        else {
            DrawCirclePoints(centerX, centerY, posX, posY, r, g, b, a);
            DrawCirclePoints(centerX, centerY, posY, posX, r, g, b, a);
        }
        if (d < 0) {
            d += 2 * posX + 1;
        }
        else {
            d += 2 * (posX - posY) + 1;
            posY--;
        }
        posX++;
    } while (posX <= posY);
}
