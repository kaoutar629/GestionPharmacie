#include <stdio.h>
#include "Utilisateur.h"
#include "Menu.h"
#include "Client.h"
#include "fournisseurs.h"
#define MAX_FOURNISSEURS 100
extern User users[];
extern int usersCount;
extern Fournisseur fournisseurs[MAX_FOURNISSEURS];
extern int nbFournisseurs;
extern User loggedUser;
int login(User *loggedUser);
void adminMenu();
void simpleUserMenu();

int main() {
    loadUsersFromFile();
    initDefaultAdmin(); // créé admin si vide
    chargerClients();

    // Login
    while (!login(&loggedUser)) {
        printf("Login incorrect ! Veuillez reessayer.\n\n");
    }

    printf("DEBUG loggedUser addr: %p\n", (void*)&loggedUser);
    printf("DEBUG : role = %d\n", loggedUser.role);
    printf("Bienvenue %s !\n", loggedUser.username);

    if (loggedUser.role == 1)
        adminMenu();
    else
        simpleUserMenu();

    return 0;
}
