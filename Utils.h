#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

// ---- Validation de saisie ----
int isEmail(const char *email);
int numeroValide(const char *numero);
int isNumber(const char *str);

// ---- Gestion des inputs ----
void clearBuffer();
void nettoyerString(char *str);
void lireString(char *str, int taille);

// ---- Outils généraux ----
void pauseConsole();
void toUpperCase(char *str);

#endif


