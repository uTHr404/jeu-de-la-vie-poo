#include "Cellule.h"

using namespace std;

Cellule::Cellule(const Etat* e)
{
    etat=e;
}

bool Cellule::estVivante()const
{
    return etat->estVivant();
}

const Etat* Cellule::getEtat()const 
{
    return etat;
}

void Cellule::setEtat(const Etat* e)
{
    etat=e;
}