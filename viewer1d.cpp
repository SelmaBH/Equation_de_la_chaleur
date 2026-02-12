#include "viewer1d.hpp"
#include <algorithm>

Viewer1D::Viewer1D(int width, int height)
    : width_(width), height_(height),
      window_(nullptr), renderer_(nullptr)
{
    SDL_Init(SDL_INIT_VIDEO);
    window_ = SDL_CreateWindow(
        "Equation de la chaleur - Barre 1D",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width_, height_,
        SDL_WINDOW_SHOWN
    );
    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
}

Viewer1D::~Viewer1D() {
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

bool Viewer1D::handle_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            return false;
    }
    return true;
}

void Viewer1D::render(const std::vector<double>& u, double umin, double umax) {
    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
    SDL_RenderClear(renderer_);

    const int N = static_cast<int>(u.size());

    for (int i = 0; i < N; ++i) {
        double t = (u[i] - umin) / (umax - umin);
        t = std::clamp(t, 0.0, 1.0);

        Uint8 r = static_cast<Uint8>(255 * t);
        Uint8 b = static_cast<Uint8>(255 * (1.0 - t));

        SDL_SetRenderDrawColor(renderer_, r, 0, b, 255);

        int x = i * width_ / N;
        SDL_RenderDrawLine(renderer_, x, 0, x, height_);
    }

    SDL_RenderPresent(renderer_);
}
