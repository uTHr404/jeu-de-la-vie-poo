#include "LecteurGrille.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "Morte.hpp"
#include "Vivante.hpp"
#include "ObstacleMort.hpp"
#include "ObstacleVivant.hpp"

namespace {

constexpr char MORTE = '0';
constexpr char VIVANTE = '1';
constexpr char OBSTACLE_VIVANT = 'X';
constexpr char OBSTACLE_MORT = 'Y';

// Symbole du fichier -> état
const Etat* etatDepuisSymbole(char s, int i, int j) {
    switch (s) {
        case MORTE:           return &Morte::instance();
        case VIVANTE:         return &Vivante::instance();
        case OBSTACLE_VIVANT: return &ObstacleVivant::instance();
        case OBSTACLE_MORT:   return &ObstacleMort::instance();
        default:
            throw std::runtime_error(
                std::string("Symbole invalide '") + s + "' en ("
                + std::to_string(i) + ", " + std::to_string(j)
                + ") : attendu 0, 1, X ou Y");
    }
}

// État -> symbole du fichier
char symboleDepuisEtat(const Etat& etat) {
    if (etat.estObstacle()) {
        return etat.estVivant() ? OBSTACLE_VIVANT : OBSTACLE_MORT;
    }
    return etat.estVivant() ? VIVANTE : MORTE;
}

} // namespace

Grille LecteurGrille::lire(const std::string& chemin,
                           std::unique_ptr<Topologie> topologie) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    int lignes = 0;
    int colonnes = 0;
    if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0) {
        throw std::runtime_error("Dimensions invalides dans : " + chemin);
    }

    Grille grille(lignes, colonnes, std::move(topologie));

    // L'opérateur >> sur un char ignore espaces et retours à la ligne,
    // donc "0 1 1" et "011" sont tous les deux acceptés.
    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            char symbole;
            if (!(fichier >> symbole)) {
                throw std::runtime_error(
                    "Fichier incomplet : valeur manquante en ("
                    + std::to_string(i) + ", " + std::to_string(j) + ")");
            }
            grille.getCellule(i, j).setEtat(etatDepuisSymbole(symbole, i, j));
        }
    }
    return grille;
}

void LecteurGrille::ecrire(const Grille& grille, const std::string& chemin) {
    std::filesystem::path p(chemin);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }

    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'écrire le fichier : " + chemin);
    }

    const int lignes = grille.getLignes();
    const int colonnes = grille.getColonnes();

    fichier << lignes << " " << colonnes << "\n";
    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            fichier << symboleDepuisEtat(*grille.getCellule(i, j).getEtat());
            if (j < colonnes - 1) fichier << " ";
        }
        fichier << "\n";
    }
}