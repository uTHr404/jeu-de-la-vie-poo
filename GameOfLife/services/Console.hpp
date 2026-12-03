#pragma once

#include <string>
#include "Jeu.hpp"

class Console {
public:
    // Fait avancer le jeu de n itérations au maximum et écrit une grille par
    // génération dans le dossier <nom_du_fichier_d_entree>_out.
    // S'arrête plus tôt si la grille ne change plus.
    // Retourne le nombre d'itérations réellement effectuées.
    static int lancer(Jeu& jeu, const std::string& cheminEntree, int n);
};