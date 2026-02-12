#include "source1d.hpp"

Source1D::Source1D(const SimParams& params, double f)
{
    const std::size_t N = params.Nx;
    const double L = params.L;
    const double dx = L / (N - 1);

    F_.assign(N, 0.0);

    // Valeurs exactes imposées par l'énoncé
    const double val1 = params.tmax * f * f;
    const double val2 = 0.75 * params.tmax * f * f;

    for (std::size_t i = 0; i < N; ++i) {
        const double x = i * dx;

        if (x >= L / 10.0 && x <= 2.0 * L / 10.0) {
            F_[i] = val1;
        } else if (x >= 5.0 * L / 10.0 && x <= 6.0 * L / 10.0) {
            F_[i] = val2;
        }
    }
}

double Source1D::operator[](std::size_t i) const {
    return F_[i];
}

std::size_t Source1D::size() const {
    return F_.size();
}
