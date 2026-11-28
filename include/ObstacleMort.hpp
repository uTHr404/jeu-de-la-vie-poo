#pragma once 
#include"EtatObstacle.hpp"
class ObstacleMort:public EtatObstacle{
    public:
    bool estVivant()const override{
        return false;
    }
    static ObstacleMort& instance(){
        static ObstacleMort exemplaire;
        return exemplaire;
    }

};
