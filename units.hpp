#ifndef UNITS_HPP
#define UNITS_HPP

/**
 * @brief Convertit Celsius vers Kelvin.
 */
inline double celsius_to_kelvin(double c) {
    return c + 273.15;
}

/**
 * @brief Convertit Kelvin vers Celsius.
 */
inline double kelvin_to_celsius(double k) {
    return k - 273.15;
}

#endif
