#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <array>
#include <optional>
#include <vector>
#include "Jeu.hpp"
#include "Outil.hpp"
#include "VueGrille.hpp"
#include "BarreOutils.hpp"

// Pilote la boucle principale : événements, temps, affichage.
class Controleur {
public:
    Controleur(Jeu& jeu);
    void lancer();

private:

    void dessinerInfos(sf::RenderWindow& fenetre);
    void traiterEvenements(sf::RenderWindow& fenetre);
    void chargerPolice();
    void dessinerTitre(sf::RenderWindow& fenetre);
    void actionBouton(int indice);
    void choisirOutil(int numero);
    void dessinerSignature(sf::RenderWindow& fenetre);
        std::array<sf::Texture, 5> iconesOutils;   // une image par outil
    void chargerIcones();
std::optional<sf::Font> policeSignature;

    Jeu& jeu;
    VueGrille vue;
       BarreOutils barreOutils;   // Tuer, Vivifier, Obstacle, Liberer, Bombe
    BarreOutils barreLecture;  // lecture/pause et iteration

    int delaiMs = 300;
    bool pause = false;

    std::optional<sf::Font> police;   // vide si aucune police n'a été trouvée

    int boutonPause = -1;
    int boutonIteration = -1;
    int premierBoutonOutil = -1;      // indice du bouton du premier outil

    // Les outils sont possédés par le contrôleur, appelés via la classe mère
    std::vector<std::unique_ptr<Outil>> outils;
    int outilActif = -1;              // -1 : aucun outil sélectionné
};