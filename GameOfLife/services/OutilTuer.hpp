#pragma once

#include "Outil.hpp"
#include "Morte.hpp"
#include "ObstacleMort.hpp"

// Rend la cellule morte. Un obstacle reste un obstacle (il devient obstacle mort).
class OutilTuer : public Outil {
public:
    void appliquer(Grille& grille, int ligne, int colonne)  override {
        Cellule& cellule = grille.getCellule(ligne, colonne);
        if (cellule.getEtat()->estObstacle()) {
            cellule.setEtat(&ObstacleMort::instance());
        } else {
            cellule.setEtat(&Morte::instance());
        }
    }

    const char* nom() const override { return "Tuer"; }
};