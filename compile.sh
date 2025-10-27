#!/bin/bash

# Compiler le code source avec SDCC pour le PIC16F877A
sdcc --use-non-free -mpic14 -p16f84a main3.c 

# Dossier source (où se trouve ton fichier)
DOSSIER_SOURCE="$HOME/Documents/pic/projet_classe"

# Dossier de destination (le dossier spécial)
DOSSIER_DEST="$HOME/Documents/windows/coda"

# Nom du fichier à copier
FICHIER="main3.hex"

# Création du dossier destination si nécessaire
mkdir -p "$DOSSIER_DEST"

# Copie du fichier
cp "$DOSSIER_SOURCE/$FICHIER" "$DOSSIER_DEST/"

echo "✅ $FICHIER copié de $DOSSIER_SOURCE vers $DOSSIER_DEST"
