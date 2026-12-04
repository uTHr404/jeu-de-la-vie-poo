#pragma once

#include "Outil.hpp"
#include "Morte.hpp"

// Rend la cellule morte. Un obstacle est figé : l'outil n'a aucun effet dessus.
class OutilTuer : public Outil {
public:
void appliquer(Grille& grille, int ligne, int colonne) override {
Cellule& cellule = grille.getCellule(ligne, colonne);
if (cellule.getEtat()->estObstacle()) return;
cellule.setEtat(&Morte::instance());
}

const char* nom() const override { return "Tuer"; }
};