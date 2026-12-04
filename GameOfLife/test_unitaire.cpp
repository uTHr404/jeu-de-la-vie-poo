#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "Grille.h"
#include "TopologieBornee.h"
#include "RegleConway.hpp"
#include "Jeu.hpp"
#include "LecteurGrille.hpp"
#include "Verificateur.hpp"

namespace {

int echecs = 0;

// Charge l'état initial et la grille attendue, fait avancer le jeu
// de n itérations, puis compare les deux grilles.
void tester(const std::string& nom, const std::string& initial,
            const std::string& attendu, int n) {
    try {
        Grille depart = LecteurGrille::lire(initial, std::make_unique<TopologieBornee>());
        Grille voulue = LecteurGrille::lire(attendu, std::make_unique<TopologieBornee>());
        Jeu jeu(std::move(depart), std::make_unique<RegleConway>());

        if (Verificateur::verifier(jeu, voulue, n)) {
            std::cout << "[OK]     " << nom << std::endl;
        } else {
            std::cout << "[ECHEC]  " << nom << std::endl;
            ++echecs;
        }
    } catch (const std::exception& e) {
        std::cout << "[ERREUR] " << nom << " : " << e.what() << std::endl;
        ++echecs;
    }
}

} // namespace

int main() {
    tester("Planeur apres 4 iterations",
           "data_test/planeur_0.txt", "data_test/planeur_4.txt", 4);
    tester("Clignotant apres 1 iteration",
           "data_test/clignotant_0.txt", "data_test/clignotant_1.txt", 1);
    tester("Bloc stable apres 5 iterations",
           "data_test/bloc_0.txt", "data_test/bloc_0.txt", 5);
    tester("Obstacles X et Y apres 1 iteration",
           "data_test/obstacles_complet_0.txt", "data_test/obstacles_complet_1.txt", 1);

    std::cout << (echecs == 0 ? "Tous les tests passent."
                              : "Des tests ont echoue.") << std::endl;
    return echecs == 0 ? 0 : 1;
}