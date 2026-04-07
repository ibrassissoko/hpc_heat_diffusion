import csv, math
from pathlib import Path
seq_path = Path('results/field_seq.csv')
omp_path = Path('results/field_omp.csv')
max_abs = 0.0
sum_sq = 0.0
sum_ref = 0.0
count = 0
with seq_path.open() as f1, omp_path.open() as f2:
    r1 = csv.DictReader(f1)
    r2 = csv.DictReader(f2)
    for a,b in zip(r1,r2):
        t1 = float(a['T']); t2 = float(b['T'])
        d = abs(t1-t2)
        if d > max_abs: max_abs = d
        sum_sq += (t1-t2)*(t1-t2)
        sum_ref += t1*t1
        count += 1
l2 = math.sqrt(sum_sq / max(count,1))
rel_l2 = math.sqrt(sum_sq / max(sum_ref,1e-300))
print(f'COUNT={count}')
print(f'MAX_ABS_DIFF={max_abs:.16e}')
print(f'L2_ABS={l2:.16e}')
print(f'L2_REL={rel_l2:.16e}')
