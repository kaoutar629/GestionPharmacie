#include "utils.h"
#include <ctype.h>
#include <string.h>

// ---------------------------------------------
// Vider le buffer stdin
// ---------------------------------------------
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ---------------------------------------------
// Supprimer le '\n' d’une chaîne
// ---------------------------------------------
void nettoyerString(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
}

// ---------------------------------------------
// Lire une string en sécurité
// ---------------------------------------------
// Exemple pour lire une string et enlever le '\n'
void lireString(char *str, int taille) {
    if (fgets(str, taille, stdin) != NULL) {
        size_t len = strlen(str);
        if(len > 0 && str[len-1] == '\n') str[len-1] = '\0';
    }
}






// ---------------------------------------------
// Vérifier si une string contient uniquement des chiffres
// ---------------------------------------------
int isNumber(const char *str) {
	int i;
    if (str[0] == '\0') return 0;
    for ( i = 0; str[i]; i++) {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

// ---------------------------------------------
// Vérification du numéro téléphone (10 chiffres marocains)
// ---------------------------------------------
int numeroValide(const char *numero) {
    if (strlen(numero) != 10) return 0;
    return isNumber(numero);
}

// ---------------------------------------------
// Vérification Email simple
// (Contient '@' + '.' et ????? ????)
// ---------------------------------------------
int isEmail(const char *email) {
    int at = -1, point = -1;
int i;
    for ( i = 0; email[i]; i++) {
        if (email[i] == '@') at = i;
        if (email[i] == '.') point = i;
    }

    if (at < 1) return 0;                 // @ must not be first
    if (point < at + 2) return 0;         // . must come after @
    if (point == strlen(email) - 1) return 0; // . cannot be last

    return 1;
}

// ---------------------------------------------
// Convertir string en majuscules
// ---------------------------------------------
void toUpperCase(char *str) {
	int i;
    for ( i = 0; str[i]; i++)
        str[i] = toupper(str[i]);
}

// ---------------------------------------------
// Pause console
// ---------------------------------------------
void pauseConsole() {
    printf("\nAppuyez sur Entrée pour continuer...");
    clearBuffer();
}

