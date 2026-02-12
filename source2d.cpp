#include "source2d.hpp"

Source2D::Source2D(const SimParams& params, double f)
    : Nx_(params.Nx), Ny_(params.Nx)
{
    const double L = params.L;
    dx_ = L / (Nx_ - 1);

    F_.assign(Nx_ * Ny_, 0.0);

    const double val = params.tmax * f * f;

    const double a1 = L / 6.0;
    const double a2 = 2.0 * L / 6.0;
    const double b1 = 4.0 * L / 6.0;
    const double b2 = 5.0 * L / 6.0;

    for (std::size_t j = 0; j < Ny_; ++j) {
        const double y = j * dx_;
        for (std::size_t i = 0; i < Nx_; ++i) {
            const double x = i * dx_;

            const bool square1 = (x >= a1 && x <= a2 && y >= a1 && y <= a2);
            const bool square2 = (x >= b1 && x <= b2 && y >= a1 && y <= a2);
            const bool square3 = (x >= a1 && x <= a2 && y >= b1 && y <= b2);
            const bool square4 = (x >= b1 && x <= b2 && y >= b1 && y <= b2);

            if (square1 || square2 || square3 || square4) {
                F_[idx(i, j)] = val;
            }
        }
    }
}

double Source2D::operator()(std::size_t i, std::size_t j) const {
    return F_[idx(i, j)];
}

double Source2D::operator[](std::size_t k) const {
    return F_[k];
}
