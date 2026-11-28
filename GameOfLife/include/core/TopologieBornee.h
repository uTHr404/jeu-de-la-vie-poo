#ifndef TOPOLOGIEBORNEE_H
#define TOPOLOGIEBORNEE_H

#include "Topologie.h"

class TopologieBornee : public Topologie
{
public:
    bool resoudre(int &l, int &c, int lignes, int colonnes) override;
};

#endif