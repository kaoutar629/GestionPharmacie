#include <stdio.h>
#include "Menu.h"
#include "Client.h"     // Pour afficherClients(), ajouterClient(), supprimerClient(), modifierClient()

// ======== MENU ADMIN ========
void adminMenu() {
    int choice;

    do {
        printf("\n======== ADMIN MENU ========\n");
        printf("[1] Liste Clients\n");
        printf("[2] Ajouter Client\n");
        printf("[3] Supprimer Client\n");
        printf("[4] Modifier Client\n");
        printf("[5] Transactions\n");
        printf("[6] Gestion Medicaments\n");
        printf("[7] Logout\n");

        printf("Choix: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                afficherClients();
                break;

            case 2:
                ajouterClient();
                break;

            case 3: {
                int id;
                printf("Entrez l'id du client a supprimer : ");
                scanf("%d", &id);
                supprimerClient(id);
                break;
            }

            case 4: {
                int id;
                printf("Entrez l'id du client a modifier : ");
                scanf("%d", &id);
                modifierClient(id);
                break;
            }

            case 5:
                // transactions();
                break;

            case 6:
                // gestionMedicament();
                break;

            case 7:
                printf("Deconnexion...\n");
                break;

            default:
                printf("Choix invalide !\n");
        }

    } while (choice != 7);
}


// ======== MENU SIMPLE USER ========
void simpleUserMenu() {
    int choice;

    do {
        printf("\n======== USER MENU ========\n");
        printf("[1] Afficher Clients\n");
        printf("[2] Rechercher Medicament\n");
        printf("[3] Verifier Disponibilite\n");
        printf("[4] Logout\n");

        printf("Choix: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                afficherClients();
                break;

            case 2:
                // rechercherMedicament();
                break;

            case 3:
                // verifierStock();
                break;

            case 4:
                printf("Deconnexion...\n");
                break;

            default:
                printf("Choix invalide !\n");
        }

    } while (choice != 4);
}
