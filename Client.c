#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Client.h"
#include "utils.h"
#define MAX_CHAR 100
#define MAX 100
#define FICHIER "clients.bin"

// Tableau global
Client clients[MAX];
int nbClients = 0;

// ------------------------------------------------------
// Charger les clients depuis le fichier
// ------------------------------------------------------
void chargerClients() {
    FILE *f = fopen(FICHIER, "rb");
    if (!f) return;

    // On lit le nombre total de clients
    fread(&nbClients, sizeof(int), 1, f);

    // On lit toute la liste
    fread(clients, sizeof(Client), nbClients, f);

    fclose(f);
}

// ------------------------------------------------------
// Sauvegarder les clients dans le fichier
// ------------------------------------------------------
void sauvegarderClients() {
    FILE *f = fopen(FICHIER, "wb");
    if (!f) {
        printf("Erreur de sauvegarde.\n");
        return;
    }

    fwrite(&nbClients, sizeof(int), 1, f);
    fwrite(clients, sizeof(Client), nbClients, f);

    fclose(f);
}

// ------------------------------------------------------
// Rechercher client par ID → retourne index
// ------------------------------------------------------
int rechercherClient(int id) {
    for (int i = 0; i < nbClients; i++)
        if (clients[i].id == id)
            return i;

    return -1;
}

// ------------------------------------------------------
// Suppression des accents uniquement pour l’affichage
// ------------------------------------------------------
void enleverAccents(const char *src, char *dst) {
    while (*src) {
        unsigned char c = *src;

        if (c == 0xC3) {
            src++;
            switch (*src) {
                case 0xA9: c = 'e'; break;
                case 0xA8: c = 'e'; break;
                case 0xAA: c = 'e'; break;
                case 0xA0: c = 'a'; break;
                case 0xA2: c = 'a'; break;
                case 0xA7: c = 'c'; break;
                case 0xB9: c = 'u'; break;
                case 0xBB: c = 'u'; break;
            }
        }

        *dst = c;
        dst++;
        src++;
    }
    *dst = '\0';
}

// ------------------------------------------------------
// Ajouter un client
// ------------------------------------------------------
void ajouterClient() {
    if (nbClients >= MAX) {
        printf("Limite maximale atteinte.\n");
        return;
    }

    char tmp[100];
    Client c;

    printf("\n=== AJOUT D'UN NOUVEAU CLIENT ===\n");

    printf("ID : ");
    scanf("%d", &c.id);
    getchar();

    if (rechercherClient(c.id) != -1) {
        printf("Cet ID existe deja.\n");
        return;
    }

    printf("Nom : "); lireString(c.nom, MAX_CHAR);
    printf("Prenom : "); lireString(c.prenom, MAX_CHAR);

    do {
        printf("Telephone (10 chiffres) : ");
        lireString(c.telephone, MAX_CHAR);

        if (!numeroValide(c.telephone))
            printf("Numero invalide !\n");

    } while (!numeroValide(c.telephone));

    clients[nbClients++] = c;
    sauvegarderClients();

    printf("\n*** Client ajoute avec succes ! ***\n");
}

// ------------------------------------------------------
// Afficher tous les clients (style professionel)
// ------------------------------------------------------
void afficherClients() {
    if (nbClients == 0) {
        printf("\n!!! Aucun client enregistre !!!\n");
        return;
    }

    printf("\n==============================================================\n");
    printf("                LISTE DES CLIENTS (%d)                         \n", nbClients);
    printf("==============================================================\n");

    for (int i = 0; i < nbClients; i++) {
        char nom[100], prenom[100];

        // Supprimer accents pour affichage
        enleverAccents(clients[i].nom, nom);
        enleverAccents(clients[i].prenom, prenom);

        printf("\n--------------------- CLIENT #%d ---------------------\n", i + 1);
        printf("ID : %d\n", clients[i].id);
        printf("Nom : %s\n", nom);
        printf("Prenom : %s\n", prenom);
        printf("Telephone : %s\n", clients[i].telephone);
        printf("---------------------------------------------------------\n");
    }

    printf("\nAppuyez sur Entree pour continuer...");
    getchar();
}

// ------------------------------------------------------
// Modifier le téléphone d’un client
// ------------------------------------------------------
void modifierClient(int id) {
    int pos = rechercherClient(id);
    if (pos == -1) {
        printf("Client introuvable.\n");
        return;
    }

int c;
    while ((c = getchar()) != '\n' && c != EOF);
    char tmp[50];

    // Modifier le nom
    printf("Nouveau nom (actuel : %s) : ", clients[pos].nom);
    lireString(tmp, sizeof(tmp));
    if(strlen(tmp) > 0) {
        strcpy(clients[pos].nom, tmp);
    }

    // Modifier le prénom
    printf("Nouveau prenom (actuel : %s) : ", clients[pos].prenom);
    lireString(tmp, sizeof(tmp));
    if(strlen(tmp) > 0) {
        strcpy(clients[pos].prenom, tmp);
    }

    // Modifier le numéro de téléphone
    do {
        printf("Nouveau telephone (actuel : %s) : ", clients[pos].telephone);
        lireString(tmp, sizeof(tmp));
        if(strlen(tmp) == 0) break; // si vide, ne change pas
        if(numeroValide(tmp)) {
            strcpy(clients[pos].telephone, tmp);
            break;
        } else {
            printf("Telephone invalide. Reessayez.\n");
        }
    } while(1);

    sauvegarderClients();
    printf("Client modifie avec succes !\n");
}


// ------------------------------------------------------
// Supprimer un client
// ------------------------------------------------------
void supprimerClient(int id) {
    int pos = rechercherClient(id);
    if (pos == -1) {
        printf("Client introuvable.\n");
        return;
    }

    for (int i = pos; i < nbClients - 1; i++)
        clients[i] = clients[i + 1];

    nbClients--;
    sauvegarderClients();

    printf("Client supprime avec succes.\n");
}
void gestionClientsMenu(){
      int clientChoice;
                do {
                    printf("\n--- Gestion Clients ---\n");
                    printf("1. Afficher Clients\n");
                    printf("2. Ajouter Client\n");
                    printf("3. Modifier Client\n");
                    printf("4. Supprimer Client\n");
                    printf("5. Retour\n");
                    printf("Choix: ");
                    scanf("%d", &clientChoice);
                    getchar();
                    switch(clientChoice) {
                        case 1: afficherClients(); break;
                        case 2: ajouterClient(); break;
                        case 3: {
                            int id;
                            printf("ID du client a modifier: ");
                            scanf("%d", &id);
                            modifierClient(id);
                            break;
                        }
                        case 4: {
                            int id;
                            printf("ID du client a supprimer: ");
                            scanf("%d", &id);
                            supprimerClient(id);
                            break;
                        }
                        case 5: break;
                        default: printf("Choix invalide !\n");
                    }
                } while(clientChoice != 5);
            }
