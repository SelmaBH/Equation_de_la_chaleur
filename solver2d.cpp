#include "solver2d.hpp"
#include <cmath>

Solver2D::Solver2D(const SimParams& params,
                   const Material& mat,
                   const Source2D& source,
                   double u0K)
    : Nx_(params.Nx), Ny_(params.Nx),
      u0K_(u0K),
      u_(Nx_ * Ny_, u0K),
      uold_(Nx_ * Ny_, u0K),
      F_(source),
      mat_(mat)
{
    dx_ = params.L / (Nx_ - 1);
    dt_ = params.tmax / (params.Nt - 1);
    mu_ = mat_.diffusivity() * dt_ / (dx_ * dx_);
}

const std::vector<double>& Solver2D::solution() const {
    return u_;
}

void Solver2D::step() {
    // Sauvegarde de l'ancien état
    uold_ = u_;

    const double inv_rc = 1.0 / (mat_.rho() * mat_.heat_capacity());

    // Quelques itérations de Gauss-Seidel
    const int iterations = 50;

    for (int it = 0; it < iterations; ++it) {
        for (std::size_t j = 0; j < Ny_; ++j) {
            for (std::size_t i = 0; i < Nx_; ++i) {

                // --- Conditions aux bords ---
                if (i == 0) { // Neumann x=0
                    u_[idx(i,j)] = u_[idx(i+1,j)];
                    continue;
                }
                if (j == 0) { // Neumann y=0
                    u_[idx(i,j)] = u_[idx(i,j+1)];
                    continue;
                }
                if (i == Nx_-1 || j == Ny_-1) { // Dirichlet
                    u_[idx(i,j)] = u0K_;
                    continue;
                }

                // --- Point intérieur ---
                const std::size_t k = idx(i,j);

                const double rhs =
                    uold_[k]
                    + dt_ * F_[k] * inv_rc;

                u_[k] =
                    (rhs
                     + mu_ * ( u_[idx(i+1,j)] + u_[idx(i-1,j)]
                             + u_[idx(i,j+1)] + u_[idx(i,j-1)] )
                    ) / (1.0 + 4.0 * mu_);
            }
        }
    }
}
