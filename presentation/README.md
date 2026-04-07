# Presentation Package (Overleaf-ready)

Ce dossier contient une presentation Beamer complete, basee sur les fichiers reels du depot `hpc_heat_diffusion`.

## Contenu
- `main.tex`: point d'entree LaTeX
- `sections/*.tex`: slides par themes
- `tables/*.tex`: tableaux LaTeX auto-generes depuis CSV
- `data/*.csv`: copies et CSV derives pour plots pgfplots
- `tools/generate_assets.py`: extraction/derivation des donnees
- `audit_coherence.md`: audit de coherence
- `claim_traceability.md`: table affirmation -> source
- `speaker_notes.md`: notes orales

## Workflow local
1. Generer assets:
   - `python tools/generate_assets.py`
2. Compiler PDF:
   - `latexmk -pdf main.tex`

Ou via Make:
- `make assets`
- `make pdf`

## Workflow Overleaf
1. Zipper le dossier `presentation/` et l'importer dans Overleaf.
2. Compiler `main.tex`.
3. Si tu changes les CSV dans `data/`, re-executer localement `tools/generate_assets.py` puis re-uploader.

## Notes importantes
- Cas principal de performance verrouille: `2048x2048`, `600`, `gaussian + dirichlet`.
- Cas sensibilite: `1024x1024`, `550`.
- Cas validation seq/omp: `512x512`, `300`.
- Limite tracee: `sensitivity_campaign.csv` ne contient pas les labels `bc/init` en colonnes; mapping par ordre d'execution documente dans `results/analyze_sens.py`.
