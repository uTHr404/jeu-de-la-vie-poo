#pragma once
#include<string>
#include "Outil.hpp"
#include "Morte.hpp"

// Tue la cellule visée et ses huit voisines. Les obstacles résistent.
// Le nombre de bombes est limité : l'outil garde son propre stock.
class OutilBombe : public Outil {
public:
    explicit OutilBombe(int stockInitial = 3) : stock(stockInitial) {}

    void appliquer(Grille& grille, int ligne, int colonne) override {
        if (stock <= 0) return;   // plus de bombe : rien ne se passe
        --stock;

        for (int i = ligne - 1; i <= ligne + 1; i++) {
            for (int j = colonne - 1; j <= colonne + 1; j++) {
                // On ignore ce qui sort de la grille
                if (i < 0 || j < 0 || i >= grille.getLignes() || j >= grille.getColonnes()) {
                    continue;
                }
                Cellule& cellule = grille.getCellule(i, j);
                if (!cellule.getEtat()->estObstacle()) {
                    cellule.setEtat(&Morte::instance());
                }
            }
        }
    }

    const char* nom() const override { return "Bombe"; }

    int restantes() const { return stock; }
    std::string libelle() const override {
        return "Bombe (" + std::to_string(stock) + ")";
    }
private:
    int stock;
};