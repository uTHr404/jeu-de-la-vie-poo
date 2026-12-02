#ifndef GRILLE_H
#define GRILLE_H

#include "Cellule.h"
#include "Topologie.h"
#include <vector>
#include <memory>

class Grille {
private:
    int lignes, colonnes;
    std::vector<Cellule> cellules;
    std::unique_ptr<Topologie> topologie;

public:
    Grille(int l, int c, std::unique_ptr<Topologie> t);

    Cellule& getCellule(int l, int c);
    const Cellule& getCellule(int l, int c) const;

    // const : elle ne modifie pas la grille
    int compterVoisinesVivantes(int l, int c) const;

    bool operator==(const Grille& autre) const;

    int getLignes() const { return lignes; }
    int getColonnes() const { return colonnes; }
};

#endif