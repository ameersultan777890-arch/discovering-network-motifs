#ifndef RANDOMIZE_H
#define RANDOMIZE_H
#include "triad.h"
#include <random>
struct Profile {
    Counts real{};
    std::array<double,13> mean{}, sd{}, z{};
};
Graph randomize(const Graph& original, long long attempts, std::mt19937& rng);
Graph randomize(const Graph& original, long long attempts, unsigned seed);
Profile analyze(const Graph& g, int samples, int multiplier, std::mt19937& rng);
std::string status(double z);
#endif
