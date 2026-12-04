#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

// Une rangée de boutons. Elle dessine et détecte les clics,
// mais ne connaît rien du jeu : elle renvoie juste l'indice du bouton cliqué.
class BarreOutils {
public:
    BarreOutils(sf::Vector2f position, sf::Vector2f tailleBouton, float espace);

    // Retourne l'indice du bouton créé
    int ajouter(const std::string& texte);

    // Un bouton "actif" est affiché en surbrillance
    void definirActif(int indice, bool actif);
    void definirTexte(int indice, const std::string& texte);

    // Retourne l'indice du bouton sous la souris, ou -1
    int boutonSous(sf::Vector2i pixel) const;

    void dessiner(sf::RenderWindow& fenetre, const sf::Font* police) const;

private:
    struct Bouton {
        std::string texte;
        bool actif = false;
        sf::FloatRect zone;
    };

    sf::Vector2f origine;
    sf::Vector2f taille;
    float espace;
    std::vector<Bouton> boutons;
};