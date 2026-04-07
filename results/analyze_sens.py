import csv
rows=list(csv.DictReader(open('results/sensitivity_campaign.csv')))
# by execution order
seq_g_dir=rows[0]
seq_g_neu=rows[1]
seq_r_dir=rows[2]
omp_g_dir=rows[3]
omp_g_neu=rows[4]
omp_r_dir=rows[5]

def pct(a,b):
    return (b-a)/a*100.0
print('SENSITIVITY')
print('seq gaussian dir time',seq_g_dir['time_sec'])
print('seq gaussian neu time',seq_g_neu['time_sec'],'delta_%',f"{pct(float(seq_g_dir['time_sec']),float(seq_g_neu['time_sec'])):.2f}")
print('seq random dir time',seq_r_dir['time_sec'],'delta_%',f"{pct(float(seq_g_dir['time_sec']),float(seq_r_dir['time_sec'])):.2f}")
print('omp4 gaussian dir time',omp_g_dir['time_sec'])
print('omp4 gaussian neu time',omp_g_neu['time_sec'],'delta_%',f"{pct(float(omp_g_dir['time_sec']),float(omp_g_neu['time_sec'])):.2f}")
print('omp4 random dir time',omp_r_dir['time_sec'],'delta_%',f"{pct(float(omp_g_dir['time_sec']),float(omp_r_dir['time_sec'])):.2f}")
sp=float(seq_g_dir['time_sec'])/float(omp_g_dir['time_sec'])
print('speedup omp4 vs seq (gaussian dir)',f"{sp:.3f}")
