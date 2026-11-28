#ifndef CELLULE_H
#define CELLULE_H
#include "Etat.h"

class Cellule
{
private:
const Etat* etat;

public:
Cellule(const Etat*);

bool estVivante()const;
const Etat* getEtat()const;
void setEtat(const Etat*);

};

#endif