# Rapport complet - Courbes par nombre de threads/coeurs

Date: 2026-05-10  
Projet: `hpc_heat_diffusion`  
Objet: ajout des courbes `seq`, `OpenMP`, `MPI` et `hybride` en fonction du nombre de threads, ranks ou coeurs.

## 1. Resume executif

Le projet dispose d'une base experimentale locale pour le cas principal `2048x2048`, `600 steps`, `gaussian`, `dirichlet`. Les mesures disponibles et verifiables couvrent le sequentiel et OpenMP. Les courbes MPI et hybride ajoutees dans la presentation sont donc des courbes cibles/protocole, destinees a etre remplacees par les futurs CSV cluster Linux/SLURM.

Resultat principal mesure:

| Mode | Threads | Temps calcul (s) | MLUPS | Speedup vs seq |
|---|---:|---:|---:|---:|
| seq | 1 | 4.876366 | 515.070 | 1.000 |
| omp | 1 | 5.729947 | 438.341 | 0.851 |
| omp | 2 | 4.930859 | 509.378 | 0.989 |
| omp | 4 | 4.188864 | 599.606 | 1.164 |
| omp | 8 | 4.104251 | 611.968 | 1.188 |

## 2. Courbes ajoutees a la presentation

Les nouvelles donnees de courbes sont stockees dans:

| Fichier | Role |
|---|---|
| `presentation/data/seq_threads_plot.csv` | Reference sequentielle constante sur 1, 2, 4 et 8 coeurs logiques. |
| `presentation/data/perf_omp_plot.csv` | Mesures OpenMP locales deja presentes. |
| `presentation/data/mpi_threads_target.csv` | Courbe cible MPI par nombre de ranks/coeurs. |
| `presentation/data/hybrid_threads_target.csv` | Courbe cible hybride par nombre total de coeurs. |

Deux slides ont ete ajoutees dans `presentation/sections/05_performance.tex`:

1. `Courbes par nombre de threads / coeurs`: temps de calcul et MLUPS.
2. `Speedup: seq, OpenMP, MPI et hybride`: speedup compare a `seq(1)` avec une droite ideale.

## 3. Interpretation des courbes

### 3.1 Sequentiel

Le sequentiel sert de reference. Sa courbe est volontairement constante, car le solveur `seq` n'exploite pas les threads supplementaires. Elle represente donc le temps de base `T_seq = 4.8763659 s` et le debit `515.0699622 MLUPS`.

### 3.2 OpenMP

OpenMP est la seule courbe parallele mesuree localement dans les donnees disponibles. Le meilleur point observe est `8 threads`:

1. Temps calcul: `4.104251 s`.
2. Debit: `611.968 MLUPS`.
3. Speedup: `1.188x`.

Le plateau entre `4` et `8` threads indique que le noyau stencil est principalement limite par la bande passante memoire. C'est coherent avec le stencil 5 points, qui effectue peu d'operations arithmetiques par octet deplace.

### 3.3 MPI

La courbe MPI ajoutee est une cible de strong scaling. Elle utilise le meme axe que les autres modes, mais l'unite correcte est le nombre de ranks/coeurs, pas le nombre de threads OpenMP.

Les valeurs sont marquees comme `target_model`, car aucun fichier CSV multi-ranks final n'est disponible dans le depot. La presentation indique explicitement cette limite pour eviter de presenter ces points comme des mesures.

### 3.4 Hybride MPI+OpenMP

La courbe hybride est egalement une cible. Elle represente l'objectif d'un mapping du type:

1. `1 coeur`: `1 rank x 1 thread`.
2. `2 coeurs`: exemple `1 rank x 2 threads` ou `2 ranks x 1 thread`.
3. `4 coeurs`: exemple `1 rank x 4 threads` ou `2 ranks x 2 threads`.
4. `8 coeurs`: exemple `2 ranks x 4 threads` ou `4 ranks x 2 threads`.

Le vrai choix optimal devra etre mesure, car il depend de la bande passante memoire, du cout des halos MPI, de l'affinite CPU et de l'architecture du noeud.

## 4. Methodologie recommandee pour remplacer les courbes cibles

Pour obtenir les courbes finales, executer une campagne cluster avec les memes parametres physiques:

1. `Nx=2048`, `Ny=2048`, `steps=600`.
2. `alpha=1.0`, `init=gaussian`, `bc=dirichlet`.
3. Mesure principale: `compute_time_sec`.
4. Points recommandes: `1, 2, 4, 8, 16, 32` coeurs si disponibles.
5. Repetitions: au moins `5` executions par point.
6. Reporter mediane, min, max et ecart-type.

Commandes de base:

```powershell
.\scripts\run_openmp.ps1 -Nx 2048 -Ny 2048 -Steps 600 -Threads 8
.\scripts\run_mpi.ps1 -Nx 2048 -Ny 2048 -Steps 600 -Ranks 8
.\scripts\run_hybrid.ps1 -Nx 2048 -Ny 2048 -Steps 600 -Ranks 2 -Threads 4
```

Sur cluster Linux/SLURM, utiliser les scripts:

1. `scripts/strong_scaling.slurm`.
2. `scripts/weak_scaling.slurm`.
3. `scripts/profile_scorep.slurm`.

## 5. Exemples concrets a integrer dans la soutenance

### 5.1 Exemple de lecture d'un point OpenMP

Pour `OpenMP 8 threads`, on lit:

1. `T_seq = 4.8763659 s`.
2. `T_omp8 = 4.104251 s`.
3. `speedup = 4.8763659 / 4.104251 = 1.188`.
4. `efficacite = 1.188 / 8 = 0.149`.

Phrase orale possible:

```text
A 8 threads, OpenMP est 1.188 fois plus rapide que la reference sequentielle.
Le gain existe, mais l'efficacite tombe a 14.9 %, ce qui confirme un plateau memory-bound.
```

### 5.2 Exemple de comparaison seq vs OpenMP

Le sequentiel garde le meme temps quel que soit le nombre de coeurs affiches, car il n'exploite pas le parallelisme. OpenMP reduit le temps jusqu'a `4` threads, puis gagne peu entre `4` et `8` threads.

Exemple d'interpretation:

```text
Le passage de 4 a 8 threads ne reduit le temps que de 4.188864 s a 4.104251 s.
Le probleme n'est donc plus le nombre de threads, mais probablement le debit memoire.
```

### 5.3 Exemples de mapping hybride

| Coeurs alloues | Mapping possible | Pourquoi le tester |
|---:|---|---|
| 2 | `1 rank x 2 threads` | Peu de communication MPI, plus de memoire partagee. |
| 2 | `2 ranks x 1 thread` | Plus de sous-domaines, halos plus visibles. |
| 4 | `1 rank x 4 threads` | Test OpenMP pur dans un contexte hybride. |
| 4 | `2 ranks x 2 threads` | Compromis entre halos MPI et parallelisme local. |
| 8 | `2 ranks x 4 threads` | Bon candidat intra-noeud. |
| 8 | `4 ranks x 2 threads` | Plus de ranks, utile si OpenMP plafonne vite. |

### 5.4 Exemples de commandes Windows

```powershell
.\scripts\run_sequential.ps1 -Nx 2048 -Ny 2048 -Steps 600 -Output results/seq_2048.csv
.\scripts\run_openmp.ps1 -Nx 2048 -Ny 2048 -Steps 600 -Threads 4 -Output results/omp4_2048.csv
.\scripts\run_openmp.ps1 -Nx 2048 -Ny 2048 -Steps 600 -Threads 8 -Output results/omp8_2048.csv
.\scripts\run_mpi.ps1 -Nx 2048 -Ny 2048 -Steps 600 -Ranks 4 -Output results/mpi4_2048.csv
.\scripts\run_hybrid.ps1 -Nx 2048 -Ny 2048 -Steps 600 -Ranks 2 -Threads 4 -Output results/hybrid_2x4_2048.csv
```

### 5.5 Exemple de tableau final attendu apres campagne cluster

| Mode | Ranks | Threads/rank | Coeurs totaux | Temps median (s) | Speedup | Efficacite |
|---|---:|---:|---:|---:|---:|---:|
| seq | 1 | 1 | 1 | `T_seq` | 1.000 | 1.000 |
| omp | 1 | 8 | 8 | `T_omp8` | `T_seq/T_omp8` | `S/8` |
| mpi | 8 | 1 | 8 | `T_mpi8` | `T_seq/T_mpi8` | `S/8` |
| hybrid | 2 | 4 | 8 | `T_hyb2x4` | `T_seq/T_hyb2x4` | `S/8` |

## 6. Formules utilisees

MLUPS:

```text
MLUPS = ((Nx - 2) * (Ny - 2) * steps) / (compute_time_sec * 1e6)
```

Speedup:

```text
speedup(p) = T_seq / T_p
```

Efficacite:

```text
efficacite(p) = speedup(p) / p
```

## 7. Conclusion

La presentation contient maintenant les courbes demandees pour `seq`, `OpenMP`, `MPI` et `hybride` en fonction du nombre de threads/ranks/coeurs. Les resultats mesures restent limites a `seq` et `OpenMP`; les courbes `MPI` et `hybride` sont documentees comme objectifs de campagne afin que le support soit complet, defendable et honnete scientifiquement.
