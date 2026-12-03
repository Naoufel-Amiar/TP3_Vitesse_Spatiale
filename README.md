# TP3 - Vitesse Spatiale

## 1. Présentation du projet

Ce projet est réalisé dans le cadre du cours de Structures de données (8INF259) à l'Université du Québec à Chicoutimi (UQAC).

L'objectif est de développer un programme en C++ permettant de modéliser un système stellaire sous la forme d'un graphe et de calculer différents itinéraires entre les planètes.

Le programme prend en compte :

- Les coordonnées des planètes.
- Les nations auxquelles appartiennent les planètes.
- Le prix du carburant sur chaque planète.
- La capacité de carburant des vaisseaux.
- Les conflits entre les nations.
- L'optimisation des trajets selon la distance ou le coût.

## 2. Auteurs

- Naoufel Amiar
- Thomas

## 3. Architecture du projet

```text
TP3_Vitesse_Spatiale/
├── data/
│   ├── PLANETES.txt
│   ├── VAISSEAUX.txt
│   └── TRANSACTIONS.txt
├── include/
│   ├── chargement.h
│   ├── graph.h
│   ├── planetes.h
│   ├── TransTerminal.h
│   └── vaisseaux.h
├── source/
│   ├── chargement.cpp
│   ├── graph.cpp
│   ├── planetes.cpp
│   ├── TransTerminal.cpp
│   └── vaisseaux.cpp
├── Visualisation/
│   ├── exemples/
│   ├── resultats/
│   ├── carte.py
│   └── carte.exe
├── main.cpp
├── CMakeLists.txt
├── run.sh
├── .gitignore
└── README.md
```

Les dossiers `build/` et `Visualisation/resultats/` sont générés automatiquement et ne sont pas suivis par Git.

## 4. Architecture logicielle

### Planetes

Représente une planète du système stellaire.

Informations stockées :

- Nom
- Coordonnées X et Y
- Population
- Nation
- Prix du carburant

### Vaisseau

Représente un vaisseau spatial.

Informations stockées :

- Modèle du vaisseau
- Capacité de carburant

### Chargement

Assure la lecture des fichiers de données et leur conversion en objets C++.

Les données sont stockées dans des vecteurs :

- `std::vector<Planetes>`
- `std::vector<Vaisseau>`

### Graph

Assure la représentation du système stellaire et l'exécution des algorithmes de parcours.

Le graphe utilise une matrice d'adjacence contenant les distances euclidiennes entre les planètes.

Une seconde matrice permet d'appliquer les contraintes de déplacement et les critères d'optimisation.

### TransTerminal

Assure l'interprétation et l'exécution des transactions.

Ses responsabilités sont :

- Le chargement des données.
- La recherche des planètes et des vaisseaux.
- La préparation du graphe.
- La gestion des conflits actifs.
- L'appel des algorithmes.
- L'affichage des résultats.
- L'exportation des résultats.

## 5. Algorithmes utilisés

### Distance euclidienne

La distance entre deux planètes est calculée à partir de leurs coordonnées :

```text
distance = sqrt((X2 - X1)^2 + (Y2 - Y1)^2)
```

### Dijkstra

L'algorithme de Dijkstra permet de déterminer un chemin optimal entre deux planètes.

Deux critères d'optimisation sont disponibles :

- Minimisation de la distance totale.
- Minimisation du coût total du carburant.

Le coût d'un segment est calculé selon la formule :

```text
cout = distance * prix_carburant_planete_depart
```

### DFS - Depth First Search

Le parcours en profondeur permet de déterminer si une route existe entre deux planètes.

L'algorithme utilise une pile et un vecteur permettant d'identifier les sommets déjà visités.

### Composantes connexes

Le calcul des composantes connexes permet d'identifier les différents secteurs accessibles pour un vaisseau donné.

Cette fonctionnalité est actuellement en cours d'intégration.

## 6. Gestion des contraintes

Les déplacements sont soumis à deux contraintes permanentes :

- La distance entre deux planètes ne doit pas dépasser la capacité du vaisseau.
- Une liaison directe entre deux planètes appartenant à des nations en conflit est interdite.

Les arêtes interdites sont représentées par une valeur infinie dans la matrice utilisée par les algorithmes.

Les conflits enregistrés sont réappliqués après chaque reconstruction du masque.

## 7. Transactions disponibles

| Transaction | Description |
|-------------|-------------|
| `#P FICHIER` | Chargement des planètes |
| `#V FICHIER` | Chargement des vaisseaux |
| `?1 V S D` | Vérification de l'existence d'une route |
| `?2 V S D [FICHIER]` | Recherche du chemin le plus court |
| `?3 V S D [FICHIER]` | Recherche du chemin le moins coûteux |
| `/ N1 N2` | Déclaration d'un conflit entre deux nations |
| `!S V [FICHIER]` | Calcul des secteurs |
| `&` | Affichage des données chargées et des conflits |

Avec :

- `V` : modèle du vaisseau.
- `S` : planète source.
- `D` : planète destination.
- `N1`, `N2` : nations.
- `FICHIER` : fichier de lecture ou d'exportation.
- `[FICHIER]` : paramètre facultatif.

La transaction `!S` est actuellement en cours de développement.

## 8. Prérequis

- Compilateur C++ compatible avec C++17
- CMake
- Python 3
- Tkinter
- Bash pour l'exécution du script automatique

Sous Ubuntu :

```bash
sudo apt update
sudo apt install build-essential cmake python3 python3-tk
```

## 9. Compilation

Depuis la racine du projet :

```bash
cmake -S . -B build
cmake --build build
```

## 10. Exécution manuelle

```bash
mkdir -p Visualisation/resultats
cd build
./TP3_Vitesse_Spatiale ../data/TRANSACTIONS.txt
```

Le programme interprète successivement les instructions contenues dans le fichier de transactions.

## 11. Visualisation

Le visualiseur Python fourni permet d'afficher les planètes, les itinéraires et les secteurs.

Exemple d'exécution depuis le dossier `build/` :

```bash
python3 ../Visualisation/carte.py \
    ../data/PLANETES.txt \
    ../Visualisation/resultats/distance_avant.txt \
    ../Visualisation/resultats/cout_avant.txt \
    ../Visualisation/resultats/distance_apres.txt \
    ../Visualisation/resultats/cout_apres.txt
```

Les fichiers de résultats sont générés par le programme C++ puis interprétés par le visualiseur.

## 12. Exécution automatique

Le script `run.sh` permet d'automatiser :

1. La compilation du programme.
2. La création du dossier de résultats.
3. L'analyse du fichier de transactions.
4. L'exécution du programme C++.
5. La récupération des fichiers générés.
6. Le lancement du visualiseur Python.

Pour autoriser son exécution :

```bash
chmod +x run.sh
```

Puis, depuis la racine du projet :

```bash
./run.sh
```

## 13. Exemple de transactions

```text
#P ../data/PLANETES.txt
#V ../data/VAISSEAUX.txt

?2 Viper-MK3 Delta_1 Omega_6 ../Visualisation/resultats/distance_avant.txt
?3 Viper-MK3 Delta_1 Omega_6 ../Visualisation/resultats/cout_avant.txt

/ Delta Omega

?2 Viper-MK3 Delta_1 Omega_6 ../Visualisation/resultats/distance_apres.txt
?3 Viper-MK3 Delta_1 Omega_6 ../Visualisation/resultats/cout_apres.txt

&
```

Ce scénario permet de comparer les itinéraires optimisés selon la distance et le coût, avant et après la déclaration d'un conflit.

## 14. Complexité algorithmique

| Opération | Complexité |
|-----------|------------|
| Construction de la matrice d'adjacence | O(n²) |
| Masque de distance | O(n²) |
| Masque de coût | O(n²) |
| Masque d'un conflit | O(n²) |
| Dijkstra avec matrice d'adjacence | O(n²) |
| DFS avec matrice d'adjacence | O(n²) |
| Stockage des matrices | O(n²) |

Avec n représentant le nombre de planètes du système stellaire.

## 15. État du développement

- [x] Chargement des planètes
- [x] Chargement des vaisseaux
- [x] Construction du graphe
- [x] Gestion de la capacité des vaisseaux
- [x] Gestion des conflits
- [x] Algorithme de Dijkstra
- [x] Algorithme DFS
- [x] Optimisation de la distance
- [x] Optimisation du coût
- [x] Interprétation des transactions
- [x] Exportation des routes
- [x] Automatisation de la visualisation
- [ ] Calcul des secteurs
- [ ] Intégration et validation de l'exportation des secteurs
- [ ] Campagne de tests finale
