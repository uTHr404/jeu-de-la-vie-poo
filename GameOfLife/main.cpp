#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "Grille.h"
#include "TopologieBornee.h"
#include "RegleConway.hpp"
#include "Jeu.hpp"
#include "LecteurGrille.hpp"
#include "Console.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage : GameOfLife <fichier_entree> [nb_iterations]\n";
        return 1;
    }

    const std::string chemin = argv[1];
    const int iterations = (argc >= 3) ? std::stoi(argv[2]) : 10;

    try {
        Grille grille = LecteurGrille::lire(chemin, std::make_unique<TopologieBornee>());
        Jeu jeu(std::move(grille), std::make_unique<RegleConway>());
        Console::lancer(jeu, chemin, iterations);
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }
    return 0;
}