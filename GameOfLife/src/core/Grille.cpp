
#include "Grille.h"
#include "Regle.hpp"
#include "Morte.hpp"
#include <utility>
#include <vector>

Grille::Grille(int l, int c, std::unique_ptr<Topologie> t)
    : lignes(l), colonnes(c), topologie(std::move(t))
{
    const Etat* etatInitial = &Morte::instance();

    cellules.reserve(lignes * colonnes);

    for (int i = 0; i < lignes * colonnes; i++)
    {
        cellules.push_back(Cellule(etatInitial));
    }
}

Cellule& Grille::getCellule(int l, int c)
{
    return cellules[l * colonnes + c];
}

int Grille::compterVoisinesVivantes(int l, int c)
{
    int compteur = 0;

    for (int i = l - 1; i <= l + 1; i++)
    {
        for (int j = c - 1; j <= c + 1; j++)
        {
            if (i == l && j == c)
            {
                continue;
            }

            int ligneVoisine = i;
            int colonneVoisine = j;

            if (!topologie->resoudre(
                    ligneVoisine,
                    colonneVoisine,
                    lignes,
                    colonnes))
            {
                continue;
            }

            if (getCellule(ligneVoisine, colonneVoisine).estVivante())
            {
                compteur++;
            }
        }
    }

    return compteur;
}

bool Grille::genererSuivante(const Regle& regle)
{
    std::vector<const Etat*> tempEtat;

    tempEtat.reserve(lignes * colonnes);

    for (int i = 0; i < lignes; i++)
    {
        for (int j = 0; j < colonnes; j++)
        {
            int nbVoisines = compterVoisinesVivantes(i, j);

            const Etat* etatActuel = getCellule(i, j).getEtat();

            const Etat* nouvelEtat =
                regle.prochainEtat(*etatActuel, nbVoisines);

            tempEtat.push_back(nouvelEtat);
        }
    }

    for (int i = 0; i < lignes * colonnes; i++)
    {
        cellules[i].setEtat(tempEtat[i]);
    }

    return true;
}
/*ajouuuut*/
const Cellule& Grille::getCellule(int l, int c) const
{
    return cellules[l * colonnes + c];
}

bool Grille::operator==(const Grille& autre) const
{
    if (lignes != autre.lignes || colonnes != autre.colonnes)
        return false;

    for (int i = 0; i < lignes * colonnes; i++)
    {
        if (cellules[i].getEtat() != autre.cellules[i].getEtat())
            return false;
    }
    return true;
}
