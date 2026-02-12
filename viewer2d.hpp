#ifndef VIEWER2D_HPP
#define VIEWER2D_HPP

#include <vector>
#include <cstddef>
#include <SDL2/SDL.h>

/**
 * @brief Visualisation SDL de la plaque 2D sous forme de carte de chaleur.
 *
 * Cette classe permet d'afficher l'évolution spatiale de la température
 * sur une plaque bidimensionnelle. La solution numérique u(x,y) est
 * représentée sous la forme d'une heatmap, où les couleurs traduisent
 * l'intensité de la température.
 */
class Viewer2D {
public:
    /**
     * @brief Construit une fenêtre de visualisation pour la plaque 2D.
     *
     * @param width Largeur de la fenêtre en pixels
     * @param height Hauteur de la fenêtre en pixels
     * @param nx Nombre de points du maillage selon x
     * @param ny Nombre de points du maillage selon y
     */
    Viewer2D(int width, int height, std::size_t nx, std::size_t ny);
    /**
     * @brief Détruit la fenêtre et libère les ressources SDL.
     */
    ~Viewer2D();

    /**
     * @brief Gère les événements SDL (fermeture de fenêtre).
     *
     * @return false si l'utilisateur ferme la fenêtre, true sinon.
     */
    bool handle_events();

    /**
     * @brief Rend une heatmap à partir d'un champ scalaire u (linéarisé).
     * @param u Champ de température (taille nx*ny), linéarisé i + nx*j
     * @param umin Min pour l'échelle
     * @param umax Max pour l'échelle
     */
    void render(const std::vector<double>& u, double umin, double umax);

private:
    int width_, height_;
    std::size_t nx_, ny_;

    SDL_Window* window_;
    SDL_Renderer* renderer_;
    SDL_Texture* texture_;

    std::vector<Uint32> pixels_; // buffer RGBA (nx*ny)
};

#endif
