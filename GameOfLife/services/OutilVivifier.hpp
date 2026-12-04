#pragma once

#include "Outil.hpp"
#include "Vivante.hpp"
#include "ObstacleVivant.hpp"

// Rend la cellule vivante. Un obstacle reste un obstacle (il devient obstacle vivant).
class OutilVivifier : public Outil {
public:
    void appliquer(Grille& grille, int ligne, int colonne)  override {
        Cellule& cellule = grille.getCellule(ligne, colonne);
        if (cellule.getEtat()->estObstacle()) {
            cellule.setEtat(&ObstacleVivant::instance());
        } else {
            cellule.setEtat(&Vivante::instance());
        }
    }

    const char* nom() const override { return "Vivifier"; }
};