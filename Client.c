#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Client.h"

#define MAX 100
#define FICHIER "clients.txt"

Client clients[MAX];
int nbClients = 0;

// Charger les clients depuis fichier
void chargerClients() {
    FILE *f = fopen(FICHIER, "r");
    if(!f) return;

    while(fscanf(f, "%d;%29[^;];%29[^;];%29[^\n]\n",
            &clients[nbClients].id,
            clients[nbClients].nom,
            clients[nbClients].prenom,
            clients[nbClients].telephone) == 4)
    {
        nbClients++;
    }
    fclose(f);
}

// Sauvegarder les clients dans fichier
void sauvegarderClients() {
    FILE *f = fopen(FICHIER, "w");
    if(!f) {
        printf("Erreur lors de la sauvegarde.\n");
        return;
    }

    for(int i=0; i<nbClients; i++){
        fprintf(f, "%d;%s;%s;%s\n",
            clients[i].id,
            clients[i].nom,
            clients[i].prenom,
            clients[i].telephone
        );
    }

    fclose(f);
}

// Ajouter un client
void ajouterClient() {
    printf("ID : ");
    scanf("%d", &clients[nbClients].id);

    printf("Nom : ");
    scanf("%29s", clients[nbClients].nom);

    printf("Prenom : ");
    scanf("%29s", clients[nbClients].prenom);

    printf("Telephone : ");
    scanf("%29s", clients[nbClients].telephone);

    nbClients++;
    sauvegarderClients();
    printf("Client ajoute avec succes.\n");
}

// Afficher tous les clients
void afficherClients() {
    if(nbClients == 0) {
        printf("Aucun client pour le moment.\n");
        return;
    }

    for(int i=0; i<nbClients; i++){
        printf("%d - %s %s - Tel: %s\n",
            clients[i].id,
            clients[i].nom,
            clients[i].prenom,
            clients[i].telephone
        );
    }
}

// Rechercher un client
int rechercherClient(int id) {
    for(int i=0; i<nbClients; i++){
        if(clients[i].id == id)
            return i;
    }
    return -1;
}

// Modifier un client
void modifierClient(int id) {
    int pos = rechercherClient(id);
    if(pos == -1){
        printf("Client introuvable.\n");
        return;
    }

    printf("Nouveau nom : ");
    scanf("%29s", clients[pos].nom);

    printf("Nouveau prenom : ");
    scanf("%29s", clients[pos].prenom);

    printf("Nouveau telephone : ");
    scanf("%29s", clients[pos].telephone);

    sauvegarderClients();
    printf("Client modifie avec succes.\n");
}

// Supprimer un client
void supprimerClient(int id) {
    int pos = rechercherClient(id);
    if(pos == -1){
        printf("Client introuvable.\n");
        return;
    }

    for(int i = pos; i < nbClients - 1; i++){
        clients[i] = clients[i + 1];
    }

    nbClients--;
    sauvegarderClients();
    printf("Client supprime avec succes.\n");
}
