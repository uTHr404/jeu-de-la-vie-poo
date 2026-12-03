#include "Console.hpp"

#include <filesystem>
#include <iostream>

#include "LecteurGrille.hpp"

namespace {

// "data/exemple.txt" -> "data/exemple_out"
std::filesystem::path dossierSortie(const std::string& cheminEntree) {
    std::filesystem::path entree(cheminEntree);
    std::filesystem::path dossier = entree.parent_path();
    return dossier / (entree.stem().string() + "_out");
}

} // namespace

int Console::lancer(Jeu& jeu, const std::string& cheminEntree, int n) {
    const std::filesystem::path sortie = dossierSortie(cheminEntree);
    std::filesystem::create_directories(sortie);

    // Génération 0 : l'état initial
    LecteurGrille::ecrire(jeu.getGrille(), (sortie / "generation_0.txt").string());

    int effectuees = 0;
    while (effectuees < n) {
        if (!jeu.etape()) {
            std::cout << "L'automate est stable : arrêt après "
                      << effectuees << " itération(s)." << std::endl;
            break;
        }
        ++effectuees;

        const std::string nom =
            "generation_" + std::to_string(jeu.getGeneration()) + ".txt";
        LecteurGrille::ecrire(jeu.getGrille(), (sortie / nom).string());
    }

    std::cout << effectuees << " itération(s) écrite(s) dans "
              << sortie.string() << std::endl;
    return effectuees;
}