// include libraries here
#include <iostream>
#include <string>
#include "graph.h"


int main(){
    
    int a{};
    int b{};
    double d{};
    double s{};
    double A{};
    graph Graph;
    std::string input;
    std::string param;
    while (1){
        std::cin >> input;
        if(input == "insert"){
            std::cin >> a;
            std::cin >> b;
            std::cin >> d;
            std::cin >> s;
            Graph.insert(a, b, d, s);
            std::cout << "success\n";
        }else if(input == "load"){
            std::cin >> param;
            Graph.load(param);
        }else if(input == "traffic"){
            std::cin >> a;
            std::cin >> b;
            std::cin >> A;
            bool res{Graph.traffic(a, b, A)};
            if(res){
                std::cout << "success\n";
            }else{
                std::cout << "failure\n";
            }
        }else if(input == "update"){
            std::cin >> param;
            Graph.update(param);
        }else if(input == "print"){
            std::cin >> a;
            Graph.print(a);
        }else if(input == "delete"){
            std::cin >> a;
            Graph.del(a);
        }else if(input == "path"){
            std::cin >> a;
            std::cin >> b;
            std::unordered_map<int, int> prev;
            std::vector<double> res = Graph.dijkstra(Graph, a, b, prev);
            if(res[0] == -1){
                std::cout << "failure\n";
            }else{
                Graph.print_path(a, b, prev);
            }

        }else if(input == "lowest"){
            std::cin >> a;
            std::cin >> b;
            double res{Graph.lowest(Graph, a, b)};
            if(res != -1){
                std::cout << res << "\n";
            }else{
                std::cout << "failure\n";
            }
            
        }else if(input == "exit"){
            break;
        }else{
            continue;
        }
    }
    return 0;
}
