# SCRIPT ORAL MOT-A-MOT AVANCE - SOUTENANCE HPC (V2)

Version: 2026-04-06
Projet: Parallel Stencil-Based Heat Diffusion Solver
Usage: script oral pret a dire, aligne avec les docs et CSV du depot.

---

## 0) Regles de coherence (a ne jamais casser)

Configuration principale a annoncer pour les performances:
1. `Nx=2048`, `Ny=2048`, `steps=600`
2. `alpha=1.0`, `init=gaussian`, `bc=dirichlet`
3. Comparaison: `seq` vs `omp(1,2,4,8)`

Chiffres references (exacts):
1. `t_seq = 4.8763659 s`
2. `t_omp_8 = 4.1042510 s`
3. `MLUPS_omp_8 = 611.9678353`
4. `speedup_omp_8 = 1.188126`
5. `eff_omp_8 = 0.148516`

Validation numerique (cas coherence):
1. Cas: `512x512`, `300 steps`, `gaussian + neumann`
2. `MAX_ABS_DIFF = 0`
3. `L2_ABS = 0`
4. `L2_REL = 0`

Sensibilite (cas dedie):
1. Cas: `1024x1024`, `550 steps`
2. Mapping des 6 scenarios par ordre d'execution (documente dans `results/analyze_sens.py`).

Sources de verite:
1. `results/perf_campaign.csv`
2. `results/sensitivity_campaign.csv`
3. `results/consistency_perf.csv`
4. `docs/rapport_tests_2026-04-06.md`
5. `docs/rapport_soutenance_detaille.md`

---

## 1) Positionnement oral (30 secondes)

Phrase d'ouverture:
"Mon objectif aujourd'hui est de demontrer trois points: la correction numerique, la performance mesuree, et la readiness HPC du code pour la phase cluster MPI/hybride."

Message central (a repeter 2 fois):
"Ce projet n'est pas seulement un solveur qui tourne; c'est une base HPC modulaire, validee, instrumentee et reproductible."

Angle de defense:
1. Correction avant performance.
2. Mesure avant interpretation.
3. Limites declarees + plan de mitigation clair.

---

## 2) Script complet 15-20 minutes (slide par slide)

### Slide 1 - Titre et promesse
Temps cible: 40 s

Texte:
"Bonjour. Je presente notre projet HPC de diffusion thermique 2D. Je vais montrer la correction numerique, les performances reelles en OpenMP, puis l'etat d'avancement MPI/hybride pour la phase cluster."

Transition:
"Je commence par le probleme et le modele."

### Slide 2 - Probleme HPC
Temps cible: 45 s

Texte:
"Le stencil 5 points est un motif central du calcul scientifique.cd  Le vrai enjeu est double: garantir la validite numerique et obtenir des performances reproductibles, pas seulement executer une formule."

### Slide 3 - Modele mathematique
Temps cible: 60 s

Texte:
"Nous resolvons l'equation de la chaleur 2D avec Euler explicite et differences finies. La mise a jour interieure suit la forme standard avec contributions nord-sud et ouest-est. En cas isotrope, on utilise la forme simplifiee N+S+W+E-4C."

### Slide 4 - Stabilite numerique
Temps cible: 60 s

Texte:
"Le schema explicite impose le critere de stabilite: dt <= 1/(2*alpha*(1/dx^2 + 1/dy^2)). Dans le code, si dt n'est pas fourni, on applique automatiquement 0.9 fois la limite. C'est un garde-fou numerique de production."

### Slide 5 - Architecture logicielle
Temps cible: 60 s

Texte:
"Le depot est modulaire: grille, BC, initialisation, solveurs seq/omp/mpi/hybrid, CLI, I/O, validation. Cette separation facilite tests, maintenance et evolution vers cluster."

### Slide 6 - Layout memoire et buffers
Temps cible: 70 s

Texte:
"La grille est contigue en memoire. Les boucles sont ecrites cache-friendly avec j en interne. On utilise double buffering old/new puis swap, ce qui evite les copies globales et simplifie la parallelisation."

### Slide 7 - BC et IC
Temps cible: 60 s

Texte:
"Nous supportons Dirichlet et Neumann. Pour l'initialisation: uniform, gaussian, random, hotspots. Les BC et IC sont encapsulees dans des modules dedies, pas dispersees dans les kernels."

### Slide 8 - Strategie de validation
Temps cible: 60 s

Texte:
"La validation suit 3 niveaux: tests unitaires, test d'evolution sur petit cas, puis comparaison champ complet seq versus omp avec max abs et normes L2."

Message:
"Sans validation, un speedup n'a pas de valeur scientifique."

### Slide 9 - Coherence seq vs omp
Temps cible: 55 s

Texte:
"Sur le cas de coherence 512x512, 300 steps, gaussian + neumann, on obtient MAX_ABS_DIFF=0, L2_ABS=0, L2_REL=0. Cela confirme la coherence numerique du noyau OpenMP."

### Slide 10 - Protocole benchmark principal
Temps cible: 55 s

Texte:
"Pour le strong scaling intra-noeud, j'ai fixe le probleme: 2048x2048, 600 steps, alpha 1, gaussian + dirichlet. Je compare seq et omp 1,2,4,8 threads avec mesures CSV."

### Slide 11 - Chiffres bruts
Temps cible: 80 s

Texte:
"Compute times: seq 4.8763659 s; omp1 5.7299474 s; omp2 4.9308591 s; omp4 4.1888640 s; omp8 4.1042510 s. MLUPS: de 515.0699622 a 611.9678353."

### Slide 12 - Speedup et efficacite
Temps cible: 70 s

Texte:
"Speedup vs seq: 0.851032, 0.988949, 1.164126, 1.188126. Efficacite: 0.851032, 0.494474, 0.291032, 0.148516. Le gain existe mais plafonne."

### Slide 13 - Diagnostic memory-bound
Temps cible: 80 s

Texte:
"Le stencil est memory-bound: faible intensite arithmetique, forte pression bande passante. Le plateau entre 4 et 8 threads est donc coherent. Estimation de debit memoire a omp8: environ 29.374 GB/s."

### Slide 14 - Sensibilite BC/init
Temps cible: 70 s

Texte:
"Sur 1024x1024, 550 steps: en sequentiel, gaussien-neumann est a +19.77% vs gaussien-dirichlet; random-dirichlet est a +10.64%. En OMP4, les deltas sont plus faibles: +0.73% et +1.86%."

Note de transparence:
"Le CSV de sensibilite n'encode pas les labels en colonnes; mapping par ordre d'execution documente."

### Slide 15 - MPI
Temps cible: 80 s

Texte:
"La version MPI utilise une decomposition 1D en lignes, halos nord/sud, echanges non bloquants MPI_Isend/Irecv puis Waitall, et gather final sur rank 0. C'est une base robuste pour la phase cluster."

### Slide 16 - Hybride MPI+OpenMP
Temps cible: 70 s

Texte:
"La version hybride combine decomposition MPI et parallelisation OpenMP locale. L'objectif est de mieux exploiter la memoire partagee intra-noeud tout en conservant la distribution inter-ranks."

### Slide 17 - Reproductibilite
Temps cible: 60 s

Texte:
"Le projet fournit CLI complete, scripts Windows/Linux/SLURM, sortie CSV standard, outils d'analyse et documentation. Les resultats annonces sont tracables."

### Slide 18 - Limites assumees
Temps cible: 60 s

Texte:
"Limites actuelles: campagne majoritairement locale Windows, repetitions statistiques a etendre, et donnees cluster finales non encore presentes dans results."

### Slide 19 - Roadmap
Temps cible: 60 s

Texte:
"Plan immediat: campagnes SLURM strong/weak scaling MPI/hybride, repetitions 5 a 10 runs avec mediane et dispersion, profiling compute/communication, tuning affinite OpenMP."

### Slide 20 - Conclusion
Temps cible: 45 s

Texte:
"Conclusion: la base est numeriquement validee, l'acceleration OpenMP est mesuree et correctement interpretee, et l'architecture est prete pour la phase distribuee cluster."

Transition Q&A:
"Je peux maintenant repondre aux questions sur le numerique, la performance ou la strategie MPI/hybride."

---

## 3) Q&A jury (reponses courtes et defensables)

Q1. Pourquoi le speedup est modeste?
R: "Kernel memory-bound: la limite principale est la bande passante memoire, pas les FLOP."

Q2. Pourquoi omp 1 thread est plus lent que seq?
R: "Surcout runtime OpenMP non compense a 1 thread."

Q3. Comment prouvez-vous la correction?
R: "Tests + comparaison champ complet seq/omp avec normes max abs et L2 nulles sur le cas dedie."

Q4. Pourquoi pas encore de courbes cluster finales?
R: "Les scripts SLURM sont prets; les CSV cluster finaux ne sont pas encore presents dans ce depot."

Q5. Quelle est la contribution principale?
R: "Une base HPC propre, validee, instrumentee, extensible et defendable scientifiquement."

---

## 4) Version courte 8 minutes

"Bonjour. Nous avons construit un solveur de diffusion thermique 2D en C++17 avec versions seq, OpenMP, MPI et hybride."

"Numeriquement, nous utilisons Euler explicite et stencil 5 points, avec un controle explicite de stabilite sur dt."

"L'architecture est modulaire: grille contigue, BC/IC encapsulees, CLI, validation, CSV, scripts."

"Validation seq vs omp: sur 512x512, 300 steps, les erreurs max abs et L2 sont nulles."

"Performance principale sur 2048x2048, 600 steps: seq 4.8763659 s, omp8 4.1042510 s, speedup 1.188126, MLUPS 611.9678353."

"Le plafonnement est coherent avec un regime memory-bound."

"MPI/hybride sont implementes et prets pour campagne cluster."

"Conclusion: base numerique validee, perf interpretee correctement, projet pret pour la phase distribuee."

---

## 5) Version ultra courte 3 minutes

"Projet: solveur HPC 2D de diffusion thermique, seq/omp/mpi/hybride, architecture modulaire."

"Correction: validee par tests et comparaison champ complet seq/omp, ecarts nuls sur le cas de coherence."

"Perf principale: 2048x2048, 600 steps; seq 4.876 s, omp8 4.104 s, speedup 1.188."

"Interpretation: comportement memory-bound conforme a un stencil 5 points."

"Etat final: base robuste et reproductible, prete pour scaling cluster MPI/hybride."

---

## 6) Checklist finale avant passage

1. Relire une fois les chiffres exacts (slide 11-14).
2. Verifier que les slides affichent bien le cas principal verrouille.
3. Preparer 2 phrases sur les limites et 2 phrases sur la roadmap.
4. Garder l'ordre narratif: correction -> performance -> limites -> plan.
5. Finir par un message clair de maturite technique.
