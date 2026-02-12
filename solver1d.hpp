#ifndef SOLVER1D_HPP
#define SOLVER1D_HPP

#include <vector>
#include "constants.hpp"
#include "material.hpp"
#include "source1d.hpp"

/**
 * @brief Solveur numérique implicite de l’équation de la chaleur en 1D.
 *
 * Cette classe résout l’équation de la chaleur sur une barre unidimensionnelle
 * à l’aide d’un schéma aux différences finies implicite. La discrétisation est
 * réalisée en espace et en temps à partir des paramètres de simulation.
 *
 * Le problème prend en compte :
 * - une condition initiale uniforme,
 * - des conditions aux bords de Dirichlet et de Neumann,
 * - une source de chaleur interne dépendant de la position.
 *
 * Le schéma implicite conduit à la résolution d’un système linéaire
 * tridiagonal à chaque pas de temps, résolu ici par la méthode de Thomas.
 */

class Solver1D {
public:
    /**
     * @brief Construit le solveur 1D.
     *
     * @param params Paramètres de discrétisation spatiale et temporelle
     * @param mat Matériau thermique de la barre
     * @param source Source de chaleur interne
     * @param u0K Température initiale uniforme (en Kelvin)
     */
    Solver1D(const SimParams& params,
             const Material& mat,
             const Source1D& source,
             double u0K);

    /**
     * @brief Effectue un pas de temps du schéma implicite.
     *
     * Cette méthode assemble le système linéaire issu de la discrétisation
     * implicite de l’équation de la chaleur et calcule la température au pas
     * de temps suivant.
     */
    void step();

    /**
     * @brief Accès à la solution courante.
     *
     * @return Vecteur des températures discrétisées le long de la barre (en Kelvin)
     */
    const std::vector<double>& solution() const;

private:
    std::size_t N_;
    double dx_, dt_, mu_;
    double u0K_;

    std::vector<double> u_;
    std::vector<double> a_, b_, c_, d_;

    const Source1D& F_;
    const Material& mat_;

    /**
     * @brief Résolution du système linéaire tridiagonal.
     *
     * Cette méthode implémente l’algorithme de Thomas pour résoudre
     * efficacement le système issu du schéma implicite.
     */
    void solve_tridiagonal();
};

#endif
