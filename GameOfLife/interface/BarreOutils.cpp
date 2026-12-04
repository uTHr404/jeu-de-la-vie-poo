#include "BarreOutils.hpp"

BarreOutils::BarreOutils(sf::Vector2f position, sf::Vector2f tailleBouton, float e)
    : origine(position), taille(tailleBouton), espace(e) {}

int BarreOutils::ajouter(const std::string& texte) {
    Bouton b;
    b.texte = texte;
    // Chaque nouveau bouton se place à droite du précédent
    const float x = origine.x + boutons.size() * (taille.x + espace);
    b.zone = sf::FloatRect({x, origine.y}, taille);
    boutons.push_back(b);
    return static_cast<int>(boutons.size()) - 1;
}

void BarreOutils::definirActif(int indice, bool actif) {
    boutons[indice].actif = actif;
}

void BarreOutils::definirTexte(int indice, const std::string& texte) {
    boutons[indice].texte = texte;
}

int BarreOutils::boutonSous(sf::Vector2i pixel) const {
    const sf::Vector2f p(static_cast<float>(pixel.x), static_cast<float>(pixel.y));
    for (size_t i = 0; i < boutons.size(); i++) {
        if (boutons[i].zone.contains(p)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void BarreOutils::dessiner(sf::RenderWindow& fenetre, const sf::Font* police) const {
    for (const Bouton& b : boutons) {
        sf::RectangleShape fond(b.zone.size);
        fond.setPosition(b.zone.position);
        fond.setFillColor(b.actif ? sf::Color(80, 220, 120) : sf::Color(40, 46, 70));
        fond.setOutlineThickness(2.f);
        fond.setOutlineColor(sf::Color(80, 220, 120));
        fenetre.draw(fond);

        if (police) {
            sf::Text t(*police, b.texte, 16);
            t.setFillColor(b.actif ? sf::Color(15, 18, 30) : sf::Color::White);

            // Centrer le texte dans le bouton
            const sf::FloatRect limites = t.getLocalBounds();
            t.setPosition({
                b.zone.position.x + (b.zone.size.x - limites.size.x) / 2.f - limites.position.x,
                b.zone.position.y + (b.zone.size.y - limites.size.y) / 2.f - limites.position.y
            });
            fenetre.draw(t);
        }
    }
}