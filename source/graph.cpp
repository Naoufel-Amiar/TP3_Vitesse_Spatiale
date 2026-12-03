#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include "../include/graph.h"


using namespace std;


Graph::Graph(std::vector<Planetes> planeteListFull) {
    PlanetesList_ = planeteListFull;
    n = PlanetesList_.size();
    Matrix_.assign(n, std::vector<double>(n, -1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Matrix_.at(i).at(j) = sqrt(pow(PlanetesList_.at(i).GetX() - PlanetesList_.at(j).GetX(), 2) + pow(PlanetesList_.at(i).GetY() - PlanetesList_.at(j).GetY(), 2));
        }
    }
    Mask.assign(n, std::vector<double>(n, -1));
    for (int i = 0; i < n ; i++){
        for(int j = 0; j < n ; j++){
            Mask.at(i).at(j) = Matrix_.at(i).at(j);
        }
    }
}

void Graph::AfficherMatAdj(){
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << Matrix_.at(i).at(j) << " ";
        }
        std::cout << std::endl;
    }
}

void Graph::Masque_Dist(Vaisseau Vaisseau){
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++ ){
            if (Vaisseau.getCapacite() < Matrix_.at(i).at(j)) {
                Mask.at(i).at(j) = INFINITY;
            }
            else {
                Mask.at(i).at(j) = Matrix_.at(i).at(j);
            }
        }
    }
    vaisseau = Vaisseau;
}

void Graph::Masque_Cout(Vaisseau Vaisseau){
    for (int i = 0; i < n ; i++){
        for (int j = 0; j < n ; j++){
            if (Vaisseau.getCapacite() < Matrix_.at(i).at(j)){
                Mask.at(i).at(j) = INFINITY;
            }
            else{
                Mask.at(i).at(j) = Matrix_.at(i).at(j) * PlanetesList_.at(i).FuelPrice();
            }
        }
    }
    vaisseau = Vaisseau;
}

void Graph::Masque_Conflit(
    const std::string& nation1,
    const std::string& nation2
) {
    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {

            std::string nationI =
                PlanetesList_.at(i).GetNation();

            std::string nationJ =
                PlanetesList_.at(j).GetNation();

            if (
                (nationI == nation1 && nationJ == nation2)
                ||
                (nationI == nation2 && nationJ == nation1)
            ) {
                Mask.at(i).at(j) = INFINITY;
            }
        }
    }
}


ResultatChemin Graph::Dijkstra(int depart, int arrivee) {
    //init
    this->depart = depart;
    this->arivee = arrivee;
    vector<double> dist;
    dist.assign(n, INFINITY);
    dist[depart] = 0;
    vector<bool> visited;
    visited.assign(n, false);
    vector<int> previous;
    previous.assign(n, -1);
    double NewDist;

    //run
    for (int etape = 0; etape < n; etape++) {
        double MinDist = INFINITY; 
        int u = -1;                
        for (int i = 0; i < n; i++) {

            if (visited[i] == false && dist[i] < MinDist) {
                MinDist = dist[i];
                u = i;
            }
        }
        if (u == arrivee || u == -1) {
            break;
        }
        visited[u] = true;

        for (int i = 0; i < n; i++) {
            if (!visited[i] && Mask[u][i] != INFINITY){
                NewDist = dist[u] + Mask[u][i];

                if (NewDist < dist[i]) {
                    dist[i] = NewDist;
                    previous[i] = u;
                }
            }
        }
    }
    ResultatChemin resultat;
    resultat.existe = (dist[arrivee] != INFINITY);
    resultat.poidsTotal = dist[arrivee];
    //Reconstruction du Chemin
    if (resultat.existe) {
        for (int current = arrivee; current != -1; current = previous[current]) {
            resultat.chemin.push_back(current);
        }
        std::reverse(resultat.chemin.begin(), resultat.chemin.end());
    }
    return resultat;
}

ResultatChemin Graph::DFS(int arrivee, int depart){
    this->depart = depart;
    this->arivee = arrivee;
    int current;
    vector<bool> visited(n, false);
    ResultatChemin resultat;
    resultat.existe = false;
    std::vector<int> pile;
    pile.push_back(depart);
    visited[depart] = true;

    while (!pile.empty()){
        current = pile.back();
        pile.pop_back();
        if (current == arrivee){
            resultat.existe = true;
            break;
        }
        for(int i = 0; i < n ; i++){
            if (!visited[i] && Mask[current][i] != INFINITY){
                pile.push_back(i);
                visited[i] = true;
                resultat.chemin.push_back(i);
            }
        } 

    }
    return resultat;
}

void Graph::Pathfile (ResultatChemin resultat){
    ofstream File("../Visualisation/chemin.txt");

    File << fixed << setprecision(2);

    if (!File.is_open()){
        cout << "Erreur lors de l'ouverture du fichier." << endl;
        return;
    }

    File << "ROUTE 2" << endl;
    File << "PLANETES Planetes_20_nations.txt" << endl;
    File << "VAISSEAU " << vaisseau.getModele() << " " << vaisseau.getCapacite() << endl;
    File << "DEPART " << PlanetesList_.at(this->depart).GetName() << endl;
    File << "ARRIVEE " << PlanetesList_.at(this->arivee).GetName() << endl;



    if (!resultat.existe) {
        cout << "pas de route trouvee" << endl;
        File << "CHEMIN 0" << endl;
        return;
    }


    File << "CHEMIN "<< resultat.chemin.size() << endl;
    double Fuel = 0.0;
    for (size_t i = 0 ; i < resultat.chemin.size() ; i++){
        double distance = 0.0;
        if (i <= 0){
            distance = 0.0;
            File << PlanetesList_.at(resultat.chemin[i]).GetName() << " " << distance << " 0.00" << endl;
        }
        else{
            distance = Matrix_.at(resultat.chemin[i]).at(resultat.chemin[i-1]);
            Fuel = Fuel + distance * PlanetesList_.at(resultat.chemin[i-1]).FuelPrice();
            File << PlanetesList_.at(resultat.chemin[i]).GetName() << " " << distance << " " << distance * PlanetesList_.at(resultat.chemin[i-1]).FuelPrice() << endl;
        }
    }
    if (resultat.chemin.size() >= 2) {
        File << "TOTAL " << resultat.poidsTotal << " " << Fuel << " " << resultat.chemin.size() - 2 <<endl;
    }
    else {
        File << "TOTAL " << resultat.poidsTotal << " " << Fuel << " 0" <<endl;
    }

}

