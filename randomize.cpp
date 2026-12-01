#include "randomize.h"
#include <cassert>
#include <cmath>
#include <stdexcept>
using namespace std;


static map<int,Edge> degrees(const Graph& g) {
    map<int,Edge> d;
    for (int u : g.nodes) d[u] = {0,0};
    for (auto e : g.edges) { d[e.first].second++; d[e.second].first++; }
    return d;
}

Graph randomize(const Graph& original, long long attempts, mt19937& rng) {
    Graph g = original;
    set<Edge> present(g.edges.begin(),g.edges.end());
    if (g.edges.size() >= 2) {
        uniform_int_distribution<size_t> pick(0,g.edges.size()-1);
        for (long long t = 0; t < attempts; t++) {
            size_t i = pick(rng), j = pick(rng);
            if (i == j) continue;
            int a = g.edges[i].first, b = g.edges[i].second;
            int c = g.edges[j].first, d = g.edges[j].second;
            Edge x = {a,d}, y = {c,b};
            if (a == d || c == b || present.count(x) || present.count(y)) continue;
            present.erase(g.edges[i]);
            present.erase(g.edges[j]);
            g.edges[i] = x; g.edges[j] = y;
            present.insert(x); present.insert(y);
        }
    }
    assert(g.nodes == original.nodes);
    assert(g.edges.size() == original.edges.size());
    assert(present.size() == g.edges.size());
    for (auto e : g.edges) assert(e.first != e.second);
    assert(degrees(g) == degrees(original));
    return g;
}
Graph randomize(const Graph& g, long long attempts, unsigned seed) {
    mt19937 rng(seed);
    return randomize(g,attempts,rng);
}

Profile analyze(const Graph& g, int samples, int multiplier, mt19937& rng) {
    if (samples <= 0) throw runtime_error("Samples must be positive");
    Profile p;
    p.real = countTriads(g);
    vector<Counts> all;
    for (int i = 0; i < samples; i++) {
        Graph sample = randomize(g,1LL*multiplier*g.edges.size(),rng);
        all.push_back(countTriads(sample));
    }
    for (int k = 0; k < 13; k++) {
        for (auto c : all) p.mean[k] += c[k];
        p.mean[k] /= samples;
        double variance = 0;
        for (auto c : all) {
            double diff = c[k] - p.mean[k];
            variance += diff*diff;
        }
        p.sd[k] = sqrt(variance/samples);
        if (p.sd[k] != 0) p.z[k] = (p.real[k]-p.mean[k])/p.sd[k];
    }
    return p;
}
string status(double z) {
    if (z > 2) return "Motif";
    if (z < -2) return "Anti-motif";
    return "Neither";
}
