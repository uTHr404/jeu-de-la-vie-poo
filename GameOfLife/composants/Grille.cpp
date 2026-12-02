#include "Grille.h"
#include "Morte.hpp"
#include <utility>

Grille::Grille(int l, int c, std::unique_ptr<Topologie> t)
    : lignes(l), colonnes(c), topologie(std::move(t)) {
    const Etat* etatInitial = &Morte::instance();
    cellules.reserve(lignes * colonnes);
    for (int i = 0; i < lignes * colonnes; i++) {
        cellules.push_back(Cellule(etatInitial));
    }
}

Cellule& Grille::getCellule(int l, int c) {
    return cellules[l * colonnes + c];
}

const Cellule& Grille::getCellule(int l, int c) const {
    return cellules[l * colonnes + c];
}

int Grille::compterVoisinesVivantes(int l, int c) const {
    int compteur = 0;

    for (int i = l - 1; i <= l + 1; i++) {
        for (int j = c - 1; j <= c + 1; j++) {
            if (i == l && j == c) {
                continue;
            }

            int ligneVoisine = i;
            int colonneVoisine = j;

            if (!topologie->resoudre(ligneVoisine, colonneVoisine,
                                     lignes, colonnes)) {
                continue;
            }

            if (getCellule(ligneVoisine, colonneVoisine).estVivante()) {
                compteur++;
            }
        }
    }
    return compteur;
}

bool Grille::operator==(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) return false;

    for (int i = 0; i < lignes * colonnes; i++) {
        if (cellules[i].getEtat() != autre.cellules[i].getEtat()) return false;
    }
    return true;
}