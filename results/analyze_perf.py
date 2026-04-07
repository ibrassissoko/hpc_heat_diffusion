import csv
from pathlib import Path
p=Path('results/perf_campaign.csv')
rows=list(csv.DictReader(p.open()))
seq=[r for r in rows if r['mode']=='seq'][0]
seq_t=float(seq['time_sec'])
print('PERF_MAIN')
print('threads,time_s,mlups,speedup_vs_seq,parallel_efficiency')
for r in rows:
    if r['mode']!='omp':
        continue
    t=int(r['threads']); ts=float(r['time_sec']); ml=float(r['mlups'])
    sp=seq_t/ts
    eff=sp/t
    print(f"{t},{ts:.6f},{ml:.3f},{sp:.3f},{eff:.3f}")

p2=Path('results/consistency_perf.csv')
rows2=list(csv.DictReader(p2.open()))
seq2=[r for r in rows2 if r['mode']=='seq'][0]
omp2=[r for r in rows2 if r['mode']=='omp'][0]
sp=float(seq2['time_sec'])/float(omp2['time_sec'])
print('\nCONSISTENCY_PERF_SPEEDUP_8T',f"{sp:.3f}")
