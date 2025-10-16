#pragma once
#include <stdint.h>

// Retourne le motif (bits) à envoyer à un afficheur 7 segments pour le chiffre donné.
// Mapping attendu : bits 0..6 = segments a..g, bit 7 = point décimal (DP).
// Si `nbr` > 9 la fonction renvoie 0.
void print7seg(unsigned char nbr);