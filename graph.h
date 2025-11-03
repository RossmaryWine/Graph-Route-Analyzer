#include <iostream>
#include <unordered_map>
#include <vector>

class graph{
    private:
        class edge{
            public:
                double d, s;
                double A;
                edge(double d = 0.0, double s = 0.0, double A = 1.0);
                double T(){return d /(s * A);};
        };
        std::unordered_map<int, std::unordered_map<int, edge>>g;

    public:
        graph();
        ~graph();
        void insert(int a, int b, double d, double s);
        void load(std::string filename);
        bool traffic(int a, int b, double A);
        void update(std::string filename);
        void print(int a);
        void del(int a);
        void Dijkstra_pathfind(int a, int b);
        void exit();
        std::vector<double> dijkstra(graph& g, int source, int destination, std::unordered_map<int, int>& prev);
        //std::unordered_map<int, std::unordered_map<int, edge>>& get_graph();
        std::unordered_map<int, std::unordered_map<int, edge>>& get_graph() {
        return g;
        }
        void print_path(int source, int destination, const std::unordered_map<int, int>& prev);
        double lowest(graph& g, int source, int destination);
        void helper2();
        void helper3();
};
