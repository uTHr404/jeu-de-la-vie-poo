#include "Controleur.hpp"

#include <algorithm>
#include <string>

#include "OutilTuer.hpp"
#include "OutilVivifier.hpp"
#include "OutilObstacle.hpp"
#include "OutilLiberer.hpp"
#include "OutilBombe.hpp"

namespace {
constexpr float LARGEUR = 1000.f;

// Position x pour centrer une rangée de n boutons
float xCentre(int n, float largeurBouton, float espace) {
    const float total = n * largeurBouton + (n - 1) * espace;
    return (LARGEUR - total) / 2.f;
}
} // namespace

// Disposition (fenêtre 1000 x 700) :
//   titre 10-75 | outils 80-154 | lecture + infos 162-198 | grille 208-688
Controleur::Controleur(Jeu& j)
    : jeu(j),
      vue(sf::FloatRect({20.f, 208.f}, {960.f, 480.f})),
      barreOutils({xCentre(5, 120.f, 10.f), 80.f}, {120.f, 74.f}, 10.f),
      barreLecture({xCentre(2, 56.f, 12.f), 162.f}, {56.f, 36.f}, 12.f) {
    outils.push_back(std::make_unique<OutilTuer>());
    outils.push_back(std::make_unique<OutilVivifier>());
    outils.push_back(std::make_unique<OutilObstacle>());
    outils.push_back(std::make_unique<OutilLiberer>());
    outils.push_back(std::make_unique<OutilBombe>(3));

    // Les outils occupent les indices 0 à 4 de leur barre
    for (const auto& outil : outils) {
        barreOutils.ajouter(outil->libelle());
    }
    chargerIcones();

    boutonPause = barreLecture.ajouter("", Icone::Pause);
    boutonIteration = barreLecture.ajouter("", Icone::Suivant);
}

// Une image par outil, dans le même ordre que le vecteur outils.
// Si une image manque, le bouton garde simplement son texte.
void Controleur::chargerIcones() {
    const char* fichiers[] = {
        "images/outil_tuer.png",
        "images/outil_vivifier.png",
        "images/outil_obstacle.png",
        "images/outil_liberer.png",
        "images/outil_bombe.png"
    };
    for (size_t i = 0; i < iconesOutils.size(); i++) {
        if (iconesOutils[i].loadFromFile(fichiers[i])) {
            iconesOutils[i].setSmooth(true);
            barreOutils.definirImage(static_cast<int>(i), &iconesOutils[i]);
        }
    }
}

void Controleur::chargerPolice() {
    const char* candidats[] = {
        "C:/Windows/Fonts/seguibl.ttf",
        "C:/Windows/Fonts/ariblk.ttf",
        "C:/Windows/Fonts/arialbd.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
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

    sf::Text titre(*police, "Game of Life", 54);
    const sf::FloatRect l = titre.getLocalBounds();
    const float x = (LARGEUR - l.size.x) / 2.f - l.position.x;

    titre.setFillColor(sf::Color(0, 90, 60));      // ombre
    titre.setPosition({x + 4.f, 14.f});
    fenetre.draw(titre);

    titre.setFillColor(sf::Color(80, 220, 120));   // titre
    titre.setPosition({x, 10.f});
    fenetre.draw(titre);
}

void Controleur::dessinerSignature(sf::RenderWindow& fenetre) {
    if (!policeSignature) {
        sf::Font f;
        if (f.openFromFile("C:/Windows/Fonts/segoesc.ttf")) policeSignature = std::move(f);
        else if (police) policeSignature = *police;
        else return;
    }
    sf::Text signature(*policeSignature, "THr&HCn", 22);
    signature.setFillColor(sf::Color(80, 220, 120, 200));
    const sf::FloatRect l = signature.getLocalBounds();
    signature.setPosition({LARGEUR - l.size.x - l.position.x - 20.f, 20.f});
    fenetre.draw(signature);
}

// Affiche la vitesse (délai entre deux itérations) et la génération courante
void Controleur::dessinerInfos(sf::RenderWindow& fenetre) {
    if (!police) return;
    const std::string texte = "Vitesse : " + std::to_string(delaiMs) + " ms"
                            + "   |   Generation : " + std::to_string(jeu.getGeneration());
    sf::Text infos(*police, texte, 16);
    infos.setFillColor(sf::Color(200, 210, 230));
    infos.setPosition({20.f, 170.f});
    fenetre.draw(infos);
}

// Sélectionne l'outil numéro "numero" (0 à 4), ou le désélectionne
// si on clique deux fois sur le même.
void Controleur::choisirOutil(int numero) {
    outilActif = (outilActif == numero) ? -1 : numero;
}

void Controleur::actionBouton(int indice) {
    if (indice == boutonPause) {
        pause = !pause;
    } else if (indice == boutonIteration) {
        pause = true;      // on passe en pause, puis on avance d'un pas
        jeu.etape();
    }
}

void Controleur::traiterEvenements(sf::RenderWindow& fenetre) {
    while (const std::optional evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        }

        if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            switch (touche->code) {
                case sf::Keyboard::Key::Space:  pause = !pause; break;
                case sf::Keyboard::Key::Up:     delaiMs = std::max(20, delaiMs - 40); break;
                case sf::Keyboard::Key::Down:   delaiMs = std::min(2000, delaiMs + 40); break;
                case sf::Keyboard::Key::Escape: fenetre.close(); break;
                default: break;
            }
        }

        if (const auto* clic = evenement->getIf<sf::Event::MouseButtonPressed>()) {
            if (clic->button != sf::Mouse::Button::Left) continue;

            // Convertit le clic écran en coordonnées 1000 x 700
            const sf::Vector2i pos(fenetre.mapPixelToCoords(clic->position));

            const int lecture = barreLecture.boutonSous(pos);
            const int outil = barreOutils.boutonSous(pos);

            if (lecture >= 0) {
                actionBouton(lecture);
            } else if (outil >= 0) {
                choisirOutil(outil);
            } else if (outilActif >= 0) {
                int ligne = 0;
                int colonne = 0;
                if (vue.pixelVersCellule(pos, jeu.getGrille(), ligne, colonne)) {
                    outils[outilActif]->appliquer(jeu.getGrille(), ligne, colonne);
                }
            }
        }
    }
}

void Controleur::lancer() {
    sf::RenderWindow fenetre(sf::VideoMode({1000u, 700u}), "Game of Life",
                             sf::Style::Titlebar | sf::Style::Close);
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
        dessinerSignature(fenetre);

        // Icône lecture quand on est en pause, icône pause quand ça tourne
        barreLecture.definirIcone(boutonPause, pause ? Icone::Lecture : Icone::Pause);

        // Texte et surbrillance des outils, mis à jour à chaque image
        for (size_t i = 0; i < outils.size(); i++) {
            const int indice = static_cast<int>(i);
            barreOutils.definirTexte(indice, outils[i]->libelle());
            barreOutils.definirActif(indice, indice == outilActif);
        }

        barreOutils.dessiner(fenetre, police ? &*police : nullptr);
        barreLecture.dessiner(fenetre, police ? &*police : nullptr);
        dessinerInfos(fenetre);
        vue.dessiner(fenetre, jeu.getGrille());

        fenetre.display();
    }
}