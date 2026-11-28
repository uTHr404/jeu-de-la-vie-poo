#include "TopologieTorique.h"

bool TopologieTorique::resoudre(int &l, int &c, int lignes, int colonnes)
{
    l = (l + lignes) % lignes;
    c = (c + colonnes) % colonnes;

    return true;
}