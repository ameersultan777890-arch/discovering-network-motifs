#ifndef TRIAD_H
#define TRIAD_H
#include "graph.h"
#include <array>
using Counts = std::array<long long,13>;
int triad_class(int a, int b, int c, const std::set<Edge>& edges);
Counts countTriads(const Graph& g);
#endif
