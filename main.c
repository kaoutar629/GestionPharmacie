#include <stdio.h>
#include "Utilisateur.h"
#include "Menu.h"
#include "Client.h"

extern User users[];
extern int usersCount;
int login(User *loggedUser);
void adminMenu();
void simpleUserMenu();

int main() {
    chargerClients();
    User loggedUser;

    if (!login(&loggedUser)) {
        printf("\n Login Incorrect !\n");
        return 0;
    }

    printf("\n Bienvenue %s\n", loggedUser.username);

    if (loggedUser.role == 1)
        adminMenu();
    else
        simpleUserMenu();

    return 0;
}
