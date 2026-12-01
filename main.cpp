
#include "graph.h"
#include "triad.h"
#include "randomize.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <filesystem>
using namespace std;

static void describe(ostream& out, const Profile& p, int dept, char name) {
    out << "Department " << name << " (ID " << dept << "): ";
    const char* names[] = {"one sender to two receivers", "two-step directed chain", "mutual pair with an outgoing link", "two senders to one receiver", "transitive directed triangle", "mutual pair plus two links to a third", "mutual pair with an incoming link", "two mutual pairs", "directed cycle", "mutual pair in a directed cycle", "mutual pair plus two incoming links", "two mutual pairs and one directed link", "fully reciprocal triangle"};
    bool found = false;
    for (int k=0;k<13;k++) if (p.z[k]>2 || p.z[k]<-2) {
        if (found) out << "; ";
        out << "class " << k+1 << " (" << names[k] << ", " << status(p.z[k]) << ", Z=" << p.z[k] << ")";
        found=true;
    }
    if (!found) out << "no classes cross the significance thresholds";
    out << ". ";
}

int main(int argc, char** argv) {
    try {
        string edgesFile = argc>1 ? argv[1] : "data/email-Eu-core.txt";
        string labelsFile = argc>2 ? argv[2] : "data/email-Eu-core-department-labels.txt";
        string output = argc>3 ? argv[3] : "results";
        Parameters p = getParameters();
        auto labels = loadLabels(labelsFile);
        auto edges = loadEdges(edgesFile,labels);
        auto top = rankDepartments(labels,edges);
        int idA=top[p.i].first, idB=top[p.j].first;
        Graph a=departmentGraph(idA,labels,edges), b=departmentGraph(idB,labels,edges);
        filesystem::create_directories(output);
        ofstream report(output+"/parameters.txt");
        if (!report) throw runtime_error("Cannot write parameters");
        auto print = [&](ostream& out) {
            out << "R: " << p.R << "\nPair number: " << p.pairNumber << "\nIndices: " << p.i << ", " << p.j
                << "\nSamples per department: " << p.samples << "\nSwap multiplier: " << p.multiplier << "\nSeed: " << p.seed
                << "\nCleaned nodes: " << labels.size() << "\nCleaned edges: " << edges.size() << "\n\nTop-20 (index, department, internal edges):\n";
            for (int k=0;k<20;k++) out << k << "  " << top[k].first << "  " << top[k].second << '\n';
            out << "\nA: ID " << idA << ", nodes " << a.nodes.size() << ", edges " << a.edges.size() << ", attempts " << 1LL*p.multiplier*a.edges.size() << '\n';
            out << "B: ID " << idB << ", nodes " << b.nodes.size() << ", edges " << b.edges.size() << ", attempts " << 1LL*p.multiplier*b.edges.size() << '\n';
        };
        print(cout); print(report);
        mt19937 rng(p.seed);
        Profile A=analyze(a,p.samples,p.multiplier,rng);
        Profile B=analyze(b,p.samples,p.multiplier,rng);
        cout << "Degree assertions passed for all " << 2*p.samples << " random graphs (assertions enabled).\n";
        report << "Degree assertions passed for all " << 2*p.samples << " random graphs (assertions enabled).\n";
        ofstream csv(output+"/motifs.csv");
        if (!csv) throw runtime_error("Cannot write CSV");
        csv << "class,department_A,department_B,count_A,count_B,mean_A,mean_B,sd_A,sd_B,z_A,z_B,status_A,status_B\n";
        csv << setprecision(17);
        cout << fixed << setprecision(3) << "\nClass  Count A  Count B     Z A       Z B      Status A / B\n";
        for (int k=0;k<13;k++) {
            cout << setw(5)<<k+1<<setw(9)<<A.real[k]<<setw(9)<<B.real[k]<<setw(10)<<A.z[k]<<setw(10)<<B.z[k]<<"  "<<status(A.z[k])<<" / "<<status(B.z[k])<<'\n';
            csv << k+1<<','<<idA<<','<<idB<<','<<A.real[k]<<','<<B.real[k]<<','<<A.mean[k]<<','<<B.mean[k]<<','<<A.sd[k]<<','<<B.sd[k]<<','<<A.z[k]<<','<<B.z[k]<<','<<status(A.z[k])<<','<<status(B.z[k])<<'\n';
        }
        ofstream comparison(output+"/comparison.txt");
        if (!comparison) throw runtime_error("Cannot write comparison");
        auto compare = [&](ostream& out) {
            out << fixed << setprecision(3);
            describe(out,A,idA,'A'); describe(out,B,idB,'B');
            int different=0;
            for (int k=1;k<13;k++) if (abs(A.z[k]-B.z[k]) > abs(A.z[different]-B.z[different])) different=k;
            out << "The largest absolute Z-score difference is class " << different+1 << " (A=" << A.z[different] << ", B=" << B.z[different] << "). These are differences relative to each department's degree-preserving baseline, not evidence of individual roles or causation.\n";
        };
        compare(cout); compare(comparison);
    } catch (const exception& e) { cerr << "Error: " << e.what() << '\n'; return 1; }
}
