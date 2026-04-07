# MASTER DOSSIER - Presentation Avancee HPC

Version: 2026-04-06  
Projet: Parallel Stencil-Based Heat Diffusion Solver  
Usage: fichier unique pour preparer une presentation detaillee, technique et defendable.

---

## 0) Comment utiliser ce dossier

Objectif:
1. Te donner un script complet de presentation (contenu + ordre + message + preuve).
2. Te permettre de presenter selon 3 formats:
   - format court 8 minutes,
   - format standard 15 minutes,
   - format approfondi 25 minutes.
3. Te donner des reponses prêtes pour les questions du jury.

Strategie de preparation:
1. Lire integralement les sections 1 a 4 (message et architecture).
2. Construire les slides a partir de la section 5 (plan slide par slide).
3. Reviser les sections 9 et 10 (Q&A et checklist finale) la veille.

Sources internes utilises:
1. `docs/rapport_tests_2026-04-06.md`
2. `docs/rapport_soutenance_detaille.md`
3. `results/perf_campaign.csv`
4. `results/sensitivity_campaign.csv`
5. `results/consistency_perf.csv`
6. `results/field_seq.csv`
7. `results/field_omp.csv`

---

## 1) Message central de la soutenance

Message principal en 1 phrase:
1. "Nous avons construit une base HPC modulaire et numeriquement validee pour la diffusion thermique 2D, avec acceleration OpenMP mesurable, et une architecture prete pour le scaling distribue MPI/hybride sur cluster."

Message secondaire:
1. La correction numerique est prouvee par tests + comparaison de champs seq/omp.
2. Le gain OpenMP existe mais est borne par la bande passante memoire (profil typique stencil).
3. Le framework est industrialisable pour la phase cluster (scripts, CSV, docs, validation).

Ce que le jury doit retenir:
1. Tu maitrises le numerique.
2. Tu maitrises l'ingenierie logicielle HPC.
3. Tu sais lire les performances et proposer un plan d'optimisation realiste.

---

## 2) Fiche technique du projet (a afficher ou dire)

Probleme:
1. Equation de la chaleur 2D.
2. Discretisation explicite Euler + stencil 5 points.

Implementation:
1. C++17, CMake.
2. Stockage grille contigu row-major (`Grid2D`).
3. Double buffering (`current`/`next`) + swap.
4. BC: Dirichlet et Neumann.
5. Init: uniform, gaussian, random, hotspots.

Modes d'execution:
1. Sequentiel.
2. OpenMP.
3. MPI (decomposition 1D, halo exchange non bloquant).
4. Hybride MPI+OpenMP.

Instrumentation:
1. `total_time_sec` et `compute_time_sec`.
2. CSV standardise.
3. Affichage console structure.

---

## 3) Rappel mathematique (version soutenance)

Equation continue:
1. `dT/dt = alpha * (d2T/dx2 + d2T/dy2)`.

Schema explicite discret:
1. `T_new(i,j) = T_old(i,j) + cx*(N+S-2C) + cy*(W+E-2C)`.
2. `cx = alpha*dt/dx^2`, `cy = alpha*dt/dy^2`.
3. Cas isotrope: `T_new = C + factor*(N+S+W+E-4C)`.

Stabilite:
1. `dt <= 1 / (2*alpha*(1/dx^2 + 1/dy^2))`.
2. Si `dt` absent, calcul automatique prudent: `0.9 * dt_limit`.

Pourquoi double buffering est critique:
1. Sans double buffering, course read/write possible.
2. Avec double buffering, dependances inter-cellules intra-step supprimees.
3. Cela simplifie fortement la parallelisation OpenMP et MPI.

---

## 4) Methodologie experimentale defendable

Principe:
1. Separer correction numerique et performance.
2. Fixer un protocole reproductible.

Protocole principal utilise:
1. Cas performance: `2048x2048`, `600 steps`, `gaussian`, `dirichlet`.
2. Cas sensibilite: `1024x1024`, `550 steps`.
3. Cas coherence: `512x512`, `300 steps`, export champs seq/omp.

Metriques:
1. Temps calcul (`compute_time_sec`) pour comparer les noyaux.
2. MLUPS (`million lattice updates per second`).
3. Speedup et efficacite parallele.
4. Erreurs `max_abs`, `L2_abs`, `L2_rel`.

Limites reconnues:
1. Campagne locale Windows.
2. MPI multi-ranks local bloque par launcher.
3. Repetitions statistiques encore a etendre.

---

## 5) Plan de presentation detaille (slide par slide)

### Slide 1 - Titre et promesse
Titre propose:
1. "Parallel Stencil-Based Heat Diffusion Solver: Correctness, Performance, and HPC Readiness"

Message oral:
1. "Je vais montrer 3 choses: correction numerique, performance OpenMP, et readiness pour MPI/hybride cluster."

### Slide 2 - Problematique HPC
Contenu:
1. Pourquoi le stencil est un pattern central en HPC.
2. Enjeu: passer du code juste au code performant et reproductible.

Message oral:
1. "Le coeur du travail n'est pas seulement coder l'equation, mais construire une base extensible et defendable."

### Slide 3 - Modele physique et discretisation
Contenu:
1. Equation continue.
2. Formule discrete 5 points.
3. Stabilite du schema explicite.

Message oral:
1. "Je justifie le choix de dt et la necessite de verifier la stabilite numerique."

### Slide 4 - Architecture logicielle
Contenu:
1. Arborescence du repo.
2. Separation modules (`grid`, `boundary`, `solver`, `io`, `validation`).

Message oral:
1. "Chaque responsabilite est isolee pour faciliter test, optimisation et extension MPI/hybride."

### Slide 5 - Gestion memoire et data layout
Contenu:
1. Grille contigue row-major.
2. Boucles cache-friendly (j interne).
3. Swap buffers au lieu de copie totale.

Message oral:
1. "Le layout et l'ordre des boucles sont des decisions de performance de base en HPC."

### Slide 6 - Conditions limites et initiales
Contenu:
1. Dirichlet vs Neumann.
2. Initialisations supportees.

Message oral:
1. "Les BC et IC sont encapsulees, pas dispersees dans les kernels."

### Slide 7 - Strategie de validation
Contenu:
1. Tests unitaires/integration.
2. Comparaison seq vs omp champ complet.

Message oral:
1. "La correction est prouvee avant toute interpretation performance."

### Slide 8 - Resultat validation numerique
Contenu (chiffres):
1. `MAX_ABS_DIFF = 0`
2. `L2_ABS = 0`
3. `L2_REL = 0`

Message oral:
1. "Le noyau OpenMP reproduit exactement la reference seq sur le cas controle."

### Slide 9 - Setup benchmark principal
Contenu:
1. `2048x2048`, `600 steps`.
2. Seq + OMP (1/2/4/8 threads).

Message oral:
1. "Je garde le probleme fixe pour mesurer un vrai strong scaling intra-noeud."

### Slide 10 - Tableau perf principal
Donnees a afficher:
1. seq(1): `4.876 s`, `515 MLUPS`.
2. omp(1): `5.730 s`, `438 MLUPS`.
3. omp(2): `4.931 s`, `509 MLUPS`.
4. omp(4): `4.189 s`, `600 MLUPS`.
5. omp(8): `4.104 s`, `612 MLUPS`.

Message oral:
1. "Gain max observe 1.188x a 8 threads."

### Slide 11 - Speedup et efficacite
Contenu:
1. Speedup: `0.851, 0.989, 1.164, 1.188`.
2. Efficacite: `0.851, 0.494, 0.291, 0.149`.

Message oral:
1. "Le scaling plafonne: signature classique d'un kernel memory-bound."

### Slide 12 - Analyse memory-bound
Contenu:
1. Intensite arithmetique approx: `~0.146 FLOP/byte`.
2. Limitation par bande passante memoire.

Message oral:
1. "La machine depense plus d'effort a deplacer les donnees qu'a faire des FLOPs."

### Slide 13 - Sensibilite BC/init
Contenu:
1. Tableau `1024x1024, 550 steps`.
2. Seq: variation plus forte.
3. OMP4: variation faible.

Message oral:
1. "Le noyau OMP est relativement stable sur ces variantes."

### Slide 14 - MPI/hybride: etat reel
Contenu:
1. Kernels implementes.
2. Execution ranks=1 OK.
3. Limite locale launcher multi-ranks Windows.

Message oral:
1. "Ce point est environnemental, pas algorithmique, et sera leve sur cluster Linux."

### Slide 15 - Qualite software engineering
Contenu:
1. CMake modulaire.
2. Scripts run/benchmark.
3. CSV + docs + checklist debug.

Message oral:
1. "Le projet est prepare comme un vrai depot HPC defendable."

### Slide 16 - Risques et mitigations
Contenu:
1. Risque bruit de mesure -> repetitions + mediane.
2. Risque affinite -> bind explicite.
3. Risque MPI local -> cluster Linux.

Message oral:
1. "Chaque risque a une mitigation claire et planifiee."

### Slide 17 - Roadmap semaine suivante
Contenu:
1. Repetitions statistiques.
2. Affinite OpenMP.
3. Profiling.
4. Strong/weak scaling MPI-hybride cluster.

Message oral:
1. "La suite est concretement executable, avec scripts deja prets."

### Slide 18 - Conclusion
Contenu:
1. Correction validee.
2. Gain OpenMP mesure.
3. Framework pret pour phase cluster.

Message oral:
1. "La fondation est solide et la trajectoire d'optimisation est claire."

### Slide 19 - Backup (equations)
Contenu:
1. Derivation discrete.
2. Critere de stabilite.

### Slide 20 - Backup (resultats detail)
Contenu:
1. CSV bruts et formules speedup/efficacite.

---

## 6) Notes orateur avancees (phrase par phrase)

Intro 20 secondes:
1. "Le but etait de construire un solveur HPC non seulement correct, mais extensible vers OpenMP, MPI et hybride avec une demarche de validation rigoureuse."

Transition vers methode:
1. "Je separe volontairement correction et performance pour eviter les conclusions trompeuses."

Transition vers resultats:
1. "Une fois la coherence numerique etablie, on peut lire les chiffres performance avec confiance."

Transition vers limites:
1. "Je prefere expliciter les limites de la campagne locale plutot que sur-vendre les resultats."

Conclusion 20 secondes:
1. "Nous avons une base scientifiquement defendable, et un plan d'optimisation pragmatique pour le passage cluster."

---

## 7) Questions difficiles du jury + reponses modeles

Q1. Pourquoi OpenMP ne scale pas mieux?
1. "Le stencil 5 points est faible en intensite arithmetique, donc vite limite par la bande passante memoire. Le plateau est attendu et observe dans la litterature stencil."

Q2. Pourquoi omp(1) est plus lent que seq?
1. "Le runtime OpenMP introduit un surcout fixe (parallel regions, scheduling runtime). Sur 1 thread, ce surcout n'est pas compense."

Q3. Comment prouves-tu la correction numerique?
1. "Par tests unitaires et comparaison champ complet seq/omp avec max_abs et L2. Sur le cas de reference, les erreurs sont nulles."

Q4. Pourquoi pas MPI multi-ranks dans ce rapport?
1. "Le code est pret mais le launcher local Windows bloque (`Access denied` pipes). La campagne distribuee est planifiee sur cluster Linux cible, ou ce blocage n'existe pas."

Q5. Quelles optimisations prioritaires ensuite?
1. "Affinite thread, repetitions statistiques, profiling memory-bound, puis scaling MPI/hybride sur cluster."

---

## 8) Materiel a preparer avant soutenance

Fichiers:
1. `docs/rapport_soutenance_detaille.md`
2. `docs/rapport_tests_2026-04-06.md`
3. `results/perf_campaign.csv`
4. `results/sensitivity_campaign.csv`
5. `results/consistency_perf.csv`

Captures d'ecran utiles:
1. Tableau perf principal.
2. Bloc console "Heat Diffusion Run Summary".
3. Extrait comparaison `MAX_ABS_DIFF/L2`.

---

## 9) Checklist repetition generale

Technique:
1. Verifier que tu peux expliquer chaque colonne du CSV.
2. Verifier que tu peux derivation rapide du schema 5 points.
3. Verifier que tu peux justifier le critere de stabilite.

Storytelling:
1. Commencer par le probleme, pas par le code.
2. Passer de correction -> performance -> limites -> plan d'action.
3. Finir sur message de maitrise et feuille de route.

Timing:
1. 8 min: slides 1-2-3-7-8-10-11-18.
2. 15 min: slides 1 a 18.
3. 25 min: slides 1 a 20 + Q&A technique.

---

## 10) Annexes calculs rapides (a garder sous la main)

Formules:
1. `speedup_p = T_seq / T_p`
2. `eff_p = speedup_p / p`
3. `MLUPS = ((Nx-2)*(Ny-2)*steps)/(time*1e6)`

Valeurs principales:
1. `T_seq = 4.876366 s`
2. `T_omp8 = 4.104251 s`
3. `speedup_omp8 = 1.188`
4. `eff_omp8 = 0.149`

Formulation soutenance:
1. "Le gain est reel mais borne: le comportement memory-bound est le facteur dominant."

---

## 11) Phrase finale recommandee

1. "En synthese, nous avons valide scientifiquement la base numerique, quantifie objectivement les performances, et prepare une architecture HPC robuste pour la phase de scaling distribue sur cluster." 

---

## 12) Derivation numerique detaillee (backup technique)

Point de depart (derivees secondes):
1. `d2T/dx2 ~ (T(i+1,j) - 2T(i,j) + T(i-1,j))/dx^2`
2. `d2T/dy2 ~ (T(i,j+1) - 2T(i,j) + T(i,j-1))/dy^2`

Injection dans Euler explicite:
1. `T^{n+1}(i,j) = T^n(i,j) + dt * alpha * (d2T/dx2 + d2T/dy2)`
2. `= T^n(i,j) + cx*(N+S-2C) + cy*(W+E-2C)`

Cas `dx=dy=h`:
1. `cx=cy=factor=alpha*dt/h^2`
2. `T^{n+1}=C+factor*(N+S+W+E-4C)`

Intervalles de boucle corrects:
1. `i = 1 .. Nx-2`
2. `j = 1 .. Ny-2`
3. Les frontieres sont traitees a part via module BC.

Preuve intuitive de l'absence de race:
1. Chaque cellule `next(i,j)` est ecrite exactement une fois.
2. Toutes les lectures viennent de `current`.
3. Le swap se fait apres fin complete des updates.

---

## 13) Complexite et cout memoire

Complexite temporelle:
1. Par iteration: `O((Nx-2)*(Ny-2))`.
2. Sur `steps`: `O(steps*(Nx-2)*(Ny-2))`.

Complexite memoire:
1. Deux buffers principaux: `2 * Nx * Ny * sizeof(double)`.
2. En double precision: `16 * Nx * Ny` bytes.
3. Exemple `2048x2048`: ~`64 MiB` pour les 2 buffers.

FLOPs approximatifs par update:
1. ~7 FLOPs (ordre de grandeur, selon formulation compilee).

Trafic memoire theorique par update:
1. 5 lectures + 1 ecriture = 6 doubles = 48 bytes (approximation classique).

Intensite arithmetique estimee:
1. `7 / 48 = 0.1458 FLOP/byte` (faible -> tendance memory-bound).

---

## 14) Lecture performance avec modele simplifie

Meilleur point observe:
1. `omp(8)` sur cas principal: `611.968 MLUPS`.

Bande passante effective estimee (approx):
1. `BW_eff ~ MLUPS * bytes_per_lup`
2. `= 611.968e6 * 48 bytes/s`
3. `~ 29.37 GB/s`

Reference seq:
1. `515.070 MLUPS` -> `~24.72 GB/s`

Interpretation:
1. Le gain vient surtout d'une meilleure occupation du debit memoire.
2. L'augmentation de threads au-dela de 4 apporte peu car la memoire plafonne.
3. Les optimisations futures doivent viser localite/cache/affinite plus que "ajouter des threads".

---

## 15) Protocole statistique recommande (version publication)

Pour chaque point de mesure:
1. Faire 1 run de warm-up non reporte.
2. Faire 5 a 10 runs mesures.
3. Reporter `min`, `median`, `max`, `stddev`.
4. Conserver les commandes exactes (`notes` CSV + log shell).

Regles de comparaison:
1. Comparer sur `compute_time_sec`, pas `total_time_sec`.
2. Garder meme `Nx, Ny, steps, BC, init, dt`.
3. Ne changer qu'un parametre a la fois (threads, ranks, schedule).

Qualite des mesures:
1. Ecarter les outliers evidents si interruption systeme detectee.
2. Documenter l'affinite CPU et la charge machine.

---

## 16) Strategie MPI detaillee (a presenter meme si campagne cluster est a venir)

Decomposition retenue:
1. 1D row-wise (repartition des lignes globales entre ranks).
2. Chaque rank a `local_rows` + 2 halos (nord/sud).

Communication:
1. `MPI_Irecv` halo nord et halo sud.
2. `MPI_Isend` premiere et derniere ligne interieure.
3. `MPI_Waitall` avant calcul des lignes dependantes des halos.

Chevauchement calcul/comm:
1. Calculer d'abord les lignes internes independantes des halos.
2. Attendre communications.
3. Calculer les lignes adjacentes aux halos.

Volume de communication (ordre de grandeur):
1. Par rank et par step (interieur): envoi+reception de 2 lignes.
2. Trafic approx bidirectionnel: `4 * Ny * sizeof(double)` bytes/step.
3. Cout total croit lineairement avec `steps` et `Ny`.

Point jury:
1. "Pourquoi 1D et pas 2D cartesian?"
2. Reponse: 1D est plus robuste pedagogiquement pour une premiere version, 2D est extension naturelle ensuite.

---

## 17) Strategie hybride detaillee (MPI + OpenMP)

Principe:
1. MPI distribue les sous-domaines.
2. OpenMP parallelise les boucles internes sur chaque rank.

Bonnes pratiques:
1. Appels MPI hors region OpenMP (mode `FUNNELED`).
2. Affinite threads stable (`OMP_PROC_BIND`, `OMP_PLACES`).
3. Eviter oversubscription: `ranks * threads <= coeurs alloues`.

Mapping conseille (cluster):
1. Noeud 32 coeurs: exemples
   - `4 ranks x 8 threads`
   - `8 ranks x 4 threads`
2. Mesurer les deux pour trouver meilleur compromis comm/memoire.

---

## 18) Trame de slide "Resultats" prete a l'emploi

Slide tableau perf:
1. Titre: "Strong Scaling OpenMP - Cas principal (2048x2048, 600 steps)".
2. Sous-titre: "Mesure sur compute_time, schedule(static)".
3. Tableau 5 lignes (seq + omp 1/2/4/8).
4. Footer: "Le plateau de speedup est coherent avec un regime memory-bound".

Slide interpretation:
1. Bullet 1: "Le meilleur gain est 1.188x a 8 threads".
2. Bullet 2: "L'efficacite chute de 0.494 (2T) a 0.149 (8T)".
3. Bullet 3: "Priorite suivante: affinite + profiling memoire + campagne cluster".

---

## 19) Objections avancees du jury (et reponses)

Objection A: "Vos resultats OpenMP semblent faibles"
1. Reponse courte: "Oui, c'est attendu pour un stencil memory-bound; l'objectif de cette phase est d'etablir une base correcte et instrumentee."
2. Reponse technique: "L'intensite arithmetique est faible, la bande passante memoire devient limitante avant saturation compute."

Objection B: "Pourquoi la comparaison est faite sur une machine Windows locale?"
1. Reponse: "C'est une campagne de pre-validation. La campagne finale MPI/hybride est prevue sur cluster Linux/SLURM, deja scriptable dans le repo."

Objection C: "Qu'est-ce qui prouve que le code est extensible?"
1. Reponse: "La separation par modules (`grid`, `boundary`, `solver_common`, `io`, `validation`) et les interfaces solver distinctes facilitent l'evolution sans regression massive."

Objection D: "Comment garantissez-vous la reproductibilite?"
1. Reponse: "CLI complet, CSV standard, scripts de run, seed random, et protocole de repetitions recommande."

---

## 20) Plan de travail post-soutenance (precis et date)

Semaine +1:
1. Activer protocole 5 repetitions/point.
2. Ajouter export mediane/stddev automatique.
3. Produire figures speedup/efficacite (installer matplotlib sur machine de build).

Semaine +2:
1. Campagne strong/weak scaling MPI sur cluster Linux.
2. Campagne hybride (matrice ranks x threads).
3. Analyse cout communication (halo) vs calcul.

Semaine +3:
1. Profiling detaille (Score-P / perf / VTune selon disponibilite).
2. Tuning OpenMP (schedule/chunk/affinite).
3. Mise a jour rapport final + slides finales.

---

## 21) Checklist finale juste avant passage oral

Verification technique:
1. Avoir les CSV ouverts et compris.
2. Avoir 2 captures ecran de la console resultat.
3. Avoir la derivation numerique en backup.

Verification narrative:
1. Dire clairement "ce qui est prouve" vs "ce qui reste a mesurer".
2. Ne pas masquer la limite MPI locale; la cadrer comme limite environnementale.
3. Finir par un plan concret et chiffre.

Verification timing:
1. Version 8 min repetee 2 fois.
2. Version 15 min repetee 1 fois.
3. Q&A technique repetee 15 minutes avec un pair.
