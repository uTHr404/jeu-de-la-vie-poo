#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

// Icône dessinée à la place du texte (style lecteur vidéo)
enum class Icone { Aucune, Lecture, Pause, Suivant };

// Une rangée de boutons. Elle dessine et détecte les clics,
// mais ne connaît rien du jeu : elle renvoie juste l'indice du bouton cliqué.
class BarreOutils {
public:
    BarreOutils(sf::Vector2f position, sf::Vector2f tailleBouton, float espace);

    int ajouter(const std::string& texte, Icone icone = Icone::Aucune);
    void definirActif(int indice, bool actif);
    void definirIcone(int indice, Icone icone);
    void definirTexte(int indice, const std::string& texte);
    void definirImage(int indice, const sf::Texture* image);
    int boutonSous(sf::Vector2i pixel) const;
    void dessiner(sf::RenderWindow& fenetre, const sf::Font* police) const;

private:
    struct Bouton {
        std::string texte;
        Icone icone = Icone::Aucune;
        const sf::Texture* image = nullptr;   // image de l'outil (optionnelle)
        bool actif = false;
        sf::FloatRect zone;
    };

    void dessinerIcone(sf::RenderWindow& fenetre, const Bouton& b) const;
    void dessinerTexte(sf::RenderWindow& fenetre, const Bouton& b, const sf::Font& police,
                       unsigned taille, float centreY) const;

    sf::Vector2f origine;
    sf::Vector2f taille;
    float espace;
    std::vector<Bouton> boutons;
};