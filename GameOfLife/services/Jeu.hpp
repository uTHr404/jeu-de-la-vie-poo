#pragma once 
#include "Grille.h"

#include"Regle.hpp"
class Jeu{
    private:
    Grille grille;
    std::unique_ptr<Regle> regle;
    int generation=0;
    public:
    Jeu(Grille grille, std::unique_ptr<Regle> regle);
    bool etape();
    int executer(int n);
    const Grille& getGrille()const;
    int getGeneration()const;
    Grille& getGrille();
};