# Speaker Notes (slide par slide)

## Slide 1-3
- Poser la promesse: correction + performance + readiness cluster.
- Annoncer le consistency lock: 2048x2048, 600, gaussian+dirichlet.
- Insister que c'est un projet HPC d'ingenierie, pas un exercice numerique isole.

## Slide 4-6
- Ecrire la formule discrete et la stabilite.
- Expliquer pourquoi double buffering simplifie OpenMP (read old/write new).
- Lier directement au code (`sequential_solver.cpp`, `solver_common.cpp`).

## Slide 7-10
- Presenter l'architecture modulaire et la responsabilite de chaque module.
- Montrer l'encapsulation BC/IC et la robustesse CLI.
- Expliquer la strategie de validation en 3 niveaux.

## Slide 11-13
- Montrer les normes de validation (0 sur cas dedie).
- Exposer le protocole benchmark principal.
- Lire le tableau principal sans extrapolation.

## Slide 14-16
- Lire speedup et efficacite.
- Expliquer memory-bound et le plateau de scaling.
- Signaler que l'estimation BW est une approximation de premier ordre.

## Slide 17-24
- Presenter les trois comparaisons demandees: strong scaling, weak scaling, communication vs calcul.
- Utiliser les courbes comme gabarits de lecture: ideal, attendu, puis a remplacer par CSV cluster.
- Bien distinguer donnees mesurees localement et protocole cluster a executer.
- Pour Amdahl, expliquer que la fraction serie sera extraite des temps reels `strong_scaling.csv`.
- Pour communication/calcul, insister sur le ratio surface/volume des sous-domaines.

## Slide 25-29
- Decrire MPI (decomp 1D + halos non bloquants + gather).
- Decrire hybride (MPI entre ranks, OMP intra-rank).
- Presenter CUDA comme extension comparative optionnelle, pas comme resultat mesure.
- La barre CUDA montre le potentiel attendu si le champ reste resident en memoire GPU.
- Revenir sur reproductibilite (CSV + scripts + tools).

## Slide 30-34
- Montrer audit de coherence et transparence sur les limites.
- Assumer les donnees cluster manquantes comme "A completer".
- Conclure sur la valeur scientifique + valeur ingenierie.

## Questions jury a anticiper
1. Pourquoi speedup modeste en OpenMP ?
   - Reponse: kernel stencil memory-bound, intensite arithmetique faible.
2. Pourquoi confiance dans la correction ?
   - Reponse: tests + coherence champ seq/omp + BC explicites.
3. Pourquoi pas de strong/weak cluster final ?
   - Reponse: scripts prets, donnees cluster non encore exportees dans ce depot.
4. Est-ce que CUDA est implemente ?
   - Reponse: non, c'est une extension comparative proposee; le depot actuel couvre seq, OpenMP, MPI et hybride.
