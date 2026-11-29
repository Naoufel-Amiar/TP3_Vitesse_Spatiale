#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include "../include/graph.h"


using namespace std;


Graph::Graph(std::vector<Planetes> planeteListFull) {
    PlanetesList_ = planeteListFull;
    n = PlanetesList_.size();
    Matrix_.assign(n, std::vector<int>(n, -1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Matrix_.at(i).at(j) = sqrt(pow(PlanetesList_.at(i).GetX() - PlanetesList_.at(j).GetX(), 2) + pow(PlanetesList_.at(i).GetY() - PlanetesList_.at(j).GetY(), 2));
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

ResultatChemin Graph::Dijkstra(int depart, int arrivee) {
    //init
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
            if (!visited[i] && Matrix_[u][i] != -1){
                NewDist = dist[u] + Matrix_[u][i];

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

