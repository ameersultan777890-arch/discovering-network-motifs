#ifndef GRAPH_H
#define GRAPH_H
#include <vector>
#include <map>
#include <set>
#include <utility>
#include <string>
using Edge = std::pair<int,int>;
struct Graph {
    std::vector<int> nodes; // includes isolated department members
    std::vector<Edge> edges;
};
struct Parameters {
    int R, pairNumber, i, j, samples, multiplier, seed;
};
Parameters getParameters();
std::map<int,int> loadLabels(const std::string& file);
std::vector<Edge> loadEdges(const std::string& file, const std::map<int,int>& labels);
std::vector<Edge> rankDepartments(const std::map<int,int>& labels, const std::vector<Edge>& edges);
Graph departmentGraph(int department, const std::map<int,int>& labels, const std::vector<Edge>& edges);
#endif
