# Audit de Coherence (1 page)

Date: 2026-04-06
Perimetre: `docs/`, `results/`, `scripts/`, `src/`, `README.md`

## 1) Verifications effectuees

1. Cas principal annonce dans la doc, scripts et CSV.
2. Cohesion des BC/IC pour les runs de performance.
3. Coherence des chiffres perf (temps, MLUPS, speedup).
4. Coherence validation numerique (max abs, L2).
5. Tracabilite des hypotheses derivees (memory-bound, estimation BW).

## 2) Contradictions detectees

### C1. Defaut BC hybride Windows non aligne (corrige)
- Observation initiale: `scripts/run_hybrid.ps1` avait `Bc = "neumann"` alors que le cas principal est `dirichlet`.
- Resolution appliquee: valeur par defaut alignee sur `dirichlet`.
- Preuve apres correction: `scripts/run_hybrid.ps1:10`.

### C2. Tracabilite incomplete du CSV de sensibilite (reste explicite)
- Observation: `results/sensitivity_campaign.csv` ne stocke pas explicitement les labels `bc/init` par ligne.
- Etat actuel: interpretation par ordre d'execution.
- Preuve:
  - `results/analyze_sens.py:4-9` (mapping `rows[0..5]`),
  - `docs/rapport_tests_2026-04-06.md:57-64` (labels textuels attendus).
- Resolution retenue pour la soutenance: garder ce mapping, et le declarer clairement comme hypothese de tracabilite.

### C3. Donnees cluster strong/weak finales absentes
- Observation: scripts SLURM presents mais pas de CSV cluster finaux dans `results/`.
- Resolution: marquer explicitement les nouvelles slides comme protocole/lecture attendue, et garder l'annexe `A completer (source absente)`.

### C4. Courbes comparatives non issues de CSV mesures
- Observation: les nouvelles courbes strong/weak/communication sont des gabarits de lecture.
- Resolution: les intituler comme courbes attendues et documenter que les valeurs seront remplacees par les CSV cluster.

### C5. CUDA non implemente dans le depot actuel
- Observation: le depot contient `seq`, `omp`, `mpi`, `hybrid`, mais pas de source CUDA.
- Resolution: presenter CUDA comme extension comparative optionnelle, sans annoncer de mesure GPU.

## 3) Version canonique adoptee

### Main performance case (headline)
- `Nx=2048, Ny=2048, steps=600, alpha=1.0, init=gaussian, bc=dirichlet`
- Sources:
  - `README.md:80,86,92,98`
  - `results/perf_campaign.csv:2-6`
  - `docs/rapport_tests_2026-04-06.md:38-49`

### Sensitivity case
- `Nx=1024, Ny=1024, steps=550`
- Source: `docs/rapport_tests_2026-04-06.md:54,57-64`

### Validation field comparison case
- `Nx=512, Ny=512, steps=300, init=gaussian, bc=neumann`
- Source: `docs/rapport_tests_2026-04-06.md:30-33`

## 4) Chiffres references verrouilles

- `t_seq = 4.8763659 s` (`results/perf_campaign.csv:2`)
- `t_omp8 = 4.104251 s` (`results/perf_campaign.csv:6`)
- `MLUPS_omp8 = 611.9678353` (`results/perf_campaign.csv:6`)
- `speedup_omp8 = 1.188` (derive de `perf_campaign.csv`, confirme dans `docs/rapport_tests_2026-04-06.md:49`)
- `MAX_ABS_DIFF = 0`, `L2_ABS = 0`, `L2_REL = 0` (`docs/rapport_tests_2026-04-06.md:31-33`)

## 5) Conclusion audit

Le corpus est coherent pour une soutenance defendable, avec une seule reserve de tracabilite explicite (labeling du CSV de sensibilite par ordre d'execution). Cette reserve est documentee et non cachee.

