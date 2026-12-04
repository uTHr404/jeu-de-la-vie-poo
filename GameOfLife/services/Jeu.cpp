#include "Jeu.hpp"
#include <utility>
#include <vector>

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle)
    : grille(std::move(grille)), regle(std::move(regle)) {}

bool Jeu::etape() {
    const int lignes = grille.getLignes();
    const int colonnes = grille.getColonnes();

    // 1. Calculer tous les nouveaux états SANS modifier la grille
    //    (sinon une cellule déjà mise à jour fausserait le calcul de ses voisines)
    std::vector<const Etat*> suivants; //vector de type Etet* avec nom suivent 
    suivants.reserve(lignes * colonnes);//reservre la tille 

    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            int nbVoisines = grille.compterVoisinesVivantes(i, j); //appel de nbvoisin pour s'avoir le nb
            const Etat* actuel = grille.getCellule(i, j).getEtat(); // afictation de etet de la cellul a ectuer*
            suivants.push_back(regle->prochainEtat(*actuel, nbVoisines)); //apliquer la regle et stoker dans le vector suivant
        }
    }

    // 2. Appliquer d'un coup, en notant s'il y a eu un changement
    bool changement = false;
    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            Cellule& cellule = grille.getCellule(i, j);
            const Etat* nouveau = suivants[i * colonnes + j];
            if (cellule.getEtat() != nouveau) {
                cellule.setEtat(nouveau);
                changement = true;
            }
        }
    }

    if (changement) {
        ++generation;
    }
    return changement;
}

int Jeu::executer(int n) {
    int effectuees = 0;
    while (effectuees < n && etape()) {
        ++effectuees;
    }
    return effectuees;
}
Grille& Jeu::getGrille() { return grille; }
const Grille& Jeu::getGrille() const { return grille; }
int Jeu::getGeneration() const { return generation; }