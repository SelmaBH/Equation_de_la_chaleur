#ifndef VIEWER1D_HPP
#define VIEWER1D_HPP

#include <vector>
#include <SDL2/SDL.h>

/**
 * @brief Visualisation SDL de la barre 1D.
 *
 * Cette classe permet d'afficher l'évolution spatiale de la température
 * le long d'une barre unidimensionnelle. La solution numérique u(x,t)
 * est représentée sous forme d'une bande colorée, où la couleur dépend
 * de la température locale.
 *
 */
class Viewer1D {
public:
    /**
     * @brief Construit une fenêtre de visualisation pour la barre 1D.
     *
     * @param width Largeur de la fenêtre en pixels
     * @param height Hauteur de la fenêtre en pixels
     */
    Viewer1D(int width, int height);

    /**
     * @brief Détruit la fenêtre et libère les ressources SDL.
     */
    ~Viewer1D();

    /**
     * @brief Affiche la solution 1D sous forme de bande colorée.
     * @param u Vecteur de température (Kelvin)
     * @param umin Température minimale pour l'échelle
     * @param umax Température maximale pour l'échelle
     */
    void render(const std::vector<double>& u, double umin, double umax);

    /**
     * @brief Gère les événements SDL.
     * @return false si la fenêtre doit être fermée
     */
    bool handle_events();

private:
    int width_, height_;
    SDL_Window* window_;
    SDL_Renderer* renderer_;
};

#endif
