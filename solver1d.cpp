#include "solver1d.hpp"

Solver1D::Solver1D(const SimParams& params,
                   const Material& mat,
                   const Source1D& source,
                   double u0K)
    : N_(params.Nx),
      dx_(params.L / (params.Nx - 1)),
      dt_(params.tmax / (params.Nt - 1)),
      u0K_(u0K),
      u_(N_, u0K),
      a_(N_, 0.0), b_(N_, 0.0), c_(N_, 0.0), d_(N_, 0.0),
      F_(source),
      mat_(mat)
{
    mu_ = mat_.diffusivity() * dt_ / (dx_ * dx_);
}

const std::vector<double>& Solver1D::solution() const {
    return u_;
}

void Solver1D::step() {
    // Construction du système
    for (std::size_t i = 1; i < N_ - 1; ++i) {
        a_[i] = -mu_;
        b_[i] = 1.0 + 2.0 * mu_;
        c_[i] = -mu_;
        d_[i] = u_[i] + dt_ * F_[i] / (mat_.rho() * mat_.heat_capacity());
    }

    // Condition de Neumann à gauche : u0 = u1
    b_[0] = 1.0;
    c_[0] = -1.0;
    d_[0] = 0.0;

    // Condition de Dirichlet à droite : u = u0K
    a_[N_ - 1] = 0.0;
    b_[N_ - 1] = 1.0;
    d_[N_ - 1] = u0K_;

    solve_tridiagonal();
}

void Solver1D::solve_tridiagonal() {
    // Méthode de Thomas
    for (std::size_t i = 1; i < N_; ++i) {
        const double m = a_[i] / b_[i - 1];
        b_[i] -= m * c_[i - 1];
        d_[i] -= m * d_[i - 1];
    }

    u_[N_ - 1] = d_[N_ - 1] / b_[N_ - 1];

    for (std::size_t i = N_ - 1; i-- > 0;) {
        u_[i] = (d_[i] - c_[i] * u_[i + 1]) / b_[i];
    }
}
