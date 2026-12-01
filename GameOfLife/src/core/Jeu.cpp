#include "Jeu.hpp"
#include <utility>

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle)
    : grille(std::move(grille)), regle(std::move(regle)) {}

bool Jeu::etape() {
    bool changement = grille.genererSuivante(*regle);
    if (changement) {
        ++generation;
    }
    return changement;
}

int Jeu::executer(int n) {
    int effectuees = 0;
    while (effectuees < n && etape()) {
        ++effectuees;
        
    }
    return effectuees;
}

const Grille& Jeu::getGrille() const { return grille; }

int Jeu::getGeneration() const { return generation; }