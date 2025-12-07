#include <stdio.h>
#include <string.h>
#include "Utilisateur.h"

// ====== Charger les utilisateurs depuis le fichier ======

#define MAX_USERS 100

User users[MAX_USERS];
int usersCount = 0;
User loggedUser;
void loadUsersFromFile() {
    FILE *f = fopen("users.bin", "rb");
    if (!f) {
        printf("Fichier non trouvé, création...\n");
        f = fopen("users.bin", "wb");
        fclose(f);
        return;
    }

    usersCount = 0;
    while(fscanf(f, "%s %s %d", users[usersCount].username,
                 users[usersCount].password,
                 &users[usersCount].role) == 3) {
        usersCount++;
        if(usersCount >= MAX_USERS) break;
    }
    fclose(f);
}
    // ====== Sauvegarder les utilisateurs dans le fichier ======
    void saveUsersToFile() {
    FILE *f = fopen("users.bin", "wb");
    if (!f) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return;
    }

    for(int i = 0; i < usersCount; i++) {
        fprintf(f, "%s %s %d\n", users[i].username, users[i].password, users[i].role);
    }
    fclose(f);
}
// ====== Ajouter Utilisateur ======
void ajouterUser() {
    if(usersCount >= MAX_USERS) {
        printf("Nombre maximal d'utilisateurs atteint.\n");
        return;
    }

    User newUser;
    printf("Nom d'utilisateur: ");
    scanf("%s", newUser.username);
    printf("Mot de passe: ");
    scanf("%s", newUser.password);
    printf("Rôle (1=admin, 0=user): ");
    scanf("%d", &newUser.role);

    users[usersCount++] = newUser;
    saveUsersToFile(); // mettre à jour le fichier
    printf("Utilisateur ajouté avec succès !\n");
}
// ====== Supprimer Utilisateur ======
void supprimerUser() {
    char username[30];
    printf("Nom d'utilisateur à supprimer: ");
    scanf("%s", username);

    int found = 0;
    for(int i = 0; i < usersCount; i++) {
        if(strcmp(users[i].username, username) == 0) {
            found = 1;
            // décaler tous les utilisateurs suivants
            for(int j = i; j < usersCount - 1; j++) {
                users[j] = users[j+1];
            }
            usersCount--;
            saveUsersToFile(); // mettre à jour le fichier
            printf("Utilisateur supprimé avec succès !\n");
            break;
        }
    }

    if(!found) {
        printf("Utilisateur non trouvé.\n");
    }
}
// ====== Modifier MOT DE PASSE ======
void changePassword(User *loggedUser) {
    char oldPass[30], newPass[30];

    printf("\n--- Modifier mot de passe ---\n");
    printf("Ancien mot de passe : ");
    scanf("%s", oldPass);

    if (strcmp(oldPass, loggedUser->password) != 0) {
        printf("❌ Mot de passe incorrect !\n");
        return;
    }

    printf("Nouveau mot de passe : ");
    scanf("%s", newPass);

    strcpy(loggedUser->password, newPass);

    for (int i = 0; i < usersCount; i++) {
        if (strcmp(users[i].username, loggedUser->username) == 0) {
            strcpy(users[i].password, newPass);
            break;
        }
    }

    saveUsersToFile();
    printf("✅ Mot de passe modifié avec succès !\n");
}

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
