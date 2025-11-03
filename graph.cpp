#include "graph.h"
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <queue>
#include <stack>

 graph::graph(){

}

graph::~graph(){

}
graph::edge::edge(double d, double s, double A){
    this->d = d;
    this->s = s;
    this->A = A;
}

void graph::insert(int a, int b, double d, double s){
    g[a][b].d = d;
    g[a][b].s = s;
    g[b][a].d = d;
    g[b][a].s = s;
}

void graph::load(std::string filename){
     
        std::ifstream myfile;
        myfile.open(filename);
        std::string block{};
        if(myfile.is_open()){
            int num{};
            while (std::getline(myfile, block))
            {
                std::stringstream ss(block);
                int a, b;
                double d, s;
                ss >> a >> b >> d >> s;

                insert(a, b, d, s);
            }
            std::cout << "success\n";
        }
      myfile.close();
}

bool graph::traffic(int a, int b, double A){
    if(g.find(a) != g.end()){
        if(g[a].find(b) != g[a].end()){
            g[a][b].A = A;
            g[b][a].A = A;
            return true;
        }
    }
    return false;
}

void graph::update(std::string filename){
      std::ifstream myfile;
      int count;
        myfile.open(filename);
        std::string block{};
        if(myfile.is_open()){
            int num{};
            while (std::getline(myfile, block))
            {
                std::stringstream ss(block);
                int a, b;
                double A;
                bool yes{};
                ss >> a >> b >> A;

                yes = traffic(a, b, A);
                if(yes){
                    count++;
                }
            }
            if(count != 0){
                std::cout << "success\n";
            }else{
                std::cout << "failure\n";
            } 
        }
      myfile.close();
}

void graph::print(int a){
    if(g.find(a) == g.end()){
        std::cout << " failure\n";
        return;
    }

    for(auto &p : g[a]){
        std::cout << p.first << " ";
    }
    std::cout << "\n";
}

void graph::del(int a){
    if(g.find(a) != g.end()){
    
    for(auto &p : g[a]){
        g[p.first].erase(a);
    }

        g.erase(a);
        std::cout << "success\n";
    }else{
        std::cout << "failure\n";
    }
}

std::vector<double> graph::dijkstra(graph& g, int source, int destination, std::unordered_map<int, int>& prev) { // done by the help of chatgpt 3.5
    std::unordered_map<int, std::unordered_map<int, edge>>& edges = g.get_graph();
    std::unordered_map<int, double> shortest_distances;
    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;

    if(edges.find(source) == edges.end() || edges.find(destination) == edges.end()){
        return {-1}; // if one of the vertices don't exist
    }
    
    shortest_distances[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int current_vertex = pq.top().second;
        double current_distance = pq.top().first;
        pq.pop();

        if (current_vertex == destination){
            break;
        }

        if (current_distance > shortest_distances[current_vertex])
             continue;

        for (auto &[next_vertex, edge_data] : edges[current_vertex]) {
            double edge_time = edge_data.T();
            if (!shortest_distances.count(next_vertex) || current_distance + edge_time < shortest_distances[next_vertex]) {
                shortest_distances[next_vertex] = current_distance + edge_time;
                pq.push({shortest_distances[next_vertex], next_vertex});

                prev[next_vertex] = current_vertex;
            }
        }
    }

    if (shortest_distances.count(destination))
        return {shortest_distances[destination]};
    else
        return {-1}; // If destination is unreachable
}

void graph::print_path(int source, int destination, const std::unordered_map<int, int>& prev) {
    // Check if destination is unreachable from the source
    if (prev.find(destination) == prev.end()) {
        return;
    }

    std::stack<int> path;
    int current_vertex = destination;

    // Push vertices onto the stack until we reach the source vertex
    while (current_vertex != source) {
        if(g[current_vertex][prev.at(current_vertex)].A != 0.0){
            path.push(current_vertex);
            current_vertex = prev.at(current_vertex);
        }else{
            std::cout << "failure\n";
            return;
        }
    }
    path.push(source);

    // Print the vertices in the shortest path
    while (!path.empty()) {
        std::cout << path.top() << " ";
        path.pop();
    }
    std::cout << std::endl;
}

double graph::lowest(graph& g, int source, int destination) {
    std::unordered_map<int, int> no;
    std::vector<double> distances = dijkstra(g, source, destination, no);

    if (distances[0] == -1) {
        return -1;
    }

    return distances[0];
}
