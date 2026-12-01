#include "triad.h"
#include <algorithm>
#include <cassert>
using namespace std;

int triad_class(int a, int b, int c, const set<Edge>& edges) {
    array<int,3> order = {a,b,c};
    sort(order.begin(),order.end());
    int best = 64;
    do {
        int code = 0;
        int bit = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i == j) continue;
                if (edges.count({order[i],order[j]})) code |= (1 << bit);
                bit++;
            }
        }
        best = min(best,code);
    } while (next_permutation(order.begin(),order.end()));
    const int codes[13] = {3,6,7,10,11,15,21,23,25,27,30,31,63};
    for (int i = 0; i < 13; i++) if (best == codes[i]) return i+1;
    return 0; // disconnected triad
}
