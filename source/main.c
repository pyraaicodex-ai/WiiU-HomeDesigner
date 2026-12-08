#include <SDL2/SDL.h>
#include <whb/proc.h>
#include <vpad/input.h>
#include <stdbool.h>

#define SCREEN_W 854
#define SCREEN_H 480
#define TILE_SIZE 32
#define GRID_W 26
#define GRID_H 13

int grid[GRID_H][GRID_W];
int selectedTile = 2;

float playerX = 400.0f;
float playerY = 200.0f;
float playerSize = 20.0f;

void resetGrid() {
    for (int y = 0; y < GRID_H; y++) {
        for (int x = 0; x < GRID_W; x++) {
            grid[y][x] = 0;
        }
    }
}

bool checkCollision(float nx, float ny) {
    int left   = (int)(nx / TILE_SIZE);
    int right  = (int)((nx + playerSize) / TILE_SIZE);
    int top    = (int)(ny / TILE_SIZE);
    int bottom = (int)((ny + playerSize) / TILE_SIZE);
    if (left < 0 || right >= GRID_W || top < 0 || bottom >= GRID_H) return true;
    if (grid[top][left] == 2 || grid[top][right] == 2 ||
        grid[bottom][left] == 2 || grid[bottom][right] == 2) return true;
    return false;
}

void setTileColor(SDL_Renderer *r, int type) {
    switch (type) {
        case 0: SDL_SetRenderDrawColor(r, 76, 175, 80, 255); break;
        case 1: SDL_SetRenderDrawColor(r, 181, 136, 99, 255); break;
        case 2: SDL_SetRenderDrawColor(r, 90, 90, 100, 255); break;
        case 3: SDL_SetRenderDrawColor(r, 200, 60, 60, 255); break;
        case 4: SDL_SetRenderDrawColor(r, 65, 130, 210, 255); break;
    }
}

int main(int argc, char **argv) {
    WHBProcInit();
    VPADInit();
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("HomeDesigner", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_W, SCREEN_H, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    resetGrid();
    VPADStatus vpad;
    VPADReadError error;
    VPADTouchData tp;

    while (WHBProcIsRunning()) {
        VPADRead(VPAD_CHAN_0, &vpad, 1, &error);

        float dx = vpad.leftStick.x * 3.5f;
        float dy = -vpad.leftStick.y * 3.5f;
        if (vpad.hold & VPAD_BUTTON_LEFT)  dx = -3.0f;
        if (vpad.hold & VPAD_BUTTON_RIGHT) dx =  3.0f;
        if (vpad.hold & VPAD_BUTTON_UP)    dy = -3.0f;
        if (vpad.hold & VPAD_BUTTON_DOWN)  dy =  3.0f;

        if (checkCollision(playerX + dx, playerY)) playerX += dx;
        if (checkCollision(playerX, playerY + dy)) playerY += dy;

        if (vpad.tpNormal.touched) {
            VPADGetTPCalibratedPoint(VPAD_CHAN_0, &tp, &vpad.tpNormal);
            int tx = (tp.x * SCREEN_W) / 1280;
            int ty = (tp.y * SCREEN_H) / 720;

            if (ty < GRID_H * TILE_SIZE) {
                int gx = tx / TILE_SIZE;
                int gy = ty / TILE_SIZE;
                if (gx >= 0 && gx < GRID_W && gy >= 0 && gy < GRID_H) {
                    grid[gy][gx] = selectedTile;
                }
            } else {
                int slot = tx / 140;
                if (slot >= 0 && slot <= 4) selectedTile = slot;
                if (slot == 5) resetGrid();
            }
        }

        SDL_SetRenderDrawColor(renderer, 30, 30, 35, 255);
        SDL_RenderClear(renderer);

        for (int y = 0; y < GRID_H; y++) {
            for (int x = 0; x < GRID_W; x++) {
                SDL_Rect rect = { x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE - 1, TILE_SIZE - 1 };
                setTileColor(renderer, grid[y][x]);
                SDL_RenderFillRect(renderer, &rect);
            }
        }

        SDL_Rect pRect = { (int)playerX, (int)playerY, (int)playerSize, (int)playerSize };
        SDL_SetRenderDrawColor(renderer, 255, 220, 50, 255);
        SDL_RenderFillRect(renderer, &pRect);

        for (int i = 0; i < 6; i++) {
            SDL_Rect btn = { i * 140 + 5, GRID_H * TILE_SIZE + 8, 130, 48 };
            if (i < 5) setTileColor(renderer, i);
            else SDL_SetRenderDrawColor(renderer, 220, 50, 50, 255);
            SDL_RenderFillRect(renderer, &btn);

            if (i == selectedTile) {
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                SDL_RenderDrawRect(renderer, &btn);
            }
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    VPADShutdown();
    WHBProcShutdown();
    return 0;
}
