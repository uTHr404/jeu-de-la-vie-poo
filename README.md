# Jeu de la vie — Projet POO C++

Implémentation orientée objet de l'automate cellulaire de John Conway, en C++17 avec la bibliothèque graphique SFML 3.

Projet réalisé en binôme par **TAHAR BOUZABAL** et ** HOCINE LAHMAR **.

## Fonctionnalités

- **Mode console** : calcule les n premières itérations et écrit chaque génération dans le dossier `<nom_du_fichier>_out/`.
- **Mode graphique** : affiche la simulation en temps réel, avec une vitesse réglable.
- **Menu interactif** : au lancement sans argument, on choisit le fichier, le type de grille et le mode.
- **Arrêt automatique** quand l'automate ne change plus, ou après le nombre d'itérations demandé.
- **Tests unitaires** : vérification de la grille après un nombre arbitraire d'itérations.

### Extensions (bonus)

- **Grille torique** : les bords opposés de la grille sont reliés.
- **Cellules obstacles** : leur état ne change jamais (affichées avec un voile bleu « glace »).
- **Outils interactifs** : Tuer, Vivifier, Obstacle, Libérer et Bombe (stock limité à 3).

## Architecture

Le code est découpé en trois couches. Les dépendances vont uniquement vers le bas.

| Couche | Rôle | Classes principales |
|---|---|---|
| `interface/` | Affichage SFML et interactions | `Controleur`, `VueGrille`, `BarreOutils` |
| `services/` | Logique du jeu, fichiers, outils | `Jeu`, `Regle`, `RegleConway`, `LecteurGrille`, `Console`, `Verificateur`, `Outil` |
| `composants/` | Modèle de données | `Grille`, `Cellule`, `Etat`, `Topologie` |

Hiérarchies polymorphes :

- `Etat` → `Vivante`, `Morte`, `EtatObstacle` → `ObstacleVivant`, `ObstacleMort`
- `Regle` → `RegleConway`
- `Topologie` → `TopologieBornee`, `TopologieTorique`
- `Outil` → `OutilTuer`, `OutilVivifier`, `OutilObstacle`, `OutilLiberer`, `OutilBombe`

Les diagrammes UML (classes, séquence, activité) sont dans le dossier `docs/`.

## Compilation

Prérequis : un compilateur C++17, CMake 3.20 ou plus, et SFML 3.

Sous Linux :

```bash
sudo apt-get install libsfml-dev
cd GameOfLife
mkdir build && cd build
cmake ..
make
```

Sous Windows, avec MinGW :

```powershell
cd GameOfLife
mkdir build; cd build
cmake .. -G "MinGW Makefiles" -DSFML_DIR="chemin/vers/SFML/lib/cmake/SFML"
cmake --build .
```

## Utilisation

Toutes les commandes se lancent depuis le dossier `build`.

**Menu interactif :**

```bash
./GameOfLife
```

**Mode graphique :**

```bash
./GameOfLife ../data/planeur.txt
```

**Mode console (ici 10 itérations) :**

```bash
./GameOfLife ../data/planeur.txt console 10
```

### Commandes du mode graphique

| Touche ou bouton | Action |
|---|---|
| Espace ou ▶ / ⏸ | Lecture / pause |
| ⏭ | Avancer d'une seule itération |
| ↑ / ↓ | Accélérer / ralentir |
| Clic sur un outil, puis sur la grille | Appliquer l'outil à une cellule |
| Échap | Quitter |

## Format du fichier d'entrée

La première ligne donne le nombre de lignes et de colonnes, puis vient la matrice :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

| Symbole | Signification |
|---|---|
| `0` | Cellule morte |
| `1` | Cellule vivante |
| `X` | Obstacle vivant |
| `Y` | Obstacle mort |

## Tests unitaires

À lancer depuis le dossier `GameOfLife` :

```bash
./build/test_unitaire
```

Chaque test charge un état initial et la grille attendue depuis `data_test/`, fait avancer le jeu de n itérations, puis compare les deux grilles. Les cas testés sont le planeur, le clignotant, le bloc stable et les obstacles.