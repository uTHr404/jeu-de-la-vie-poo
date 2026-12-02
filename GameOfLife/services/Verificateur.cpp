#include "Verificateur.hpp"

bool Verificateur::verifier(Jeu& jeu, const Grille& attendue, int n) {
    jeu.executer(n);
    return jeu.getGrille() == attendue;
}