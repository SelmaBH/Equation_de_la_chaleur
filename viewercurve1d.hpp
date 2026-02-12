#ifndef VIEWERCURVE1D_HPP
#define VIEWERCURVE1D_HPP

#include <vector>
#include <SDL2/SDL.h>

/**
 * @brief Visualisation de la solution 1D sous forme de courbe.
 *
 * Cette classe permet d'afficher la distribution de température u(x)
 * le long de la barre à un instant donné, typiquement à la fin de la
 * simulation temporelle. La visualisation est réalisée à l'aide de SDL
 * sous la forme d'une courbe 2D.
 *
 * L'axe des abscisses représente la position spatiale x,
 * tandis que l'axe des ordonnées représente la température.
 * Des graduations sont ajoutées afin de faciliter la lecture
 * qualitative du profil thermique.
 */
class ViewerCurve1D {
public:
    /**
     * @brief Construit une fenêtre de visualisation pour la courbe 1D.
     *
     * @param width Largeur de la fenêtre en pixels
     * @param height Hauteur de la fenêtre en pixels
     */
    ViewerCurve1D(int width, int height);
    /**
     * @brief Détruit la fenêtre de visualisation et libère les ressources SDL.
     */
    ~ViewerCurve1D();

    /**
     * @brief Gère les événements SDL.
     *
     * @return false si l'utilisateur demande la fermeture de la fenêtre,
     * true sinon.
     */
    bool handle_events();


    /**
     * @brief Affiche la courbe u(x) dans la fenêtre SDL.
     *
     * @param u Vecteur des températures discrétisées le long de la barre
     * @param umin Température minimale utilisée pour l'échelle verticale
     * @param umax Température maximale utilisée pour l'échelle verticale
     */
    void render(const std::vector<double>& u,
                double umin, double umax);

private:
    int width_, height_;
    SDL_Window* window_;
    SDL_Renderer* renderer_;
};

#endif
