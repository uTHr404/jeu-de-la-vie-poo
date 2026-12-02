#ifndef TOPOLOGIE_H
#define TOPOLOGIE_H

class Topologie
{
public:
    virtual bool resoudre(int &l, int &c, int lignes, int colonnes) = 0;

    virtual ~Topologie();
};

#endif