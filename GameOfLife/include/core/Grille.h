#ifndef GRILLE_H
#define GRILLE_H

#include "Cellule.h"
#include "Topologie.h"
#include <vector>
#include <memory>
#include <memory>

class Regle;

class Grille
{
private:
    int lignes, colonnes;
    std::vector<Cellule> cellules;
    std::unique_ptr<Topologie> topologie;

public:
    Grille(int l, int c, std::unique_ptr<Topologie> t);
    Cellule& getCellule(int l, int c);
    int compterVoisinesVivantes(int l, int c);
    bool genererSuivante(const Regle& regle);

    /* ajoutt*/
    bool operator==(const Grille& autre) const;
const Cellule& getCellule(int l, int c) const;   // version const, nécessaire pour comparer
int getLignes() const { return lignes; }
int getColonnes() const { return colonnes; }

};

#endif