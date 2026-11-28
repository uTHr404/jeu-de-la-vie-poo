#pragma once
#include"Etat.hpp"
class Vivante :public Etat{
    public:
bool estVivant() const override{
    return true;
}
static Vivante& instance(){
    static Vivante exemplaire;
    return exemplaire;
}
};