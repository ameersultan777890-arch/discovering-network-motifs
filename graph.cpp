#include "graph.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
using namespace std;

Parameters getParameters() {
    Parameters p{};
    p.R = 2224 + 754 + 2162;
    p.pairNumber = p.R % 190;
    p.samples = 20 + p.R % 31;
    p.multiplier = 5 + p.R % 6;
    p.seed = p.R;
    int index = 0;
    for (int i = 0; i < 20; i++) {
        for (int j = i+1; j < 20; j++) {
            if (index == p.pairNumber) { p.i = i; p.j = j; }
            index++;
        }
    }
    return p;
}

map<int,int> loadLabels(const string& file) {
    ifstream in(file);
    if (!in) throw runtime_error("Cannot open " + file);
    map<int,int> labels;
    string line;
    while (getline(in,line)) {
        istringstream row(line);
        row >> ws;
        if (row.eof() || row.peek() == '#') continue;
        int node, dept;
        if (!(row >> node >> dept)) throw runtime_error("Invalid label line");
        if (labels.count(node) && labels[node] != dept) throw runtime_error("Conflicting department labels");
        labels[node] = dept;
    }
    if (labels.empty()) throw runtime_error("No labels found");
    return labels;
}

vector<Edge> loadEdges(const string& file, const map<int,int>& labels) {
    ifstream in(file);
    if (!in) throw runtime_error("Cannot open " + file);
    set<Edge> unique;
    string line;
    while (getline(in,line)) {
        istringstream row(line);
        row >> ws;
        if (row.eof() || row.peek() == '#') continue;
        int u,v;
        if (!(row >> u >> v)) throw runtime_error("Invalid edge line");
        if (!labels.count(u) || !labels.count(v)) throw runtime_error("Unknown node in edges");
        if (u != v) unique.insert({u,v});
    }
    return vector<Edge>(unique.begin(),unique.end());
}

// Pairs in ranking: (department ID, internal edge count).
vector<Edge> rankDepartments(const map<int,int>& labels, const vector<Edge>& edges) {
    map<int,int> counts;
    for (auto entry : labels) counts[entry.second] = 0;
    for (auto e : edges) {
        int a = labels.at(e.first), b = labels.at(e.second);
        if (a == b) counts[a]++;
    }
    vector<Edge> ranking(counts.begin(),counts.end());
    sort(ranking.begin(),ranking.end(),[](Edge a, Edge b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    if (ranking.size() < 20) throw runtime_error("Dataset needs at least 20 departments");
    ranking.resize(20);
    return ranking;
}

Graph departmentGraph(int dept, const map<int,int>& labels, const vector<Edge>& edges) {
    Graph g;
    for (auto item : labels) if (item.second == dept) g.nodes.push_back(item.first);
    for (auto e : edges)
        if (labels.at(e.first) == dept && labels.at(e.second) == dept) g.edges.push_back(e);
    return g;
}
