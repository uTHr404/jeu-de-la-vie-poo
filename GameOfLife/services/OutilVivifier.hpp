#pragma once

#include "Outil.hpp"
#include "Vivante.hpp"

// Rend la cellule vivante. Un obstacle est figé : l'outil n'a aucun effet dessus.
class OutilVivifier : public Outil {
public:
    void appliquer(Grille& grille, int ligne, int colonne) override {
        Cellule& cellule = grille.getCellule(ligne, colonne);
        if (cellule.getEtat()->estObstacle()) return;
        cellule.setEtat(&Vivante::instance());
    }

    const char* nom() const override { return "Vivifier"; }
};