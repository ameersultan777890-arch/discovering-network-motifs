# Member 3: visualization only. All graph computation is in C++.
import csv
import sys
from pathlib import Path
import matplotlib.pyplot as plt
folder = Path(sys.argv[1]) if len(sys.argv)>1 else Path('results')
with (folder/'motifs.csv').open() as f:
    rows = list(csv.DictReader(f))
if len(rows)!=13:
    raise ValueError('Expected 13 triad classes')
x = [int(r['class']) for r in rows]
a = [float(r['z_A']) for r in rows]
b = [float(r['z_B']) for r in rows]
plt.figure(figsize=(11,5))
plt.bar([k-.19 for k in x],a,.38,label='A (department '+rows[0]['department_A']+')')
plt.bar([k+.19 for k in x],b,.38,label='B (department '+rows[0]['department_B']+')')
for threshold in [-2,2]:
    plt.axhline(threshold,linestyle='--',color='gray')
plt.xticks(x)
plt.xlabel('Triad class')
plt.ylabel('Z-score')
plt.title('Network motif comparison | R = 5140')
plt.legend()
plt.tight_layout()
plt.savefig(folder/'motifs_R5140.png',dpi=180)
