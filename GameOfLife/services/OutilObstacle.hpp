#pragma once

#include "Outil.hpp"
#include "ObstacleVivant.hpp"
#include "ObstacleMort.hpp"

// Rend la cellule obstacle, en conservant son caractère vivant ou mort.
class OutilObstacle : public Outil {
public:
    void appliquer(Grille& grille, int ligne, int colonne)  override {
        Cellule& cellule = grille.getCellule(ligne, colonne);
        if (cellule.getEtat()->estVivant()) {
            cellule.setEtat(&ObstacleVivant::instance());
        } else {
            cellule.setEtat(&ObstacleMort::instance());
        }
    }

    const char* nom() const override { return "Obstacle"; }
};