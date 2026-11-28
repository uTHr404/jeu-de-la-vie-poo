#pragma once 
#include"EtatObstacle.hpp"
class ObstacleVivant:public EtatObstacle{
    public:
    bool estVivant()const override{
        return true;
    }
    static ObstacleVivant& instance(){
        static ObstacleVivant exemplaire;
        return exemplaire;
    }

};
