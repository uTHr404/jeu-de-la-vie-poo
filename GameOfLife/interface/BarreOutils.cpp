#include "BarreOutils.hpp"

#include <algorithm>

BarreOutils::BarreOutils(sf::Vector2f position, sf::Vector2f tailleBouton, float e)
    : origine(position), taille(tailleBouton), espace(e) {}

int BarreOutils::ajouter(const std::string& texte, Icone icone) {
    Bouton b;
    b.texte = texte;
    b.icone = icone;
    const float x = origine.x + boutons.size() * (taille.x + espace);
    b.zone = sf::FloatRect({x, origine.y}, taille);
    boutons.push_back(b);
    return static_cast<int>(boutons.size()) - 1;
}

void BarreOutils::definirActif(int indice, bool actif) { boutons[indice].actif = actif; }
void BarreOutils::definirIcone(int indice, Icone icone) { boutons[indice].icone = icone; }
void BarreOutils::definirTexte(int indice, const std::string& texte) { boutons[indice].texte = texte; }
void BarreOutils::definirImage(int indice, const sf::Texture* image) { boutons[indice].image = image; }

int BarreOutils::boutonSous(sf::Vector2i pixel) const {
    const sf::Vector2f p(static_cast<float>(pixel.x), static_cast<float>(pixel.y));
    for (size_t i = 0; i < boutons.size(); i++) {
        if (boutons[i].zone.contains(p)) return static_cast<int>(i);
    }
    return -1;
}

void BarreOutils::dessinerIcone(sf::RenderWindow& fenetre, const Bouton& b) const {
    const sf::Color couleur = b.actif ? sf::Color(15, 18, 30) : sf::Color::White;
    const float cx = b.zone.position.x + b.zone.size.x / 2.f;
    const float cy = b.zone.position.y + b.zone.size.y / 2.f;
    const float s = std::min(b.zone.size.x, b.zone.size.y) * 0.28f;

    auto triangle = [&](float decalage) {
        sf::ConvexShape t(3);
        t.setPoint(0, {cx - s + decalage, cy - s});
        t.setPoint(1, {cx - s + decalage, cy + s});
        t.setPoint(2, {cx + s + decalage, cy});
        t.setFillColor(couleur);
        fenetre.draw(t);
    };
    auto barre = [&](float x) {
        sf::RectangleShape r({s * 0.55f, 2.f * s});
        r.setPosition({x, cy - s});
        r.setFillColor(couleur);
        fenetre.draw(r);
    };

    switch (b.icone) {
        case Icone::Lecture: triangle(0.f); break;
        case Icone::Pause:   barre(cx - s * 0.8f); barre(cx + s * 0.25f); break;
        case Icone::Suivant: triangle(-s * 0.3f); barre(cx + s * 0.75f); break;
        case Icone::Aucune:  break;
    }
}

// Texte centré horizontalement dans le bouton, autour de la hauteur centreY
void BarreOutils::dessinerTexte(sf::RenderWindow& fenetre, const Bouton& b, const sf::Font& police,
                                unsigned tailleTexte, float centreY) const {
    sf::Text t(police, b.texte, tailleTexte);
    t.setFillColor(b.actif ? sf::Color(15, 18, 30) : sf::Color::White);
    const sf::FloatRect l = t.getLocalBounds();
    t.setPosition({b.zone.position.x + (b.zone.size.x - l.size.x) / 2.f - l.position.x,
                   centreY - l.size.y / 2.f - l.position.y});
    fenetre.draw(t);
}

void BarreOutils::dessiner(sf::RenderWindow& fenetre, const sf::Font* police) const {
    for (const Bouton& b : boutons) {
        sf::RectangleShape fond(b.zone.size);
        fond.setPosition(b.zone.position);
        fond.setFillColor(b.actif ? sf::Color(80, 220, 120) : sf::Color(40, 46, 70));
        fond.setOutlineThickness(2.f);
        fond.setOutlineColor(sf::Color(80, 220, 120));
        fenetre.draw(fond);

        if (b.image) {
            // Image en haut du bouton, nom de l'outil en dessous
            const float bandeTexte = 20.f;
            const float cote = std::min(b.zone.size.x, b.zone.size.y - bandeTexte) * 0.78f;
            const sf::Vector2u t = b.image->getSize();
            sf::Sprite sprite(*b.image);
            sprite.setScale({cote / t.x, cote / t.y});
            sprite.setPosition({b.zone.position.x + (b.zone.size.x - cote) / 2.f,
                                b.zone.position.y + (b.zone.size.y - bandeTexte - cote) / 2.f + 2.f});
            // Image blanche sur fond sombre, assombrie quand l'outil est sélectionné
            sprite.setColor(b.actif ? sf::Color(15, 18, 30) : sf::Color::White);
            fenetre.draw(sprite);
            if (police) {
                dessinerTexte(fenetre, b, *police, 13,
                              b.zone.position.y + b.zone.size.y - bandeTexte / 2.f - 3.f);
            }
        } else if (b.icone != Icone::Aucune) {
            dessinerIcone(fenetre, b);
        } else if (police) {
            dessinerTexte(fenetre, b, *police, 16, b.zone.position.y + b.zone.size.y / 2.f);
        }
    }
}