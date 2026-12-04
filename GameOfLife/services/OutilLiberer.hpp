#pragma once

#include "Outil.hpp"
#include "Vivante.hpp"
#include "Morte.hpp"

// Retire le statut d'obstacle, en conservant le caractère vivant ou mort.
class OutilLiberer : public Outil {
public:
    void appliquer(Grille& grille, int ligne, int colonne)  override {
        Cellule& cellule = grille.getCellule(ligne, colonne);
        if (cellule.getEtat()->estVivant()) {
            cellule.setEtat(&Vivante::instance());
        } else {
            cellule.setEtat(&Morte::instance());
        }
    }

    const char* nom() const override { return "Liberer"; }
};