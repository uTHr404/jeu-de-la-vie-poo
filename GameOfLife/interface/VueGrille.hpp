#pragma once

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <optional>
#include <string>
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
    std::optional<sf::Texture> imageVivante;   // coeur
    std::optional<sf::Texture> imageMorte;     // tombe

    static std::optional<sf::Texture> charger(const std::string& chemin);
    void dessinerImage(sf::RenderWindow& fenetre, const sf::Texture& texture,
                       float x, float y, float taille) const;
};