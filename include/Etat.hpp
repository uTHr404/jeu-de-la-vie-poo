#pragma once
class Etat{
    public:
    virtual bool estVivant()const=0;
    virtual bool estObstacle()const{
        return false;
    };
    virtual ~Etat()=default;
};