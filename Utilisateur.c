#include <stdio.h>
#include <string.h>
#include "Utilisateur.h"

// ====== Définition réelle des utilisateurs ======
User users[] = {
    {"admin", "1234", 1},      // rôle 1 = admin
    {"user1", "0000", 0},      // rôle 0 = simple user
    {"user2", "1111", 0}
};

int usersCount = 3;

// ====== Fonction Login ======
int login(User *loggedUser) {
    char username[30];
    char password[30];

    printf("Username: ");
    scanf("%s", username);

    printf("Password: ");
    scanf("%s", password);

    // Vérifier les identifiants
    for (int i = 0; i < usersCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {

            *loggedUser = users[i]; // Copier l'utilisateur dans loggedUser
            return 1; // Succès
        }
    }

    return 0; // Échec
}
