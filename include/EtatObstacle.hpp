#pragma once
#include"Etat.hpp"
class EtatObstacle:public Etat{
public:
bool estObstacle()const override{
    return true;
}
};