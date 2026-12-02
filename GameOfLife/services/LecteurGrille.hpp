#pragma once

#include <memory>
#include <string>
#include "Grille.h"
#include "Topologie.h"

class LecteurGrille {
public:
    // Format : première ligne "lignes colonnes", puis la matrice avec
    // 0 = morte, 1 = vivante, X = obstacle vivant, Y = obstacle mort.
    // Lance std::runtime_error si le fichier est invalide.
    static Grille lire(const std::string& chemin,
                       std::unique_ptr<Topologie> topologie);

    // Écrit la grille au même format. Crée le dossier de sortie si besoin.
    static void ecrire(const Grille& grille, const std::string& chemin);
};