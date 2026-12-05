#include "VueGrille.hpp"

#include <algorithm>

VueGrille::VueGrille(sf::FloatRect z)
    : zone(z),
      imageVivante(charger("images/coeur.png")),
      imageMorte(charger("images/tombe.png")) {}

// Retourne une texture vide si l'image est introuvable : on garde alors les couleurs
std::optional<sf::Texture> VueGrille::charger(const std::string& chemin) {
    sf::Texture texture;
    if (!texture.loadFromFile(chemin)) return std::nullopt;
    texture.setSmooth(true);
    return texture;
}

void VueGrille::dessinerImage(sf::RenderWindow& fenetre, const sf::Texture& texture,
                              float x, float y, float taille) const {
    sf::Sprite sprite(texture);
    const sf::Vector2u t = texture.getSize();
    const float marge = taille * 0.05f;
    const float cote = taille - 1.f - 2.f * marge;
    sprite.setScale({cote / t.x, cote / t.y});
    sprite.setPosition({x + marge, y + marge});
    fenetre.draw(sprite);
}

void VueGrille::dessiner(sf::RenderWindow& fenetre, const Grille& grille) const {
        // Cadre de la zone de jeu
    sf::RectangleShape cadre(zone.size);
    cadre.setPosition(zone.position);
    cadre.setFillColor(sf::Color(20, 24, 38));
    cadre.setOutlineThickness(3.f);
    cadre.setOutlineColor(sf::Color(80, 220, 120));
    fenetre.draw(cadre);
    const int lignes = grille.getLignes();
    const int colonnes = grille.getColonnes();

    // Taille d'une cellule : la plus grande qui tient dans la zone
    const float taille = std::min(zone.size.x / colonnes, zone.size.y / lignes);

    // Centrer la grille dans la zone
    const float x0 = zone.position.x + (zone.size.x - taille * colonnes) / 2.f;
    const float y0 = zone.position.y + (zone.size.y - taille * lignes) / 2.f;

    const sf::Color vivante(80, 220, 120);
    const sf::Color morte(28, 32, 48);

    // Fond de secours si une image manque
    sf::RectangleShape fond({taille - 1.f, taille - 1.f});

    // Glace : un voile bleu transparent par-dessus les obstacles
    sf::RectangleShape glace({taille - 1.f, taille - 1.f});
    glace.setFillColor(sf::Color(100, 180, 255, 120));
    glace.setOutlineColor(sf::Color(200, 235, 255, 200));
    glace.setOutlineThickness(-1.f);

    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            const Cellule& cellule = grille.getCellule(i, j);
            const float x = x0 + j * taille;
            const float y = y0 + i * taille;

            // 1. L'image remplace la cellule ; couleur seulement si l'image manque
            const sf::Texture* image = cellule.estVivante()
                ? (imageVivante ? &*imageVivante : nullptr)
                : (imageMorte ? &*imageMorte : nullptr);

            if (image) {
                dessinerImage(fenetre, *image, x, y, taille);
            } else {
                fond.setPosition({x, y});
                fond.setFillColor(cellule.estVivante() ? vivante : morte);
                fenetre.draw(fond);
            }

            // 2. Obstacle : la cellule est « congelée »
            if (cellule.getEtat()->estObstacle()) {
                glace.setPosition({x, y});
                fenetre.draw(glace);
            }
        }
    }
}

bool VueGrille::pixelVersCellule(sf::Vector2i pixel, const Grille& grille,
                                 int& ligne, int& colonne) const {
    const int lignes = grille.getLignes();
    const int colonnes = grille.getColonnes();
    const float taille = std::min((zone.size.x - 20.f) / colonnes, (zone.size.y - 20.f) / lignes);    const float x0 = zone.position.x + (zone.size.x - taille * colonnes) / 2.f;
    const float y0 = zone.position.y + (zone.size.y - taille * lignes) / 2.f;

    const float fx = (pixel.x - x0) / taille;
    const float fy = (pixel.y - y0) / taille;
    if (fx < 0.f || fy < 0.f) return false;

    colonne = static_cast<int>(fx);
    ligne = static_cast<int>(fy);
    return ligne < lignes && colonne < colonnes;
}