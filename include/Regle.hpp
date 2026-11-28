#pragma once
#include"Etat.hpp"
class Regle{
    public:
    virtual const Etat* prochainEtat(const Etat&,int nbVoisines)const =0;
 virtual ~Regle() = default;
};