#ifndef SOLVER2D_HPP
#define SOLVER2D_HPP

#include <vector>
#include "constants.hpp"
#include "material.hpp"
#include "source2d.hpp"

/**
 * @brief Solveur numérique implicite de l’équation de la chaleur en 2D.
 *
 * Cette classe résout l’équation de la chaleur sur une plaque carrée
 * bidimensionnelle à l’aide d’un schéma aux différences finies implicite.
 * La discrétisation est réalisée en espace (x, y) et en temps.
 *
 * Le schéma implicite conduit à un grand système linéaire creux,
 * qui est résolu de manière itérative à l’aide de la méthode de Gauss-Seidel.
 *
 * Les conditions aux bords de Dirichlet et de Neumann sont prises en compte,
 * ainsi qu’une source de chaleur interne dépendant de la position.
 */
class Solver2D {
public:
    /**
     * @brief Construit le solveur 2D.
     *
     * @param params Paramètres de discrétisation spatiale et temporelle
     * @param mat Matériau thermique de la plaque
     * @param source Source de chaleur bidimensionnelle
     * @param u0K Température initiale uniforme (en Kelvin)
     */
    Solver2D(const SimParams& params,
             const Material& mat,
             const Source2D& source,
             double u0K);

    /**
     * @brief Effectue un pas de temps du schéma implicite.
     *
     * Cette méthode met à jour la température sur l’ensemble de la plaque
     * en résolvant le système linéaire implicite par itérations de Gauss-Seidel.
     */
    void step();

    /**
     * @brief Accès à la solution courante.
     *
     * @return Vecteur contenant la température discrétisée sur la plaque,
     * stockée sous forme linéarisée (ordre ligne par ligne).
     */
    const std::vector<double>& solution() const;

    /// @brief Nombre de points de discrétisation selon x
    std::size_t nx() const { return Nx_; }
    /// @brief Nombre de points de discrétisation selon y
    std::size_t ny() const { return Ny_; }

private:
    std::size_t Nx_, Ny_;
    double dx_, dt_, mu_;
    double u0K_;

    std::vector<double> u_;     // u^{n+1}
    std::vector<double> uold_;  // u^n

    const Source2D& F_;
    const Material& mat_;

    /**
     * @brief Convertit un indice 2D (i,j) en indice linéaire.
     */
    std::size_t idx(std::size_t i, std::size_t j) const {
        return i + Nx_ * j;
    }
};

#endif
