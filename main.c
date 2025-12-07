#include <stdio.h>
#include "Utilisateur.h"
#include "Menu.h"
#include "Client.h"
#include "fournisseurs.h"

extern User users[];
extern int usersCount;
extern Fournisseur fournisseurs[MAX];
extern int nbFournisseurs;

int login(User *loggedUser);
void adminMenu();
void simpleUserMenu();

int main() {
    User loggedUser;
    loadUsersFromFile();
    chargerClients();
    nbFournisseurs = chargerFournisseursDepuisFichier("fournisseurs.bin", fournisseurs);
printf("Nombre de fournisseurs chargés: %d\n", nbFournisseurs);

    // Login
    while (!login(&loggedUser)) {
        printf("Login incorrect ! Veuillez reessayer.\n\n");
    }
    printf("Bienvenue %s !\n", loggedUser.username);

    if (loggedUser.role == 1)
        adminMenu();
    else
        simpleUserMenu();

    return 0;
}
