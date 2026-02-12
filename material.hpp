#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include <string>

/**
 * @brief Propriétés thermiques d'un matériau.
 *
 * Cette classe regroupe les paramètres physiques nécessaires
 * à la résolution de l’équation de la chaleur dans un milieu homogène.
 *
 * Unités (SI) :
 * - lambda : W/(m.K)
 * - rho    : kg/m^3
 * - c      : J/(kg.K)
 */
class Material {
public:
    Material() = default;
    /**
    * @brief Construit un matériau à partir de ses propriétés physiques.
    */
    Material(std::string name, double lambda, double rho, double c);

    const std::string& name() const;
    double lambda() const;
    double rho() const;
    double heat_capacity() const;

    /**
     * @brief Diffusivité thermique α = λ/(ρc) en m^2/s.
     */
    double diffusivity() const;

private:
    std::string name_;
    double lambda_ = 0.0;
    double rho_ = 0.0;
    double c_ = 0.0;
};

/**
 * @brief Matériaux prédéfinis utilisés pour les simulations.
 */
namespace materials {
    Material copper();
    Material iron();
    Material glass();
    Material polystyrene();
}

#endif
