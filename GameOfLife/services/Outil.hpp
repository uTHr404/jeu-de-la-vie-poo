#pragma once

#include "Grille.h"

// Un outil modifie une cellule de la grille.
// Chaque outil concret redéfinit appliquer().
class Outil {
public:
    virtual ~Outil() = default;

virtual void appliquer(Grille& grille, int ligne, int colonne) = 0;
    // Nom affiché sur le bouton de la barre d'outils
    virtual const char* nom() const = 0;
};