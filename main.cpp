/**
 * @mainpage Equation de la chaleur – Projet PRAP
 *
 * @section intro Introduction
 *
 * Ce projet consiste à simuler numériquement l'équation de la chaleur
 * en une dimension (barre) et en deux dimensions (plaque).
 * Le problème est résolu à l'aide d'un schéma aux différences finies implicite.
 *
 * @section model Modele physique
 *
 * L'équation de la chaleur considérée est :
 * \f[
 * \frac{\partial u}{\partial t}
 * = \frac{\lambda}{\rho c} \Delta u + \frac{F}{\rho c}
 * \f]
 * où u représente la température (en Kelvin), \lambda la conductivité
 * thermique, \rho la masse volumique et c la capacité thermique.
 *
 * @section numerique Methode numerique
 *
 * La discrétisation est réalisée en espace et en temps avec un schéma
 * implicite, garantissant la stabilité numérique. Les conditions aux bords
 * de Dirichlet et de Neumann sont prises en compte.
 *
 * @section structure Organisation du code
 *
 * Le code est structuré autour de plusieurs classes :
 * - Solver1D et Solver2D : résolution numérique
 * - Source1D et Source2D : définition des sources de chaleur
 * - Material : propriétés thermiques des matériaux
 * - Viewer1D et Viewer2D : visualisation SDL des résultats
 *
 * @section visualisation Visualisation
 *
 * Les résultats sont visualisés sous forme d'animations SDL montrant
 * l'évolution temporelle de la température dans la barre et la plaque.
 */


#include <iostream>
#include <string>

#include "constants.hpp"
#include "units.hpp"
#include "material.hpp"

#include "source1d.hpp"
#include "solver1d.hpp"
#include "viewer1d.hpp"
#include "viewercurve1d.hpp"


#include "source2d.hpp"
#include "solver2d.hpp"
#include "viewer2d.hpp"



// ==================================================
// Choix du matériau
// ==================================================
Material choose_material() {
    std::cout << "Choisissez le materiau :\n";
    std::cout << "  1 - Cuivre\n";
    std::cout << "  2 - Fer\n";
    std::cout << "  3 - Verre\n";
    std::cout << "  4 - Polystyrene\n";
    std::cout << "> ";

    int choice;
    std::cin >> choice;

    switch (choice) {
        case 1: return materials::copper();
        case 2: return materials::iron();
        case 3: return materials::glass();
        case 4: return materials::polystyrene();
        default:
            std::cerr << "Choix invalide. Arret du programme.\n";
            std::exit(EXIT_FAILURE);
    }
}


int main() {
    // =========================
    // Paramètres généraux
    // =========================
    SimParams p;
    Material m = choose_material();

    const double u0K = celsius_to_kelvin(p.u0_celsius);
    const double f   = p.f;

    std::cout << "\n=============================\n";
    std::cout << " Equation de la chaleur\n";
    std::cout << " Materiau : " << m.name() << "\n";
    std::cout << "=============================\n\n";

 // =====================================================
    // BARRE 1D — Simulation temporelle
    // =====================================================
    std::vector<double> u_final;

    {
        std::cout << "=== Simulation : Barre 1D ===\n";

        Source1D source1d(p, f);
        Solver1D solver1d(p, m, source1d, u0K);
        Viewer1D viewer1d(1000, 200);

        const int frames = 100;
        const int visual_repeats = 5;
        bool running = true;

        // Pré-chauffage
        for (int k = 0; k < 10; ++k)
            solver1d.step();

        for (int frame = 0; frame < frames && running; ++frame) {
            solver1d.step();

            for (int v = 0; v < visual_repeats && running; ++v) {
                running = viewer1d.handle_events();
                viewer1d.render(solver1d.solution(), u0K, u0K + 0.02);
                SDL_Delay(60);
            }
        }

        while (running) {
            running = viewer1d.handle_events();
            SDL_Delay(60);
        }

        // Sauvegarde de la solution finale
        u_final = solver1d.solution();
    }

    // =====================================================
    // BARRE 1D — Courbe finale u(x)
    // =====================================================
    {
        std::cout << "Affichage de la courbe finale u(x)\n";

        ViewerCurve1D curve1d(800, 400);
        bool running = true;

        double umin = u0K;
        double umax = u0K;

        for (double val : u_final) {
            umin = std::min(umin, val);
            umax = std::max(umax, val);
        }

        umax += 0.01; // marge visuelle

        while (running) {
            running = curve1d.handle_events();
            curve1d.render(u_final, umin, umax);
            SDL_Delay(60);
        }
    }



    // =====================================================
    // PLAQUE 2D
    // =====================================================
    {
        std::cout << "\n=== Simulation : Plaque 2D ===\n";

        Source2D source2d(p, f);
        Solver2D solver2d(p, m, source2d, u0K);
        Viewer2D viewer2d(800, 800, solver2d.nx(), solver2d.ny());

        const int frames = 100;
        const int visual_repeats = 6;
        bool running = true;

        // Pré-chauffage visuel
        for (int k = 0; k < 10; ++k)
            solver2d.step();

        for (int frame = 0; frame < frames && running; ++frame) {
            solver2d.step();

            for (int v = 0; v < visual_repeats && running; ++v) {
                running = viewer2d.handle_events();
                viewer2d.render(solver2d.solution(), u0K, u0K + 0.05);
                SDL_Delay(80);
            }
        }

        while (running) {
            running = viewer2d.handle_events();
            SDL_Delay(80);
        }
    }

    std::cout << "\nSimulation terminee.\n";
    return 0;
}
