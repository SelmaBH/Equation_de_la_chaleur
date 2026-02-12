#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <cstddef>

/**
 * @brief Paramètres numériques (maillage, domaine, etc.).
 */
struct SimParams {
    double L = 1.0;          ///< Longueur (m)
    double tmax = 16.0;      ///< Temps max (s)
    std::size_t Nx = 1001;   ///< Points en espace
    std::size_t Nt = 1001;   ///< Points en temps
    double u0_celsius = 13.0;///< Temp initiale (°C)
    double f = 80.0; ///< Intensité source (°C) 
};

#endif
