#include "viewer2d.hpp"
#include <algorithm>
#include <cstdint>

static Uint32 pack_rgba(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    return (static_cast<Uint32>(a) << 24)
         | (static_cast<Uint32>(b) << 16)
         | (static_cast<Uint32>(g) << 8)
         | (static_cast<Uint32>(r));
}

Viewer2D::Viewer2D(int width, int height, std::size_t nx, std::size_t ny)
    : width_(width), height_(height), nx_(nx), ny_(ny),
      window_(nullptr), renderer_(nullptr), texture_(nullptr),
      pixels_(nx * ny, 0)
{
    SDL_Init(SDL_INIT_VIDEO);
    window_ = SDL_CreateWindow(
        "Equation de la chaleur - Plaque 2D",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width_, height_,
        SDL_WINDOW_SHOWN
    );

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
    texture_ = SDL_CreateTexture(
        renderer_,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        static_cast<int>(nx_),
        static_cast<int>(ny_)
    );
}

Viewer2D::~Viewer2D() {
    SDL_DestroyTexture(texture_);
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

bool Viewer2D::handle_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            return false;
    }
    return true;
}

void Viewer2D::render(const std::vector<double>& u, double umin, double umax) {
    if (umax <= umin) {
        umax = umin + 1.0;
    }

    for (std::size_t k = 0; k < nx_ * ny_; ++k) {
        double t = (u[k] - umin) / (umax - umin);
        t = std::clamp(t, 0.0, 1.0);

        
        Uint8 r = static_cast<Uint8>(255 * t);
        Uint8 b = static_cast<Uint8>(255 * (1.0 - t));
        pixels_[k] = pack_rgba(r, 0, b, 255);
    }

    SDL_UpdateTexture(texture_, nullptr, pixels_.data(), static_cast<int>(nx_ * sizeof(Uint32)));

    SDL_RenderClear(renderer_);
    SDL_RenderCopy(renderer_, texture_, nullptr, nullptr);
    SDL_RenderPresent(renderer_);
}
