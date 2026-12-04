#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "Grille.h"
#include "TopologieBornee.h"
#include "RegleConway.hpp"
#include "Jeu.hpp"
#include "LecteurGrille.hpp"
#include "Console.hpp"
#include "Controleur.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage : GameOfLife <fichier> [console [nb_iterations]]\n";
        return 1;
    }

    const std::string chemin = argv[1];
    const bool modeConsole = (argc >= 3 && std::string(argv[2]) == "console");
    const int iterations = (argc >= 4) ? std::stoi(argv[3]) : 10;

    try {
        Grille grille = LecteurGrille::lire(chemin, std::make_unique<TopologieBornee>());
        Jeu jeu(std::move(grille), std::make_unique<RegleConway>());

        if (modeConsole) {
            Console::lancer(jeu, chemin, iterations);
        } else {
            Controleur controleur(jeu);
            controleur.lancer();
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }
    return 0;
}