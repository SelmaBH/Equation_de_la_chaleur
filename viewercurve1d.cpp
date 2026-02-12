#include "viewercurve1d.hpp"
#include <algorithm>



ViewerCurve1D::ViewerCurve1D(int width, int height)
    : width_(width), height_(height)
{
    SDL_Init(SDL_INIT_VIDEO);
    window_ = SDL_CreateWindow(
        "Evolution de la temperature u(x,t)",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width_, height_,
        SDL_WINDOW_SHOWN
    );
    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
}

ViewerCurve1D::~ViewerCurve1D() {
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

bool ViewerCurve1D::handle_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            return false;
    }
    return true;
}

void ViewerCurve1D::render(const std::vector<double>& u,
                           double umin, double umax)
{
    // =========================
    // Nettoyage de la fenêtre
    // =========================
    SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
    SDL_RenderClear(renderer_);

    const int N = static_cast<int>(u.size());

    // =========================
    // Graduations axe Y
    // =========================
    const int n_graduations = 5;

    SDL_SetRenderDrawColor(renderer_, 180, 180, 180, 255); // gris clair

    for (int k = 0; k <= n_graduations; ++k) {
        double alpha = static_cast<double>(k) / n_graduations;

        int y = height_ - static_cast<int>(alpha * height_);

        // Ligne horizontale (graduation)
        SDL_RenderDrawLine(renderer_, 0, y, width_, y);

        // Petit trait sur l’axe vertical gauche
        SDL_RenderDrawLine(renderer_, 0, y, 10, y);
    }

    // =========================
    // Courbe u(x)
    // =========================
    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);

    for (int i = 0; i < N - 1; ++i) {
        double t1 = (u[i]   - umin) / (umax - umin);
        double t2 = (u[i+1] - umin) / (umax - umin);

        int x1 =  i      * width_  / (N - 1);
        int x2 = (i + 1) * width_  / (N - 1);

        int y1 = height_ - static_cast<int>(t1 * height_);
        int y2 = height_ - static_cast<int>(t2 * height_);

        SDL_RenderDrawLine(renderer_, x1, y1, x2, y2);
    }

    SDL_RenderPresent(renderer_);
}

