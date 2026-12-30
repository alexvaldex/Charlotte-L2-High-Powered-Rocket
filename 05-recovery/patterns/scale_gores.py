"""Scale a gore table to a new canopy diameter. The canopy shape stays the same;
every length (S, width, vent, suspension lines) scales by new_d / old_d.
Usage: python3 scale_gores.py main_60in_12gore.csv 60 72"""
import csv, sys
src, old_d, new_d = sys.argv[1], float(sys.argv[2]), float(sys.argv[3])
k = new_d / old_d
rows = [r for r in csv.reader(l for l in open(src) if not l.startswith("#"))]
print("station,S_in,width_in")
for st, S, W in rows[1:]:
    print(f"{st},{float(S) * k:.2f},{float(W) * k:.2f}")
print(f"# scale {k:.4f}: multiply the vent, line length and hem by the same factor", file=sys.stderr)
