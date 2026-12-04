#include "VueGrille.hpp"

#include <algorithm>

VueGrille::VueGrille(sf::FloatRect z) : zone(z) {}

void VueGrille::dessiner(sf::RenderWindow& fenetre, const Grille& grille) const {
    const int lignes = grille.getLignes();
    const int colonnes = grille.getColonnes();

    // Taille d'une cellule : la plus grande qui tient dans la zone
    const float taille = std::min(zone.size.x / colonnes, zone.size.y / lignes);

    // Centrer la grille dans la zone
    const float x0 = zone.position.x + (zone.size.x - taille * colonnes) / 2.f;
    const float y0 = zone.position.y + (zone.size.y - taille * lignes) / 2.f;

    const sf::Color vivante(80, 220, 120);
    const sf::Color morte(28, 32, 48);
    const sf::Color bague(255, 190, 60);

    // Fond de la cellule
    sf::RectangleShape fond({taille - 1.f, taille - 1.f});

    // Bague : rectangle vide avec un contour épais
    const float epaisseur = std::max(2.f, taille * 0.12f);
    sf::RectangleShape anneau({taille - 1.f - 2.f * epaisseur,
                               taille - 1.f - 2.f * epaisseur});
    anneau.setFillColor(sf::Color::Transparent);
    anneau.setOutlineColor(bague);
    anneau.setOutlineThickness(epaisseur);

    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            const Cellule& cellule = grille.getCellule(i, j);
            const float x = x0 + j * taille;
            const float y = y0 + i * taille;

            // 1. Le fond selon vivant ou mort
            fond.setPosition({x, y});
            fond.setFillColor(cellule.estVivante() ? vivante : morte);
            fenetre.draw(fond);

            // 2. La bague, uniquement pour un obstacle
            if (cellule.getEtat()->estObstacle()) {
                anneau.setPosition({x + epaisseur, y + epaisseur});
                fenetre.draw(anneau);
            }
        }
    }
}

bool VueGrille::pixelVersCellule(sf::Vector2i pixel, const Grille& grille,
                                 int& ligne, int& colonne) const {
    const int lignes = grille.getLignes();
    const int colonnes = grille.getColonnes();
    const float taille = std::min(zone.size.x / colonnes, zone.size.y / lignes);
    const float x0 = zone.position.x + (zone.size.x - taille * colonnes) / 2.f;
    const float y0 = zone.position.y + (zone.size.y - taille * lignes) / 2.f;

    const float fx = (pixel.x - x0) / taille;
    const float fy = (pixel.y - y0) / taille;
    if (fx < 0.f || fy < 0.f) return false;

    colonne = static_cast<int>(fx);
    ligne = static_cast<int>(fy);
    return ligne < lignes && colonne < colonnes;
}