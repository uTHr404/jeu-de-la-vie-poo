#pragma once

#include "Jeu.hpp"
#include "Grille.h"

class Verificateur {
public:
    // Fait avancer le jeu de n itérations, puis compare
    // la grille obtenue avec la grille attendue.
    static bool verifier(Jeu& jeu, const Grille& attendue, int n);
};

