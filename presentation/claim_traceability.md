# Claim Traceability (affirmation -> source)

| # | Affirmation utilisee en slides | Source principale (fichier:ligne) |
|---|---|---|
| 1 | Le solveur utilise un stockage contigu pour la grille | `include/grid.h:31` |
| 2 | Le critere de stabilite explicite est implemente | `src/solver_common.cpp:8-20` |
| 3 | Si `dt` absent, la politique est `0.90 * dt_limit` | `src/solver_common.cpp:26` |
| 4 | Le calcul MLUPS est normalise sur points interieurs | `src/solver_common.cpp:36-41` |
| 5 | Le noyau seq applique le stencil isotrope `N+S+W+E-4C` | `src/sequential_solver.cpp:57` |
| 6 | Les BC sont reappliquees a chaque iteration | `src/sequential_solver.cpp:65` |
| 7 | Le double buffering est fait par swap | `src/sequential_solver.cpp:66` |
| 8 | OpenMP configure nombre de threads et schedule runtime | `src/openmp_solver.cpp:21,28` |
| 9 | OpenMP parallelise la boucle i via `parallel for` | `src/openmp_solver.cpp:68` |
| 10 | MPI utilise decomposition 1D en lignes | `src/mpi_solver.cpp:25-37` |
| 11 | MPI fait des halos non bloquants `Irecv/Isend` | `src/mpi_solver.cpp:134-137` |
| 12 | MPI rassemble les champs avec `MPI_Gatherv` | `src/mpi_solver.cpp:248-257` |
| 13 | MPI reduit les timings globaux avec `MPI_Reduce` | `src/mpi_solver.cpp:263-264` |
| 14 | Hybride utilise MPI + OpenMP (`parallel for`) | `src/hybrid_solver.cpp:219` |
| 15 | BC Neumann = copie du voisin interieur | `src/boundary.cpp:27-35` |
| 16 | IC Gaussian et Random sont implementees | `src/initialization.cpp:50-72` |
| 17 | CSV standard contient mode, dimensions, temps, MLUPS | `src/io.cpp:78` |
| 18 | Le resume console expose total/compute/MLUPS | `src/io.cpp:28-59` |
| 19 | CLI supporte `--schedule static|dynamic|guided` | `src/cli.cpp:177` |
| 20 | Main case officiel: 2048x2048, 600, gaussian+dirichlet | `README.md:80-98`, `results/perf_campaign.csv:2-6` |
| 21 | Chiffres perf references (`t_seq`, `t_omp8`, `MLUPS`) | `results/perf_campaign.csv:2,6` |
| 22 | Speedup max annonce 1.188x a 8 threads | `docs/rapport_tests_2026-04-06.md:49` |
| 23 | Validation seq/omp: max_abs et L2 nuls (cas dedie) | `docs/rapport_tests_2026-04-06.md:31-33` |
| 24 | Cas sensibilite: 1024x1024, 550 steps | `docs/rapport_tests_2026-04-06.md:54` |
| 25 | Mapping du CSV sensibilite par ordre de lignes | `results/analyze_sens.py:4-9` |
| 26 | Strong/weak scaling cluster: protocole et courbes gabarits a executer, pas resultat mesure | `scripts/strong_scaling.slurm`, `scripts/weak_scaling.slurm`, `docs/experiment_plan.md:28-42`, `presentation/sections/05_performance.tex` |
| 27 | CUDA est presente comme extension optionnelle non implementee | `README.md:16-31`, `presentation/sections/06_parallel.tex` |

## Reserve explicite

- Les labels `bc/init` ne sont pas stockes colonne par colonne dans `results/sensitivity_campaign.csv`.
- Toute affirmation de sensibilite repose sur le mapping d'ordre documente dans `results/analyze_sens.py`.
- Les slides strong/weak scaling 8192/1024 local, communication/calcul et CUDA sont des protocoles/comparaisons attendues, pas des resultats bruts deja mesures.
