#pragma once

#include <SFML/Graphics.hpp>
#include "Grille.h"

// Dessine la grille. Ne modifie jamais le modèle.
class VueGrille {
public:
    // zone : rectangle de la fenêtre réservé à la grille
    VueGrille(sf::FloatRect zone);

    void dessiner(sf::RenderWindow& fenetre, const Grille& grille) const;

    // Convertit une position en pixels en cellule. Retourne false si hors grille.
    bool pixelVersCellule(sf::Vector2i pixel, const Grille& grille,
                          int& ligne, int& colonne) const;

private:
    sf::FloatRect zone;
};