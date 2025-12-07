#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Client.h"

#define MAX 100
#define FICHIER "clients.bin"

Client clients[MAX];
int nbClients = 0;

// Charger les clients depuis fichier
void chargerClients() {
    FILE *f = fopen(FICHIER, "rb");
    if(!f) return;
    nbClients = fread(clients, sizeof(Client), MAX, f);
    fclose(f);
}

// Sauvegarder les clients dans fichier
void sauvegarderClients() {
    FILE *f = fopen(FICHIER, "wb");
    if(!f) {
        printf("Erreur lors de la sauvegarde.\n");
        return;
    }
    fwrite(clients, sizeof(Client), nbClients, f);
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
