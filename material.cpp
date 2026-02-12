#include "material.hpp"

Material::Material(std::string name, double lambda, double rho, double c)
    : name_(std::move(name)), lambda_(lambda), rho_(rho), c_(c) {}

const std::string& Material::name() const { return name_; }
double Material::lambda() const { return lambda_; }
double Material::rho() const { return rho_; }
double Material::heat_capacity() const { return c_; }

double Material::diffusivity() const {
    return lambda_ / (rho_ * c_);
}

// Valeurs du sujet
namespace materials {

Material copper()       { return Material("cuivre",      389.0, 8940.0,  380.0); }
Material iron()         { return Material("fer",          80.2, 7874.0,  440.0); }
Material glass()        { return Material("verre",         1.2, 2530.0,  840.0); }
Material polystyrene()  { return Material("polystyrene",   0.1, 1040.0, 1200.0); }

}
