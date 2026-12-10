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

Une fonctionnalité supplémentaire, développée lors de la séance
de remise, permet de déterminer le vaisseau le plus économique
pour effectuer un trajet en prenant en compte le coût du
carburant et le prix de location du vaisseau.

## 3. Choix de conception

### 3.1. Architecture du programme

Nous avons choisi de séparer les responsabilités du programme
en plusieurs classes :

| Classe | Responsabilité |
|--------|----------------|
| Planetes | Représentation des planètes et de leurs caractéristiques |
| Vaisseau | Représentation des vaisseaux, de leur capacité et de leur prix de location |
| Chargement | Lecture des fichiers de données |
| Graph | Représentation du graphe et algorithmes de parcours |
| TransTerminal | Interprétation des transactions, sélection des vaisseaux et exportation des résultats |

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

Les contraintes de déplacement sont :

- La capacité de carburant du vaisseau.
- Les conflits actifs entre les nations.

Les critères d'optimisation sont :

- La distance totale parcourue.
- Le coût total du carburant.
- Le coût total du trajet, location comprise.

Les arêtes interdites sont représentées par une valeur
infinie dans le masque.

Les conflits sont mémorisés dans TransTerminal et
réappliqués à chaque reconstruction du masque.

Cette méthode permet de conserver les restrictions
lors d'un changement de vaisseau ou de critère
d'optimisation.

Les conflits sont appliqués dans l'ordre des transactions.
Une déclaration de conflit ne modifie donc pas les
résultats calculés précédemment.

### 3.5. Gestion du prix de location

Le prix de location est stocké dans un attribut de type
double nommé PrixLocation dans la classe Vaisseau.

Cet attribut est initialisé à 0.0 par défaut afin de
garantir la compatibilité avec les anciens fichiers
de vaisseaux.

Le chargement des vaisseaux est effectué ligne par ligne
à l'aide de std::getline et std::istringstream.

Cette méthode permet de lire une troisième colonne
facultative correspondant au prix de location.

Les anciens fichiers contenant uniquement le modèle
et la capacité restent ainsi compatibles avec le programme.

Le prix de location est également affiché lors de
l'exécution de la transaction &.

## 4. Choix des algorithmes

### 4.1. Algorithme de Dijkstra

Nous utilisons l'algorithme de Dijkstra pour les
transactions ?2, ?3 et ?4.

Le même algorithme est utilisé pour les optimisations
de distance et de coût du carburant.
Seule la pondération des arêtes change.

Pour la distance :

    Poids(A, B) = Distance(A, B)

Pour le coût :

    Poids(A, B) = Distance(A, B) * PrixCarburant(A)

Ce choix permet de réutiliser un seul algorithme pour
résoudre les différentes problématiques d'optimisation.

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

### 4.4. Optimisation du coût avec location

La transaction ?4 permet de déterminer le vaisseau
et le chemin les moins dispendieux pour effectuer
un trajet entre deux planètes.

Contrairement aux transactions ?2 et ?3, le modèle
du vaisseau n'est pas fourni en argument.

La méthode commandeMeilleureLocation() de la classe
TransTerminal parcourt l'ensemble des vaisseaux
chargés en mémoire.

Pour chaque vaisseau, le programme réalise les
opérations suivantes :

1. Reconstruction du masque de coût.
2. Application des contraintes de capacité.
3. Application des conflits actifs.
4. Exécution de l'algorithme de Dijkstra.
5. Vérification de l'existence d'une route.
6. Addition du prix de location au coût du carburant.
7. Comparaison avec le meilleur résultat obtenu.

Le coût total est défini par :

    CoutTotal = CoutCarburant + PrixLocation

Le prix de location est payé une seule fois pour
l'ensemble du trajet, indépendamment de la distance
parcourue et du nombre d'escales.

Il n'est donc pas intégré directement dans la
pondération des arêtes du graphe.

Le programme conserve le vaisseau dont le coût
total est le plus faible, ainsi que le chemin
calculé par Dijkstra.

Les vaisseaux ne permettant pas d'atteindre la
destination sont exclus de la comparaison.

Cette fonctionnalité a été intégrée sans modifier
l'algorithme de Dijkstra ni la structure du graphe.

## 5. Utilisation de l'intelligence artificielle

Dans le cadre de ce projet, nous avons utilisé
ChatGPT ainsi que Gemini, pour notemant, la mise 
en place du bash, de façon a faire nos test de manière 
plus simple.

L'IA nous aussi servi pour poser des questions pour comprendre certains concepts.

## 6. Validation du programme

### 6.1. Validation des fonctionnalités initiales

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

### 6.2. Validation de la fonctionnalité de location

La fonctionnalité supplémentaire utilise un scénario
fourni lors de la séance de remise, composé de
20 planètes et de quatre modèles de vaisseaux.

| Vaisseau | Capacité | Prix de location |
|----------|---------:|-----------------:|
| SUPP-ID75-P | 75 | 0 |
| SUPP-ID100-WP | 100 | 2000 |
| VITT-MOD-Z150 | 150 | 5000 |
| TURBO-TITAN-Y | 250 | 30000 |

Deux fichiers de vaisseaux sont utilisés afin de
vérifier la compatibilité avec les anciens et
les nouveaux formats :

- Vaisseaux_4.txt : modèles et capacités uniquement.
- Vaisseaux_4_location.txt : modèles, capacités et prix de location facultatifs.

Le scénario consiste notamment à effectuer plusieurs
recherches entre Delta_1 et Omega_1 en modifiant
les prix de location et les conflits actifs.

Les résultats des scénarios visualisés sont les suivants :

| Scénario | Vaisseau retenu | Distance | Carburant | Location | Coût total |
|----------|-----------------|---------:|----------:|---------:|-----------:|
| Sans location | TURBO-TITAN-Y | 457.34 | 38481.31 | 0.00 | 38481.31 |
| Avec location | VITT-MOD-Z150 | 693.21 | 59915.88 | 5000.00 | 64915.88 |
| Conflit Delta / Sigma | TURBO-TITAN-Y | 457.34 | 38481.31 | 30000.00 | 68481.31 |

Le dernier scénario, comportant les conflits
Delta / Sigma et Delta / Omega, doit empêcher
tout déplacement entre Delta_1 et Omega_1.

Dans cette situation, aucun fichier de route
ne doit être généré.

Les résultats montrent que le vaisseau possédant
la plus grande capacité n'est pas nécessairement
le plus économique lorsque le prix de location
est pris en compte.

### 6.3. Exportation et visualisation

Les transactions ?2, ?3, ?4 et !S permettent de
générer des fichiers de résultats lorsque leur
argument de sortie facultatif est renseigné.

Les résultats de la transaction ?4 sont exportés
au format ROUTE 3, conformément aux exigences
du sujet de la séance.

Le fichier contient :

- Le vaisseau sélectionné.
- Les planètes de départ et d'arrivée.
- Les conflits actifs.
- Les planètes traversées.
- La distance totale.
- Le coût du carburant.
- Le nombre d'escales.

Le prix de location est pris en compte dans la
sélection du vaisseau et dans l'affichage du
terminal, mais n'est pas ajouté au coût du
carburant dans le fichier exporté.

Cette approche permet de conserver la compatibilité
avec le programme de visualisation carte.py.

## 7. Compilation

Le programme utilise le standard C++17.

Une compilation directe peut être effectuée depuis
la racine du projet avec :

    g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp source/*.cpp -o TP3_Vitesse_Spatiale

Le programme peut également être compilé à l'aide
de CMake :

    cmake -S . -B build
    cmake --build build

Le programme reçoit le fichier de transactions en argument :

    ./TP3_Vitesse_Spatiale chemin/TRANSACTIONS.txt

Les chemins relatifs contenus dans les transactions
sont interprétés depuis le répertoire courant.

Pour utiliser le fichier de transactions actuel
avec une compilation CMake :

    cd build
    ./TP3_Vitesse_Spatiale ../data/TRANSACTIONS.txt

## 8. Transactions disponibles

| Transaction | Description |
|-------------|-------------|
| #P FICHIER | Chargement des planètes |
| #V FICHIER | Chargement des vaisseaux |
| ?1 V S D | Vérification de l'existence d'une route |
| ?2 V S D [FICHIER] | Recherche du chemin le plus court |
| ?3 V S D [FICHIER] | Recherche du chemin le moins coûteux en carburant |
| ?4 S D [FICHIER] | Recherche du meilleur vaisseau et du chemin le moins coûteux, location comprise |
| / N1 N2 | Déclaration d'un conflit entre deux nations |
| !S V [FICHIER] | Recherche des secteurs accessibles |
| & | Affichage des planètes, des vaisseaux, des prix de location et des conflits actifs |

Avec :

- V : modèle du vaisseau.
- S : planète source.
- D : planète destination.
- N1 et N2 : nations en conflit.
- FICHIER : fichier d'entrée ou de sortie selon la transaction.
- [FICHIER] : argument facultatif.

## 9. Script d'exécution automatique

Un script Bash nommé run.sh permet d'automatiser
la compilation, l'exécution et la visualisation
des résultats.

Il peut être exécuté depuis la racine du projet :

    chmod +x run.sh
    ./run.sh

Le script réalise les opérations suivantes :

1. Compilation du programme avec CMake.
2. Analyse du fichier de transactions.
3. Identification des fichiers de sortie attendus.
4. Suppression des anciens résultats concernés.
5. Exécution du programme C++.
6. Vérification des fichiers générés.
7. Regroupement des résultats par scénario.
8. Lancement automatique des cartes.

Les scénarios sont regroupés selon le système
stellaire, le modèle et la capacité du vaisseau,
ainsi que les conflits actifs.

Cette méthode permet de superposer plusieurs
itinéraires correspondant aux mêmes conditions
de navigation et de limiter le nombre de fenêtres
ouvertes.

Le script prend en charge les fichiers générés
par les transactions ?2, ?3, ?4 et !S.

Les transactions sans fichier de sortie sont
uniquement affichées dans le terminal.

L'utilisation du script nécessite Bash, CMake,
un compilateur compatible C++17, Python 3 et
les dépendances du programme de visualisation.