/* ===== MENU.C ===== */
#include <stdio.h>
#include <string.h>
#include "Menu.h"
#include "Client.h"
#include "fournisseurs.h"
#include "Utilisateur.h"
#include "medicaments.h"
#include "utils.h"
#include "facture.h"
#define MAX 100
#define MAX_FOURNISSEURS 100
/* ===== Variables externes ===== */
extern User loggedUser;
extern Fournisseur fournisseurs[MAX_FOURNISSEURS];
extern int nbFournisseurs;
extern Medicament med[MAX_MED];
extern int nbMed;

/* ===== MENU ADMIN ===== */
void adminMenu() {
    int choice;
    do {
        printf("\n===== MENU ADMIN =====\n");
        printf("1. Gestion Clients\n");
        printf("2. Gestion Utilisateurs\n");
        printf("3. Gestion Fournisseurs\n");
        printf("4. Gestion Medicaments\n");
        printf("5. Gestion des Ventes\n");
        printf("6. Mon compte\n");
        printf("7. Logout\n");
        printf("Choix: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1: gestionClientsMenu();break;
            case 2:gestionUserMenu();break;
            case 3: gestionFournisseurMenu();break;
            case 4: gestionMedicamentsMenu(); break;
            case 5: menuVentes(); break;
            case 6: modifierMonCompte(&loggedUser); break;
            case 7: printf("Deconnexion...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while(choice != 7);
}

/* ===== MENU UTILISATEUR SIMPLE ===== */
void simpleUserMenu() {
    int choice;
    do {
        printf("\n===== MENU UTILISATEUR =====\n");
        printf("1. Gestion Clients\n");
        printf("2. Gestion Fournisseurs\n");
        printf("3. Gestion Medicaments\n");
        printf("4. Gestion des Ventes\n");

        printf("5. Modifier Mon Compte\n");
         printf("6. FACTURE\n");
        printf("7. Logout\n");
        printf("Choix: ");
        scanf("%d", &choice); getchar();

        switch(choice) {
            case 1: gestionClientsMenu(); break;
            case 2:gestionFournisseurMenu();break;
            case 3: gestionMedicamentsMenu(); break;
            case 4: menuVentes(); break;
            case 5: modifierMonCompte(&loggedUser); break;
            case 6: menuFactures(); break;
            case 7: printf("Deconnexion...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while(choice != 7);
}
