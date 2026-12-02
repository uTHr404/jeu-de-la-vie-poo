#pragma once
#include"Etat.hpp"
class Morte :public Etat{
    public:
bool estVivant() const override{
    return false;
}
static Morte& instance(){
    static Morte exemplaire;
    return exemplaire;
}
};