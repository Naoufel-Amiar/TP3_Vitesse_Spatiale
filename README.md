# TP3 - Vitesse Spatiale

**Université du Québec à Chicoutimi (UQAC)**  
**Cours :** 8INF259 - Structures de données  
**Session :** Automne 2026

## 1. Auteurs

- Naoufel Amiar
- Thomas Vidil

## 2. Présentation du projet

Ce projet consiste à développer le moteur algorithmique d'un
système de transport spatial représenté sous la forme d'un graphe.

Le programme permet de déterminer les itinéraires accessibles,
d'optimiser les déplacements selon la distance ou le coût du
carburant, de simuler des conflits entre nations et d'identifier
les secteurs accessibles pour un vaisseau donné.

## 3. Choix de conception

### 3.1. Architecture du programme

Nous avons choisi de séparer les responsabilités du programme
en plusieurs classes :

| Classe | Responsabilité |
|--------|----------------|
| Planetes | Représentation des planètes et de leurs caractéristiques |
| Vaisseau | Représentation des vaisseaux et de leur capacité |
| Chargement | Lecture des fichiers de données |
| Graph | Représentation du graphe et algorithmes de parcours |
| TransTerminal | Interprétation des transactions et exportation des résultats |

Cette séparation permet de limiter les dépendances entre les
différentes parties du programme, de faciliter la maintenance
et de rendre le code plus lisible.

### 3.2. Représentation du graphe

Nous avons choisi une matrice d'adjacence pour représenter
les relations entre les planètes.

Chaque planète est associée à un indice dans un vecteur.

La matrice originale Matrix_ contient les distances
euclidiennes entre toutes les planètes.

Une seconde matrice, Mask, est utilisée pour appliquer
les contraintes et les critères d'optimisation.

Cette approche permet de conserver les distances originales
et de reconstruire le graphe accessible en fonction du
vaisseau sélectionné et des conflits actifs.

La matrice d'adjacence permet un accès direct aux poids
des arêtes en O(1), au prix d'un stockage en O(n²).

### 3.3. Gestion de la mémoire

Nous utilisons principalement les conteneurs de la
bibliothèque standard C++, notamment :

- std::vector
- std::vector<std::vector<double>>
- std::vector<std::pair<std::string, std::string>>
- std::optional

Ces structures permettent une gestion automatique de la
mémoire et évitent l'utilisation directe de new et delete.

Les données internes du graphe sont encapsulées dans
les attributs privés de la classe Graph.

### 3.4. Gestion des contraintes

Nous distinguons les contraintes de déplacement des
critères d'optimisation.

Les contraintes permanentes sont :

- La capacité de carburant du vaisseau.
- Les conflits actifs entre les nations.

Les critères d'optimisation sont :

- La distance totale parcourue.
- Le coût total du carburant.

Les arêtes interdites sont représentées par une valeur
infinie dans le masque.

Les conflits sont mémorisés dans TransTerminal et
réappliqués à chaque reconstruction du masque.

Cette méthode permet de conserver les restrictions
lors d'un changement de vaisseau ou de critère
d'optimisation.

## 4. Choix des algorithmes

### 4.1. Algorithme de Dijkstra

Nous utilisons l'algorithme de Dijkstra pour les
transactions ?2 et ?3.

Le même algorithme est utilisé pour les deux
optimisations. Seule la pondération des arêtes change.

Pour la distance :

    Poids(A, B) = Distance(A, B)

Pour le coût :

    Poids(A, B) = Distance(A, B) * PrixCarburant(A)

Ce choix permet de réutiliser un seul algorithme pour
résoudre les deux problématiques d'optimisation.

Dijkstra est adapté à ce problème puisque les poids
des arêtes sont non négatifs pour des données valides.

### 4.2. Parcours en profondeur (DFS)

Nous utilisons un parcours en profondeur pour la
transaction ?1.

Le DFS repose sur une pile et un vecteur permettant
de mémoriser les sommets visités.

Ce choix est adapté à la recherche d'accessibilité,
puisque cette transaction ne nécessite pas de calculer
un chemin optimal.

### 4.3. Recherche des secteurs

La transaction !S utilise également le DFS.

La méthode TrouverSecteur() identifie les composantes
connexes du graphe en réalisant un parcours complet
depuis chaque sommet qui n'a pas encore été associé
à un secteur.

Nous avons choisi de réutiliser le DFS existant afin
d'éviter de dupliquer l'algorithme de parcours.

Les planètes isolées constituent des secteurs
indépendants.

## 5. Complexité algorithmique

Soit n le nombre de planètes et c le nombre de
conflits actifs.

| Opération | Complexité |
|-----------|------------|
| Construction de la matrice | O(n²) |
| Masque de distance | O(n²) |
| Masque de coût | O(n²) |
| Application des conflits | O(c × n²) |
| Dijkstra | O(n²) |
| DFS | O(n²) |
| Recherche des secteurs | O(n²) |
| Stockage des matrices | O(n²) |

## 6. Utilisation de l'intelligence artificielle

Dans le cadre de ce projet, nous avons utilisé
ChatGPT ainsi que Gemini, pour notemant, la mise 
en place du bash, de façon a faire nos test de manière 
plus simple.

L'IA nous aussi servi pour poser des questions pour comprendre certains concepts.

## 7. Validation du programme

Un scénario utilisant 20 planètes, 9 modèles de
vaisseaux et plusieurs conflits successifs a permis
de vérifier :

- L'existence et l'absence de routes.
- L'optimisation de la distance et du coût.
- La persistance des conflits.
- La recherche des composantes connexes.
- La détection des planètes isolées.
- La génération des fichiers de routes et de secteurs.

Avec le Viper-MK3, les conflits successifs ont permis
d'observer le passage d'un secteur contenant 20 planètes
à trois secteurs contenant respectivement 4, 1 et
15 planètes.

## 8. Compilation

Le programme utilise le standard C++17.

Une compilation directe peut être effectuée depuis
la racine du projet avec :

    g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp source/*.cpp -o TP3_Vitesse_Spatiale

Le programme reçoit le fichier de transactions en argument :

    ./TP3_Vitesse_Spatiale chemin/TRANSACTIONS.txt

Les chemins relatifs contenus dans les transactions
sont interprétés depuis le répertoire courant.
