.RECIPEPREFIX := >

ROOT := $(abspath ..)
PY := python

all: assets pdf

assets:
>$(PY) tools/generate_assets.py

pdf:
>latexmk -pdf -interaction=nonstopmode -halt-on-error main.tex

clean:
>latexmk -C

.PHONY: all assets pdf clean
