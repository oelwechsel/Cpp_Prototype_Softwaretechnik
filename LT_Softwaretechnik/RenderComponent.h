#pragma once
#include "Component.h"
#include "SDL.h"

class RenderComponent : public Component
{
private:
    SDL_Renderer* m_Renderer;
    void DrawCirclePoints(int centerX, int centerY, int x, int y, Uint8 r, Uint8 g, Uint8 b, Uint8 a);

public:
    RenderComponent(SDL_Renderer* renderer);
    ~RenderComponent() {}
    void RenderLine(int startX, int startY, int endX, int endY, Uint8 r, Uint8 g, Uint8 b, Uint8 a);
    void RenderRect(int centerX, int centerY, int width, int height, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool filled = false);
    void RenderCircle(int centerX, int centerY, int radius, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool filled = false);
};
