#pragma once
#include "Etat.hpp"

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

