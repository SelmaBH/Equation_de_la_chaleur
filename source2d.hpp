#ifndef SOURCE2D_HPP
#define SOURCE2D_HPP

#include <vector>
#include <cstddef>
#include "constants.hpp"

/**
 * @brief Source de chaleur 2D pour la plaque.
 *
 * F(x,y) = tmax * f^2 sur 4 carrés :
 * [L/6,2L/6]x[L/6,2L/6],
 * [4L/6,5L/6]x[L/6,2L/6],
 * [L/6,2L/6]x[4L/6,5L/6],
 * [4L/6,5L/6]x[4L/6,5L/6],
 * et 0 ailleurs.
 */
class Source2D {
public:
    /**
     * @brief Construit la source de chaleur discrète sur la plaque 2D.
     *
     * @param params Paramètres de simulation
     * @param f Paramètre de source (voir énoncé)
     */
    Source2D(const SimParams& params, double f);

    /**
     * @brief Accès à la source de chaleur au point (i,j).
     */
    double operator()(std::size_t i, std::size_t j) const;

    /// Accès linéarisé F[k]
    double operator[](std::size_t k) const;

    std::size_t nx() const { return Nx_; }
    std::size_t ny() const { return Ny_; }

private:
    std::size_t Nx_, Ny_;
    double dx_;
    std::vector<double> F_; // linéarisé : k = i + Nx*j

    /**
     * @brief Conversion d’un indice 2D en indice linéaire.
     */
    std::size_t idx(std::size_t i, std::size_t j) const {
        return i + Nx_ * j;
    }
};

#endif
