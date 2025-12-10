#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utils.h"

#define FICHIER_USERS "users.bin"
#define MAX_USERS 100

typedef struct {
    char username[30];
    char password[30];
    int role; // 1 = admin, 0 = user
} User;

// Table globale
User users[MAX_USERS];
int usersCount = 0;
User loggedUser;


//------------------GESTION FICHIER------------------
void saveUsersToFile() {
    FILE *f = fopen(FICHIER_USERS, "wb");
    if (!f) {
        printf("Erreur lors de la sauvegarde.\n");
        return;
    }

    fwrite(&usersCount, sizeof(int), 1, f);
    fwrite(users, sizeof(User), usersCount, f);
    fclose(f);
}

void loadUsersFromFile() {
    FILE *f = fopen(FICHIER_USERS, "rb");
    if (!f) {
        printf("Fichier users.bin non trouvé. Création admin par défaut.\n");
        usersCount = 0;
        return;
    }

    if (fread(&usersCount, sizeof(int), 1, f) != 1) {
        printf("Erreur lecture usersCount\n");
        usersCount = 0;
    }

    if (fread(users, sizeof(User), usersCount, f) != usersCount) {
        printf("Erreur lecture tableau users\n");
        usersCount = 0;
    }

    fclose(f);
}

void initDefaultAdmin() {
    int adminExiste = 0;
    for(int i = 0; i < usersCount; i++) {
        if(users[i].role == 1) {
            adminExiste = 1;
            break;
        }
    }

    if(!adminExiste) {
        strcpy(users[0].username, "admin");
        strcpy(users[0].password, "admin");
        users[0].role = 1;
        usersCount = 1;
        saveUsersToFile();
        printf("Admin par défaut créé : admin/admin\n");
    }
}

//------------------CRUD UTILISATEUR------------------
void afficherUsers() {
    if(usersCount == 0) {
        printf("\n*** Aucun utilisateur dans la base ***\n");
        pauseConsole();
        return;
    }

    printf("\n================ LISTE DES UTILISATEURS ================\n");
    for(int i = 0; i < usersCount; i++) {
        printf("Utilisateur #%d\n", i+1);
        printf("Username : %s\n", users[i].username);
        printf("Role     : %s\n", users[i].role ? "Admin" : "User");
        printf("--------------------------------------------------------\n");
    }
    pauseConsole();
}

void ajouterUser() {
    if(usersCount >= MAX_USERS) {
        printf("Nombre maximal d'utilisateurs atteint.\n");
        return;
    }

    User newUser;
    char tmp[10];

    printf("\n--- AJOUT D'UN UTILISATEUR ---\n");
    printf("Nom d'utilisateur : ");
    lireString(newUser.username, sizeof(newUser.username));

    printf("Mot de passe : ");
    lireString(newUser.password, sizeof(newUser.password));

    do {
        printf("Role (1=Admin, 0=User) : ");
        lireString(tmp, sizeof(tmp));
    } while (!isNumber(tmp) || (atoi(tmp) != 0 && atoi(tmp) != 1));
    newUser.role = atoi(tmp);

    users[usersCount++] = newUser;
    saveUsersToFile();
    printf("Utilisateur ajouté avec succès !\n");
    pauseConsole();
}

void supprimerUser() {
    char username[30];
    printf("Nom d'utilisateur à supprimer : ");
    lireString(username, sizeof(username));

    int found = 0;
    for(int i = 0; i < usersCount; i++) {
        if(strcmp(users[i].username, username) == 0) {
            found = 1;
            for(int j = i; j < usersCount - 1; j++)
                users[j] = users[j+1];
            usersCount--;
            saveUsersToFile();
            printf("Utilisateur supprimé avec succès !\n");
            break;
        }
    }

    if(!found) {
        printf("Utilisateur non trouvé.\n");
    }
    pauseConsole();
}

void modifierUser() {
    char username[30];
    printf("Nom d'utilisateur à modifier : ");
    lireString(username, sizeof(username));

    int found = 0;
    for(int i = 0; i < usersCount; i++) {
        if(strcmp(users[i].username, username) == 0) {
            found = 1;
            printf("\n--- Modification de l'utilisateur %s ---\n", users[i].username);
            printf("Nouveau mot de passe : ");
            lireString(users[i].password, sizeof(users[i].password));

            char tmp[10];
            do {
                printf("Nouveau role (1=Admin, 0=User) : ");
                lireString(tmp, sizeof(tmp));
            } while (!isNumber(tmp) || (atoi(tmp) != 0 && atoi(tmp) != 1));
            users[i].role = atoi(tmp);

            saveUsersToFile();
            printf("Utilisateur modifié avec succès !\n");
            break;
        }
    }

    if(!found) {
        printf("Utilisateur non trouvé.\n");
    }
    pauseConsole();
}

//------------------MODIFIER SON COMPTE------------------
void modifierMonCompte(User *user) {
    printf("\n--- MODIFICATION DE MON COMPTE ---\n");
    printf("Ancien mot de passe : ");
    char oldPass[30];
    lireString(oldPass, sizeof(oldPass));

    if(strcmp(oldPass, user->password) != 0) {
        printf("Mot de passe incorrect !\n");
        pauseConsole();
        return;
    }

    printf("Nouveau mot de passe : ");
    lireString(user->password, sizeof(user->password));

    for(int i = 0; i < usersCount; i++) {
        if(strcmp(users[i].username, user->username) == 0) {
            strcpy(users[i].password, user->password);
            break;
        }
    }
    saveUsersToFile();
    printf("Mot de passe modifié avec succès !\n");
    pauseConsole();
}

//------------------LOGIN------------------
int login(User *user) {
    char username[30];
    char password[30];

    printf("Username : ");
    lireString(username, sizeof(username));
    printf("Password : ");
    lireString(password, sizeof(password));

    printf("DEBUG: usersCount = %d\n", usersCount);
    for(int i = 0; i < usersCount; i++) {
        printf("DEBUG: user[%d] = %s/%s\n", i, users[i].username, users[i].password);
        if(strcmp(users[i].username, username) == 0 &&
           strcmp(users[i].password, password) == 0) {
            *user = users[i];
            printf("DEBUG: login succes\n");
            return 1;
        }
    }
    printf("DEBUG: login fail\n");
    return 0;
}

//------------------MENU------------------
void gestionUserMenu() {
    int userChoice;
    do {
        printf("\n--- Gestion Utilisateurs ---\n");
        printf("1. Ajouter Utilisateur\n");
        printf("2. Supprimer Utilisateur\n");
        printf("3. Modifier Utilisateur\n");
        printf("4. Modifier Mon Compte\n");
        printf("5. Retour\n");
        printf("Choix: ");
        scanf("%d", &userChoice);
        getchar();

        switch(userChoice) {
            case 1: ajouterUser(); break;
            case 2: supprimerUser(); break;
            case 3: modifierUser(); break;
            case 4: modifierMonCompte(&loggedUser); break;
            case 5: break;
            default: printf("Choix invalide !\n");
        }
    } while(userChoice != 5);
}
