/*#include <iostream>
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
}*/
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Grille.h"
#include "TopologieBornee.h"
#include "TopologieTorique.h"
#include "RegleConway.hpp"
#include "Jeu.hpp"
#include "LecteurGrille.hpp"
#include "Console.hpp"
#include "Controleur.hpp"

namespace fs = std::filesystem;

namespace {

// Demande un entier entre min et max, redemande tant que la saisie est invalide
int lireEntier(const std::string& question, int min, int max) {
    while (true) {
        std::cout << question;
        std::string ligne;
        if (!std::getline(std::cin, ligne)) throw std::runtime_error("Saisie interrompue");
        try {
            const int valeur = std::stoi(ligne);
            if (valeur >= min && valeur <= max) return valeur;
        } catch (const std::exception&) {}
        std::cout << "  Valeur invalide : entrez un nombre entre "
                  << min << " et " << max << ".\n";
    }
}

// Liste les fichiers .txt de data et data_test, l'utilisateur en choisit un
std::string choisirFichier() {
    std::vector<fs::path> fichiers;
    for (const char* dossier : {"../data", "../data_test"}) {
        if (!fs::is_directory(dossier)) continue;
        for (const auto& entree : fs::directory_iterator(dossier)) {
            if (entree.is_regular_file() && entree.path().extension() == ".txt") {
                fichiers.push_back(entree.path());
            }
        }
    }

    std::cout << "\nFichiers disponibles :\n";
    for (size_t i = 0; i < fichiers.size(); i++) {
        std::cout << "  " << i + 1 << ". " << fichiers[i].string() << "\n";
    }
    std::cout << "  0. Saisir un autre chemin\n";

    const int choix = lireEntier("Votre choix : ", 0, static_cast<int>(fichiers.size()));
    if (choix > 0) return fichiers[choix - 1].string();

    std::cout << "Chemin du fichier : ";
    std::string chemin;
    std::getline(std::cin, chemin);
    return chemin;
}

// Crée la grille et le jeu, puis lance le mode choisi
void executer(const std::string& chemin, bool torique, bool modeConsole, int iterations) {
    std::unique_ptr<Topologie> topologie;
    if (torique) topologie = std::make_unique<TopologieTorique>();
    else         topologie = std::make_unique<TopologieBornee>();

    Grille grille = LecteurGrille::lire(chemin, std::move(topologie));
    Jeu jeu(std::move(grille), std::make_unique<RegleConway>());

    if (modeConsole) {
        Console::lancer(jeu, chemin, iterations);
    } else {
        Controleur controleur(jeu);
        controleur.lancer();
    }
}

// Menu interactif, affiché quand le programme est lancé sans argument
void menu() {
    std::cout << "=============================\n"
              << "       GAME OF LIFE\n"
              << "=============================\n";

    while (true) {
        std::cout << "\n1. Jouer\n0. Quitter\n";
        if (lireEntier("Votre choix : ", 0, 1) == 0) return;

        const std::string chemin = choisirFichier();

        std::cout << "\nType de grille :\n  1. Normale (bords fermes)\n  2. Torique (bords relies)\n";
        const bool torique = lireEntier("Votre choix : ", 1, 2) == 2;

        std::cout << "\nMode :\n  1. Console\n  2. Graphique\n";
        const bool modeConsole = lireEntier("Votre choix : ", 1, 2) == 1;

        int iterations = 10;
        if (modeConsole) {
            iterations = lireEntier("Nombre d'iterations (1 a 1000) : ", 1, 1000);
        }

        try {
            executer(chemin, torique, modeConsole, iterations);
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }
}

} // namespace

int main(int argc, char* argv[]) {
    // Sans argument : menu interactif
    if (argc < 2) {
        try {
            menu();
        } catch (const std::exception& e) {
            std::cerr << "Erreur : " << e.what() << std::endl;
            return 1;
        }
        return 0;
    }

    // Avec arguments : GameOfLife <fichier> [console [nb_iterations]]
    const std::string chemin = argv[1];
    const bool modeConsole = (argc >= 3 && std::string(argv[2]) == "console");

    try {
        const int iterations = (argc >= 4) ? std::stoi(argv[3]) : 10;
        executer(chemin, false, modeConsole, iterations);
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }
    return 0;
}