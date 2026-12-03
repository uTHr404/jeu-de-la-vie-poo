#pragma once
#include"Regle.hpp"
#include"Vivante.hpp"
#include"Morte.hpp"
class RegleConway:public Regle{
    public:
const Etat* prochainEtat(const Etat& etat, int nbVoisines) const override {
    if (etat.estObstacle()) {
        return &etat;   // un obstacle ne change jamais
    }
    if (etat.estVivant()) {
        if (nbVoisines == 2 || nbVoisines == 3) return &Vivante::instance();
        return &Morte::instance();
    }
    if (nbVoisines == 3) return &Vivante::instance();
    return &Morte::instance();
}
};