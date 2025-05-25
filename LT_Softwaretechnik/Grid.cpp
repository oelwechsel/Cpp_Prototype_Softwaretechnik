#include "Grid.h"



void Grid::HighlightCell(int _cellXMouse, int _cellYMouse, int _cellXPlayer, int _cellYPlayer, Player& _player)
{
    // Setze alle Zellen zurück
    for (int y = 0; y < NUM_ROWS; ++y) {
        for (int x = 0; x < NUM_COLS; ++x) {
            m_Cells[y][x] = false;
        }
    }

    // Deklariere directions Array für die Richtungen
    int directions[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} }; // Links, Rechts, Oben, Unten
    int diagonalDirections[4][2] = { {-1, 1}, {1, 1}, {-1, -1}, {1, -1} }; // Links oben, Rechts oben, Links unten, Rechts unten

    SDL_Color color = { 255, 255, 255, 255 };
    if (!_player.GetIsDead())
    {
        switch (_player.m_Mode) {
        case PlayerMode::E_AttackMode:
            color = { 255, 10, 20, 255 }; // Rote Farbe für Angriffsmodus
            // Markiere die umliegenden Zellen diagonal
            for (const auto& dir : diagonalDirections) {
                int newX = _cellXPlayer + dir[0];
                int newY = _cellYPlayer + dir[1];
                if (newX >= 0 && newX < NUM_COLS && newY >= 0 && newY < NUM_ROWS) {
                    m_Cells[newY][newX] = true;
                }
            }
            break;
        case PlayerMode::E_MoveMode:
            color = { 0, 200, 255, 255 }; // Blaue Farbe für Bewegungsmodus
            // Markiere die umliegenden Zellen horizontal und vertikal
            for (const auto& dir : directions) {
                int newX = _cellXPlayer + dir[0];
                int newY = _cellYPlayer + dir[1];
                if (newX >= 0 && newX < NUM_COLS && newY >= 0 && newY < NUM_ROWS) {
                    m_Cells[newY][newX] = true;
                }
            }
            break;
        case PlayerMode::E_DefenseMode:
            color = { 255, 100, 255, 255 }; // Grüne Farbe für Verteidigungsmodus
            // Markiere nur die Zelle, auf der sich der Spieler befindet
            m_Cells[_cellYPlayer][_cellXPlayer] = true;
            break;
        default:
            break;
        }
    
    
    m_highlightColor = color;

    // Markiere die Zelle unter der Maus
    if (_cellXMouse >= 0 && _cellXMouse < NUM_COLS && _cellYMouse >= 0 && _cellYMouse < NUM_ROWS) {
        m_Cells[_cellYMouse][_cellXMouse] = true;
    }
    }
}


void const Grid::Render(SDL_Renderer* renderer)
{
    if (this->HasComponent<RenderComponent>())
    {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Weiß für nicht gefärbte Zellen
        SDL_Rect cellRect;
        cellRect.w = CELL_SIZE;
        cellRect.h = CELL_SIZE;

        for (int y = 0; y < NUM_ROWS; ++y) {
            for (int x = 0; x < NUM_COLS; ++x) {
                cellRect.x = x * CELL_SIZE;
                cellRect.y = (NUM_ROWS - y - 1) * CELL_SIZE - SCREEN_HEIGHT; // Anpassung für die Position

                if (m_Cells[y][x]) {
                    SDL_SetRenderDrawColor(renderer, m_highlightColor.r, m_highlightColor.g, m_highlightColor.b, m_highlightColor.a); // gefärbte Zellen
                }
                else {
                    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255); // Weiß für nicht gefärbte Zellen
                }

                SDL_RenderDrawRect(renderer, &cellRect);
            }
        }
    }
    else
    {
        std::cout << "Entity: " << this->GetEntityName() << " does not have a RenderComponent. Cannot render." << std::endl;
    }
}

