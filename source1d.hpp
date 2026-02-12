#ifndef SOURCE1D_HPP
#define SOURCE1D_HPP

#include <vector>
#include <cstddef>
#include "constants.hpp"

/**
 * @brief Source de chaleur 1D pour la barre.
 *
 * Implémente la fonction F(x) définie dans l'énoncé :
 *  - F = tmax * f^2 sur [L/10, 2L/10]
 *  - F = 3/4 * tmax * f^2 sur [5L/10, 6L/10]
 *  - F = 0 ailleurs
 */
class Source1D {
public:
    /**
     * @brief Construit la source discrète sur le maillage 1D.
     * @param params Paramètres de simulation
     * @param f Paramètre de source 
     */
    Source1D(const SimParams& params, double f);

    /**
     * @brief Accès à la valeur discrète de la source.
     *
     * @return Valeur de la source de chaleur (en K/s)
     */
    double operator[](std::size_t i) const;

    /**
     * @brief Nombre de points de discrétisation de la source.
     */
    std::size_t size() const;

private:
    std::vector<double> F_;
};

#endif
