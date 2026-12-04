#pragma once

#include "Grille.h"
#include<string>

// Un outil modifie une cellule de la grille.
// Chaque outil concret redéfinit appliquer().
class Outil {
public:
    virtual ~Outil() = default;

virtual void appliquer(Grille& grille, int ligne, int colonne) = 0;
    // Nom affiché sur le bouton de la barre d'outils
    virtual const char* nom() const = 0;
        // Texte affiché sur le bouton (par défaut, le nom de l'outil)
    virtual std::string libelle() const { return nom(); }
};