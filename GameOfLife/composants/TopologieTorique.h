#ifndef TOPOLOGIETORIQUE_H
#define TOPOLOGIETORIQUE_H

#include "Topologie.h"

class TopologieTorique : public Topologie
{
public:
    bool resoudre(int &l, int &c, int lignes, int colonnes) override;
};

#endif