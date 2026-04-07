# Rapport de Tests HPC - Heat Diffusion (2026-04-06)

## 1) Resume executif
- Les tests de base et d'integration passent.
- La coherence numerique `seq` vs `omp` est excellente (difference nulle observee sur le cas de reference mesure).
- Sur le cas principal `2048x2048, 600 steps`, OpenMP accelere mais modestement (`1.19x` a 8 threads vs seq).
- Les executables `mpi` et `hybrid` fonctionnent en mode `ranks=1`.
- Le lancement multi-ranks Windows via `mpiexec` reste bloque dans cette session (`Access denied` sur la redirection de pipes de sortie).

## 2) Environnement et protocole
- Date: 2026-04-06
- Mode d'execution: Windows + MSYS2 UCRT64
- Compilateur: g++/mpic++ (MSYS2)
- Mode OpenMP: `schedule(static)`
- Donnees brutes:
  - `results/perf_campaign.csv`
  - `results/sensitivity_campaign.csv`
  - `results/consistency_perf.csv`
  - `results/field_seq.csv`
  - `results/field_omp.csv`

## 3) Validation fonctionnelle
### 3.1 Tests unitaires / integration
- `test_grid`: OK
- `test_boundary`: OK
- `test_validation`: OK
- `test_small_reference`: OK

### 3.2 Coherence numerique seq vs omp
Cas: `512x512`, `300 steps`, `init=gaussian`, `bc=neumann`.
- `MAX_ABS_DIFF = 0.0000000000000000e+00`
- `L2_ABS      = 0.0000000000000000e+00`
- `L2_REL      = 0.0000000000000000e+00`

Conclusion: coherente numeriquement sur le cas teste.

## 4) Resultats performance (campagne principale)
Cas principal: `Nx=2048`, `Ny=2048`, `steps=600`, `init=gaussian`, `bc=dirichlet`.

| Mode | Threads | Compute time (s) | MLUPS | Speedup vs seq | Efficacite parallele |
|---|---:|---:|---:|---:|---:|
| seq | 1 | 4.876366 | 515.070 | 1.000 | 1.000 |
| omp | 1 | 5.729947 | 438.341 | 0.851 | 0.851 |
| omp | 2 | 4.930859 | 509.378 | 0.989 | 0.494 |
| omp | 4 | 4.188864 | 599.606 | 1.164 | 0.291 |
| omp | 8 | 4.104251 | 611.968 | 1.188 | 0.149 |

### Lecture
- Gain maximal observe: `1.188x` a 8 threads.
- Rendement parallele chute rapidement (comportement typique d'un kernel memory-bound + overhead runtime + affinite non fixe).
- `omp(1)` plus lent que `seq` (surcout runtime OpenMP attendu).

## 5) Sensibilite BC / initialisation
Cas: `1024x1024`, `550 steps`, comparaison de variantes.

### 5.1 Sequentiel
- Gaussian + Dirichlet: `0.870198 s`, `660.156 MLUPS`
- Gaussian + Neumann: `1.042266 s` (**+19.77%**)
- Random + Dirichlet: `0.962756 s` (**+10.64%**)

### 5.2 OpenMP (4 threads)
- Gaussian + Dirichlet: `0.712203 s`, `806.604 MLUPS`
- Gaussian + Neumann: `0.717376 s` (**+0.73%**)
- Random + Dirichlet: `0.725463 s` (**+1.86%**)

### Lecture
- En OMP, l'impact BC/init est faible (variation < 2%).
- En seq, la variation est plus marquee sur ce run; a confirmer avec repetitions (bruit systeme, frequence CPU, charge fond).

## 6) MPI / Hybride
- `mpi` et `hybrid` executes avec succes en `ranks=1` (moteur de calcul valide).
- Echec multi-ranks local Windows observe:
  - `mpiexec -n 2 ...` -> `Access denied` pendant la creation des pipes de redirection stdout/stderr.
- Ce point est lie a l'environnement local et non au noyau numerique.

## 7) Conclusions techniques
1. Base numerique stable: validation seq/omp OK.
2. OpenMP accelere, mais le gain est limite sur le cas principal actuel.
3. Le projet est pret pour une campagne cluster Linux (SLURM) qui donnera des mesures plus fiables de scaling.

## 8) Recommandations immediates (priorite)
1. Faire 5 repetitions par point et reporter mediane + ecart-type.
2. Fixer l'affinite threads (`OMP_PROC_BIND=true`, `OMP_PLACES=cores`).
3. Tester `schedule(static,chunk)` et comparer avec `guided`.
4. Ajouter instrumentation hardware (perf/VTune/LIKWID selon plateforme).
5. Executer la vraie campagne MPI/hybride sur cluster Linux (ou VM Linux) pour valider le multi-ranks.

## 9) Commandes utiles
- Campagne principale: `run_sequential.ps1` puis `run_openmp.ps1 -Threads 1/2/4/8`
- Sensibilite: variantes `-Bc` et `-Init`
- Coherence champ: `--field-output` sur seq et omp puis comparaison numerique.
