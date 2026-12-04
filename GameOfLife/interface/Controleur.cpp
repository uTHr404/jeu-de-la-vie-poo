#include "Controleur.hpp"

#include <algorithm>

#include "OutilTuer.hpp"
#include "OutilVivifier.hpp"
#include "OutilObstacle.hpp"
#include "OutilLiberer.hpp"
#include "OutilBombe.hpp"



Controleur::Controleur(Jeu& j)
    : jeu(j),
      vue(sf::FloatRect({20.f, 100.f}, {960.f, 580.f})),
      barre({20.f, 90.f}, {110.f, 36.f}, 10.f) {
    // Ligne du haut : les commandes de simulation
    // (la barre est unique, on place tout sur la même rangée)
    boutonPause = barre.ajouter("Pause");
    boutonIteration = barre.ajouter("Iteration");

    // Les quatre outils, dans la même barre
    outils.push_back(std::make_unique<OutilTuer>());
    outils.push_back(std::make_unique<OutilVivifier>());
    outils.push_back(std::make_unique<OutilObstacle>());
    outils.push_back(std::make_unique<OutilLiberer>());
    outils.push_back(std::make_unique<OutilBombe>(3));

    for (const auto& outil : outils) {
        const int indice = barre.ajouter(outil->nom());
        if (premierBoutonOutil < 0) premierBoutonOutil = indice;
    }
}

void Controleur::chargerPolice() {
    const char* candidats[] = {
        "C:/Windows/Fonts/seguibl.ttf",
        "C:/Windows/Fonts/ariblk.ttf",
        "C:/Windows/Fonts/arialbd.ttf",
        "C:/Windows/Fonts/arial.ttf"
    };
    for (const char* chemin : candidats) {
        sf::Font f;
        if (f.openFromFile(chemin)) {
            police = std::move(f);
            return;
        }
    }
}

void Controleur::dessinerTitre(sf::RenderWindow& fenetre) {
    if (!police) return;

    const std::string contenu = "Game of Life";

    sf::Text ombre(*police, contenu, 54);
    ombre.setFillColor(sf::Color(0, 90, 60));
    ombre.setPosition({24.f, 14.f});
    fenetre.draw(ombre);

    sf::Text titre(*police, contenu, 54);
    titre.setFillColor(sf::Color(80, 220, 120));
    titre.setPosition({20.f, 10.f});
    fenetre.draw(titre);
}

// Sélectionne l'outil numéro "numero" (0 à 3), ou le désélectionne
// si on clique deux fois sur le même.
void Controleur::choisirOutil(int numero) {
    if (outilActif == numero) {
        outilActif = -1;
    } else {
        outilActif = numero;
    }
}

void Controleur::actionBouton(int indice) {
    if (indice == boutonPause) {
        pause = !pause;
    } else if (indice == boutonIteration) {
        pause = true;      // on passe en pause, puis on avance d'un pas
        jeu.etape();
    } else if (indice >= premierBoutonOutil) {
        choisirOutil(indice - premierBoutonOutil);
    }
}

void Controleur::traiterEvenements(sf::RenderWindow& fenetre) {
    while (const std::optional evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        }

        if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            switch (touche->code) {
                case sf::Keyboard::Key::Space:
                    pause = !pause;
                    break;
                case sf::Keyboard::Key::Up:      // plus rapide
                    delaiMs = std::max(20, delaiMs - 40);
                    break;
                case sf::Keyboard::Key::Down:    // plus lent
                    delaiMs = std::min(2000, delaiMs + 40);
                    break;
                case sf::Keyboard::Key::Escape:
                    fenetre.close();
                    break;
                default:
                    break;
            }
        }

        if (const auto* clic = evenement->getIf<sf::Event::MouseButtonPressed>()) {
            if (clic->button == sf::Mouse::Button::Left) {
                const int bouton = barre.boutonSous(clic->position);
                if (bouton >= 0) {
                    actionBouton(bouton);
                } else if (outilActif >= 0) {
                    // Clic hors des boutons : on applique l'outil sur la grille
                    int ligne = 0;
                    int colonne = 0;
                    if (vue.pixelVersCellule(clic->position, jeu.getGrille(),
                                             ligne, colonne)) {
                        outils[outilActif]->appliquer(jeu.getGrille(), ligne, colonne);
                    }
                }
            }
        }
    }
}

void Controleur::lancer() {
    sf::RenderWindow fenetre(sf::VideoMode({1000u, 700u}), "Game of Life");
    fenetre.setFramerateLimit(60);
    chargerPolice();

    sf::Clock horloge;

    while (fenetre.isOpen()) {
        traiterEvenements(fenetre);

        if (!pause && horloge.getElapsedTime().asMilliseconds() >= delaiMs) {
            if (!jeu.etape()) {
                pause = true;   // automate stable : on s'arrête
            }
            horloge.restart();
        }

        fenetre.clear(sf::Color(15, 18, 30));
        dessinerTitre(fenetre);
        vue.dessiner(fenetre, jeu.getGrille());

        // Mise à jour de l'état visuel des boutons
        barre.definirTexte(boutonPause, pause ? "Reprendre" : "Pause");
        barre.definirActif(boutonPause, pause);
        for (size_t i = 0; i < outils.size(); i++) {
            barre.definirActif(premierBoutonOutil + static_cast<int>(i),
                               static_cast<int>(i) == outilActif);
        }
        barre.dessiner(fenetre, police ? &*police : nullptr);

        fenetre.display();
    }
}