# Rapport Soutenance Detaille - Heat Diffusion HPC

Date: 2026-04-06  
Projet: Parallel Stencil-Based Heat Diffusion Solver  
Contexte: campagne locale sous Windows (MSYS2 UCRT64) pour validation de fondation avant campagne cluster

## 1. Resume executif (a dire en 30-45 secondes)
1. Le solveur est numeriquement correct sur les cas controles: tests unitaires OK, coherence `seq vs omp` avec erreurs nulles sur le cas de reference exporte.
2. Sur le cas principal `2048x2048, 600 steps`, OpenMP accelere le calcul mais de facon moderee: meilleur point `8 threads`, speedup `1.188x` et `611.97 MLUPS`.
3. Le comportement observe est coherent avec un noyau stencil majoritairement limite par la bande passante memoire.
4. Les solveurs MPI et hybride sont implementes et executes en `ranks=1`; le multi-ranks local Windows est limite par le launcher `mpiexec` (probleme environnemental local), ce qui renforce la necessite de la campagne finale sur cluster Linux/SLURM.

## 2. Objectifs techniques de la campagne
Cette campagne avait 4 objectifs operationnels:
1. Verifier la correction fonctionnelle de l'infrastructure (grille, BC, validation, init, parsing).
2. Verifier la correction numerique du noyau parallelise OpenMP par comparaison de champ complet avec le sequentiel.
3. Quantifier les performances de base du noyau stencil pour une grille realiste > 1024 et > 500 steps.
4. Evaluer la sensibilite de performance aux conditions aux limites et aux conditions initiales.

## 3. Rappel du modele numerique
Equation continue:
1. `dT/dt = alpha * (d2T/dx2 + d2T/dy2)`.

Discretisation explicite (Euler + stencil 5 points):
1. `T_new(i,j) = T_old(i,j) + cx*(N + S - 2*C) + cy*(W + E - 2*C)`.
2. Avec `cx = alpha*dt/dx^2`, `cy = alpha*dt/dy^2`.
3. Cas isotrope `dx = dy = h`: `T_new = C + factor*(N+S+W+E-4*C)`, `factor = alpha*dt/h^2`.

Stabilite:
1. `dt <= 1 / (2*alpha*(1/dx^2 + 1/dy^2))`.
2. Si `dt` non fourni: choix automatique prudent `dt = 0.9 * dt_limit`.

Hypotheses de calcul:
1. Mise a jour sur points interieurs uniquement.
2. Conditions aux limites reappliquees a chaque iteration.
3. Double buffering strict: lecture `old`, ecriture `new`, puis `swap`.

## 4. Architecture logicielle testee
Modules importants mobilises pendant les tests:
1. `Grid2D` contigue en row-major, indexation `operator(i,j)`.
2. `boundary` centralise Dirichlet / Neumann.
3. `sequential_solver` et `openmp_solver` implementes avec logique identique.
4. `mpi_solver` et `hybrid_solver` implementes avec decomposition 1D et halos.
5. `io` pour affichage console structure + CSV.

Bonnes pratiques appliquees:
1. Separation claire des responsabilites (par module).
2. Instrumentation `total_time` et `compute_time`.
3. CSV standardise pour exploitation future.
4. Scripts de lancement coherents sur tous les modes.

## 5. Protocole experimental
### 5.1 Environnement
1. OS: Windows.
2. Toolchain: MSYS2 UCRT64 (`g++`, `mpic++`).
3. OpenMP: `schedule(static)`.
4. MPI runtime: MS-MPI (limitations multi-ranks observees localement).

### 5.2 Jeux d'essais
Campagne principale (performance):
1. `Nx=2048`, `Ny=2048`, `steps=600`, `init=gaussian`, `bc=dirichlet`.
2. Modes: `seq(1)`, `omp(1/2/4/8)`.

Campagne sensibilite:
1. `Nx=1024`, `Ny=1024`, `steps=550`.
2. Variantes BC/init en seq et omp(4).

Campagne coherence numerique:
1. `Nx=512`, `Ny=512`, `steps=300`, `init=gaussian`, `bc=neumann`.
2. Export des champs `seq` et `omp` puis comparaison point a point.

### 5.3 Metriques
1. `compute_time_sec` (temps noyau principal).
2. `total_time_sec` (setup + noyau + fin).
3. `MLUPS = ((Nx-2)*(Ny-2)*steps) / compute_time / 1e6`.
4. `speedup = T_seq / T_parallel`.
5. `efficacite = speedup / nb_threads`.
6. Erreur numerique: `max_abs`, `L2_abs`, `L2_rel`.

## 6. Resultats de validation
### 6.1 Tests unitaires et integration
1. `test_grid`: OK.
2. `test_boundary`: OK.
3. `test_validation`: OK.
4. `test_small_reference`: OK.

### 6.2 Coherence seq vs omp
Cas: `512x512`, `300 steps`, `gaussian + neumann`.
1. `MAX_ABS_DIFF = 0.0000000000000000e+00`.
2. `L2_ABS = 0.0000000000000000e+00`.
3. `L2_REL = 0.0000000000000000e+00`.

Interpretation:
1. A precision machine pres, les champs finaux correspondent sur ce cas.
2. Le schema parallelise ne modifie pas la physique numerique dans ce protocole.

## 7. Resultats de performance (campagne principale)
Donnees extraites de `results/perf_campaign.csv`:

| Mode | Threads | Compute time (s) | MLUPS | Speedup vs seq | Efficacite |
|---|---:|---:|---:|---:|---:|
| seq | 1 | 4.876366 | 515.070 | 1.000 | 1.000 |
| omp | 1 | 5.729947 | 438.341 | 0.851 | 0.851 |
| omp | 2 | 4.930859 | 509.378 | 0.989 | 0.494 |
| omp | 4 | 4.188864 | 599.606 | 1.164 | 0.291 |
| omp | 8 | 4.104251 | 611.968 | 1.188 | 0.149 |

Observations factuelles:
1. `omp(1)` plus lent que `seq(1)` (surcout runtime + overhead parallel region).
2. Gain net a partir de 4 threads.
3. Plateau 4 -> 8 threads (gain marginal faible).

## 8. Analyse technique des performances
### 8.1 Pourquoi le scaling plafonne
1. Le stencil 5 points est classiquement memory-bound.
2. Intensite arithmetique faible (ordre de grandeur ~ `7 FLOPs / 48 bytes` = `0.146 FLOP/byte`, estimation classique).
3. Le debit memoire devient le facteur limitant avant saturation complete des unites de calcul.

### 8.2 Lecture par metrique
1. MLUPS monte de `515` a `612` entre seq et omp(8), soit ~`+18.8%`.
2. Efficacite parallele chute (`0.494` a 2 threads, `0.149` a 8 threads), ce qui confirme une loi de rendement decroissant.
3. `total_time` et `compute_time` restent proches, indiquant que le noyau domine bien le temps global sur gros cas.

### 8.3 Consequence pratique
1. Le noyau est deja correct et raisonnablement rapide.
2. Le prochain levier majeur n'est pas "plus de threads" seul, mais l'optimisation memoire + affinite + architecture cluster.

## 9. Sensibilite BC / initialisation
Donnees extraites de `results/sensitivity_campaign.csv`.

### 9.1 Sequentiel (1024x1024, 550 steps)
1. Gaussian + Dirichlet: `0.870198 s` (`660.156 MLUPS`).
2. Gaussian + Neumann: `1.042266 s` (`551.171 MLUPS`), soit `+19.77%` en temps.
3. Random + Dirichlet: `0.962756 s` (`596.689 MLUPS`), soit `+10.64%` en temps.

### 9.2 OpenMP 4 threads
1. Gaussian + Dirichlet: `0.712203 s` (`806.604 MLUPS`).
2. Gaussian + Neumann: `0.717376 s` (`800.788 MLUPS`), soit `+0.73%`.
3. Random + Dirichlet: `0.725463 s` (`791.862 MLUPS`), soit `+1.86%`.

Interpretation:
1. La variabilite OMP est faible entre variantes sur cette serie.
2. La variabilite seq est plus forte sur cette campagne locale et doit etre confirmee statistiquement (repetitions, mediane).

## 10. MPI et hybride: etat et limites
Etat logiciel:
1. Les solveurs MPI/hybride sont implementes (decomposition 1D, halos non bloquants, gather final).
2. Les executions `ranks=1` passent.

Limite locale:
1. `mpiexec -n 2+` echoue localement avec `Access denied` pendant la redirection des pipes stdout/stderr.
2. Le probleme est environnemental (launcher/runtime local Windows), pas algorithmique sur le noyau.

Impact soutenance:
1. Le code est pret pour tests multi-ranks sur environnement cible HPC Linux/SLURM.
2. Les conclusions de scaling distribue seront produites dans la phase cluster.

## 11. Qualite scientifique: ce qui est solide vs ce qui reste a consolider
Solide des maintenant:
1. Correctness logicielle (tests).
2. Correctness numerique seq/omp (champ complet compare).
3. Infrastructure reproductible (scripts + CSV + affichage structure).

A consolider pour publication/soutenance finale:
1. Repetitions statistiques (>=5 runs/point).
2. Controle d'affinite CPU.
3. Profilage hardware et attribution des goulots d'etranglement.
4. Vrais essais MPI/hybride sur cluster Linux.

## 12. Plan d'amelioration priorise (actionnable)
Priorite 1 - Methodologie de mesure:
1. Executer chaque point 5 fois.
2. Reporter mediane, min, max, ecart-type.
3. Exclure warm-up ou documenter clairement son inclusion.

Priorite 2 - OpenMP:
1. Fixer `OMP_PROC_BIND=true`, `OMP_PLACES=cores`.
2. Tester `schedule(static,chunk)` vs `dynamic` vs `guided` a charge identique.
3. Evaluer impact du chunk sur la stabilite temporelle.

Priorite 3 - Memoire:
1. Mesurer bande passante effective (si outils dispo).
2. Etudier opportunites de blocking/tuilage simple.
3. Verifier alignement et vectorisation auto (`-O3`, rapport compilateur).

Priorite 4 - MPI/hybride sur cluster:
1. Strong scaling fixe.
2. Weak scaling a charge/rank constante.
3. Cartographier cout communication vs calcul.

## 13. Script oral de soutenance (2-3 minutes)
1. "Nous avons d'abord valide la correction logicielle et numerique: tous les tests passent, et seq/omp donnent le meme champ sur le cas de reference."
2. "Ensuite, nous avons mesure la performance sur un cas representatif 2048x2048, 600 pas. OpenMP accelere jusqu'a 1.188x a 8 threads, avec un plateau coherent pour un stencil memory-bound."
3. "Le code MPI/hybride est implement et valide en ranks=1; le multi-ranks local est limite par l'environnement Windows. La suite du travail consiste a executer les campagnes distribuees sur cluster Linux pour les resultats finaux de scaling."
4. "Notre conclusion: la base est robuste et defendable, et le plan d'optimisation est clairement trace pour la prochaine phase."

## 14. Annexes - fichiers de preuve
1. Resultats performance: `results/perf_campaign.csv`.
2. Resultats sensibilite: `results/sensitivity_campaign.csv`.
3. Resultats coherence perf: `results/consistency_perf.csv`.
4. Champs compares: `results/field_seq.csv` et `results/field_omp.csv`.
5. Rapport de campagne: `docs/rapport_tests_2026-04-06.md`.
