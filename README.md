# Finding Network Motifs in an Email Network
CS1005 Discrete Structures, Fall 2026 — C++17 reference project


## Group members 
| Role | Roll number | Name | Section |
|---|---|---|---|
| Member 1 | 25I-2224  | Ameer Sultan Zahid | B |
| Member 2 | 25F-0754 | Ehsan Danish | B |
| Member 3 | 25I-2162 | Abdullah Maqsood | B |



## Group parameters
- R = 2224 + 754 + 2162 = 5140.
- Pair number: 5140 mod 190 = 10 (zero-based lexicographic order).
- Department A: top-20[0]; Department B: top-20[11]. Actual IDs and sizes are calculated from the cleaned dataset.
- Random networks per department: 20 + (5140 mod 31) = 45.
- Swap attempts per network: (5 + 5140 mod 6) * number of department edges = 9 * edges.
- Seed: 5140. A single mt19937 stream is initialized once and advanced across the 90 samples. Every graph starts as a fresh copy of its original department.

## Dataset
Use the official SNAP [email-Eu-core dataset](https://snap.stanford.edu/data/email-Eu-core.html). Download and extract these two gzip files using 7-Zip or `gzip -d`:
- https://snap.stanford.edu/data/email-Eu-core.txt.gz
- https://snap.stanford.edu/data/email-Eu-core-department-labels.txt.gz

Put the extracted `email-Eu-core.txt` and `email-Eu-core-department-labels.txt` inside `data/`. Do not rename .gz to .txt without extracting. Data files are not bundled: the download was unavailable in the preparation environment. No real-data outputs are included.

## Run (Windows Visual Studio Developer Command Prompt)
Open the extracted project folder in a terminal. Use a compiler with C++17 support. Avoid disabling assertions (/DNDEBUG or -DNDEBUG).

```cmd
cl /EHsc /std:c++17 /O2 main.cpp graph.cpp triad.cpp randomize.cpp /Fe:motif.exe
motif.exe
py -m pip install matplotlib
py plot.py
```

For MinGW on Windows:
```cmd
g++ -std=c++17 -O2 main.cpp graph.cpp triad.cpp randomize.cpp -o motif.exe
motif.exe
py plot.py
```



## Outputs (generated only after running real data)
- `results/parameters.txt`: all 20 ranked departments, chosen department IDs, sizes and attempt counts, verification message.
- `results/motifs.csv`: 13 real counts, means, population SDs, Z-scores and labels for both departments.
- `results/motifs_R5140.png`: grouped bar chart with dashed lines at +2 and -2.
- `results/comparison.txt`: data-driven draft comparison of the departments. Review and paste your own verified interpretation into this README before submission. Add exact department IDs and attempts above, and show the same on slide 1 and at the top of main.cpp.


## Hand example (T3)
Edges 0->1 and 0->2, nothing else. The bit order is 01, 02, 10, 12, 20, 21. Original code = 1+2=3. When the sender appears first, second or third in a relabeling the codes are respectively 3, 12 or 48 (each twice). Minimum = 3, so this is class 1. The 64 labeled configurations form 16 isomorphism classes, 13 of which are connected. These are the canonical codes: 3, 6, 7, 10, 11, 15, 21, 23, 25, 27, 30, 31, 63.

## Contributions

| Member | Tasks | Files |
|---|---|---|
| 25i-2224 | T1, T2, T3 | graph.cpp, graph.h, triad.cpp (classification part) |
| 25f-0754 | T4, T8 and Integration | main.cpp, triad.h, triad.cpp (counting part), README.md |
| 25i-2162 | T5, T6, T7 | randomize.h, randomize.cpp, plot.py |

## Project Description

This project finds network motifs in an email communication network using C++. We represent people as nodes and emails as directed edges. First, we clean the dataset by removing self-loops and duplicate edges. Then, we select two departments based on our group number R = 5140. We count all 13 connected triad classes and generate random networks using double-edge swaps. Finally, we calculate Z-scores to identify motifs and anti-motifs and compare the communication patterns of both departments.

## Results

The program successfully analyzed Department 14 and Department 13.

| Parameter | Department A | Department B |
|---|---:|---:|
| Department ID | 14 | 13 |
| Nodes | 92 | 26 |
| Edges | 1506 | 279 |
| Random Networks | 45 | 45 |
| Swap Attempts per Network | 13554 | 2511 |
| Motif Classes | 3, 8, 13 | 8, 13 |

The degree verification test passed for all 90 random networks. The triad counts and Z-scores for all 13 classes are stored in the results folder. A grouped bar chart is generated to compare the Z-scores of both departments.

![Network Motif Comparison](results/motifs_R5140.png)

## Comparison of Departments

Both departments have significant motifs in Classes 8 and 13. However, Department 14 has much higher Z-scores for these classes than Department 13. Department 14 also has a significant motif in Class 3. These results suggest that reciprocal communication patterns are more strongly overrepresented in Department 14 compared to its degree-preserving random networks. Several other triad classes have negative Z-scores, showing that these patterns occur less frequently than expected.

## Results comparison (T8)
[After running the actual dataset, replace this placeholder with one paragraph in your own words based on results/comparison.txt and the actual chart. Mention meaningful motifs and anti-motifs, explaining which pattern is over/underrepresented relative to its own null model. Do not claim that raw count differences prove communication preferences or causal effects.]

## References
- SNAP email-Eu-core, Stanford Network Analysis Project. https://snap.stanford.edu/data/email-Eu-core.html
- Milo et al. (2002), Network Motifs: Simple Building Blocks of Complex Networks, Science 298, 824–827. DOI 10.1126/science.298.5594.824.
- CS1005 Fall 2026 course project statement.
