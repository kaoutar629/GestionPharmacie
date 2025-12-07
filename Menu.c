#include <stdio.h>
#include <string.h>
#include "Menu.h"
#include "Client.h"
#include "fournisseurs.h"
#include "Utilisateur.h"
#include "medicaments.h"

/* ===== Variables externes ===== */
extern User loggedUser;
extern Fournisseur fournisseurs[MAX];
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
        printf("7. Changer Mot De Passe\n");
        printf("8. Logout\n");
        printf("Choix: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1: {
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
                break;
            }

            case 2: {
                int userChoice;
                do {
                    printf("\n--- Gestion Utilisateurs ---\n");
                    printf("1. Ajouter Utilisateur\n");
                    printf("2. Supprimer Utilisateur\n");
                    printf("3. Changer mot de passe\n");
                    printf("4. Retour\n");
                    printf("Choix: ");
                    scanf("%d", &userChoice);
                    getchar();
                    switch(userChoice) {
                        case 1: ajouterUser(); break;
                        case 2: supprimerUser(); break;
                        case 3: changePassword(&loggedUser); break;
                        case 4: break;
                        default: printf("Choix invalide !\n");
                    }
                } while(userChoice != 4);
                break;
            }

            case 3: {
                int fChoice;
                do {
                    printf("\n--- Gestion Fournisseurs ---\n");
                    printf("1. Afficher tous les fournisseurs\n");
                    printf("2. Ajouter Fournisseur\n");
                    printf("3. Modifier Fournisseur\n");
                    printf("4. Supprimer Fournisseur\n");
                    printf("5. Retour\n");
                    printf("Choix: ");
                    scanf("%d", &fChoice);
                    getchar();

                    switch(fChoice) {
                        case 1: afficherTousLesFournisseurs(fournisseurs, nbFournisseurs); break;
                        case 2: {
                            Fournisseur f = creerFournisseur();
                            fournisseurs[nbFournisseurs++] = f;
                            sauvegarderFournisseursDansFichier("fournisseurs.bin", fournisseurs, nbFournisseurs);
                            printf("Fournisseur ajoute avec succes.\n");
                            break;
                        }
                        case 3: {
                            int id;
                            printf("ID du fournisseur a modifier: ");
                            scanf("%d", &id);
                            Fournisseur *f = rechercherFournisseurParID(fournisseurs, nbFournisseurs, id);
                            if(f) {
                                modifierFournisseur(f);
                                sauvegarderFournisseursDansFichier("fournisseurs.bin", fournisseurs, nbFournisseurs);
                                printf("Fournisseur modifie avec succes.\n");
                            } else {
                                printf("Fournisseur non trouve.\n");
                            }
                            break;
                        }
                        case 4: {
                            int id;
                            printf("ID du fournisseur a supprimer: ");
                            scanf("%d", &id);
                            Fournisseur *f = rechercherFournisseurParID(fournisseurs, nbFournisseurs, id);
                            if(f) {
                                int pos = f - fournisseurs;
                                for(int i = pos; i < nbFournisseurs - 1; i++)
                                    fournisseurs[i] = fournisseurs[i+1];
                                nbFournisseurs--;
                                sauvegarderFournisseursDansFichier("fournisseurs.bin", fournisseurs, nbFournisseurs);
                                printf("Fournisseur supprime avec succes.\n");
                            } else {
                                printf("Fournisseur non trouve.\n");
                            }
                            break;
                        }
                        case 5: break;
                        default: printf("Choix invalide !\n");
                    }
                } while(fChoice != 5);
                break;
            }

            case 4: {
                int medChoice;
                do {
                    printf("\n--- Gestion Medicaments ---\n");
                    printf("1. Ajouter un medicament\n");
                    printf("2. Afficher tous les medicaments\n");
                    printf("3. Modifier un medicament\n");
                    printf("4. Vendre medicament\n");
                    printf("5. Rechercher par ID\n");
                    printf("6. Rechercher par nom\n");
                    printf("7. Rechercher par prefixe\n");
                    printf("8. Rechercher par categorie\n");
                    printf("9. Statistiques\n");
                    printf("10. Retour\n");
                    printf("Choix: ");
                    scanf("%d", &medChoice);
                    getchar();

                    switch(medChoice) {
                        case 1: ajouterMed(); break;
                        case 2: afficherMed(); break;
                        case 3: modifierMed(); break;
                        case 4: vendreMedicament(); break;
                        case 5: {
                            int id;
                            printf("ID a rechercher: ");
                            scanf("%d", &id); getchar();
                            Medicament *m = chercherMedParId(id);
                            if(m) {
                                printf("ID: %d, Nom: %s, Stock: %d\n",
                                       m->medicament_id, m->nom_commercial, m->stock_actuel);
                            } else {
                                printf("Medicament non trouve.\n");
                            }
                            break;
                        }
                        case 6: {
                            char nom[MAX_CHAR];
                            printf("Nom a rechercher: ");
                            lireString(nom, MAX_CHAR);
                            chercherMedParNom(nom);
                            break;
                        }
                        case 7: {
                            char prefix[MAX_CHAR];
                            printf("Prefixe a rechercher: ");
                            lireString(prefix, MAX_CHAR);
                            rechercherMedParPrefixe(prefix);
                            break;
                        }
                        case 8: {
                            char cat[MAX_CHAR];
                            printf("Categorie a rechercher: ");
                            lireString(cat, MAX_CHAR);
                            chercherMedParCat(cat);
                            break;
                        }
                        case 9: {
                            if (nbMed == 0) { printf("Aucune statistique disponible.\n"); break; }
                            printf("Prix moyen d'achat: %.2f DH\n", PrixMoyenAchat());
                            Medicament cher = MedPlusCher();
                            Medicament moinsCher = MedMoinsCher();
                            printf("Medicament le plus cher: %s (%.2f DH)\n",
                                   cher.nom_commercial, cher.prix_achat);
                            printf("Medicament le moins cher: %s (%.2f DH)\n",
                                   moinsCher.nom_commercial, moinsCher.prix_achat);

                            char categories[MAX_MED][MAX_CHAR];
                            int nbCat = 0;
                            for(int i=0;i<nbMed;i++){
                                int existe = 0;
                                for(int j=0;j<nbCat;j++)
                                    if(strcmp(categories[j], med[i].categorie)==0){existe=1; break;}
                                if(!existe) strcpy(categories[nbCat++], med[i].categorie);
                            }
                            for(int i=0;i<nbCat;i++){
                                int nb = nombreMedParCat(categories[i]);
                                printf("%s: %d medicament(s)\n", categories[i], nb);
                            }
                            break;
                        }
                        case 10: break;
                        default: printf("Choix invalide !\n");
                    }
                } while(medChoice != 10);
                break;
            }

            case 5: menuVentes(); break;
            case 7: changePassword(&loggedUser); break;
            case 8: printf("Deconnexion...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while(choice != 8);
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
        printf("5. Changer Mot De Passe\n");
        printf("7. Logout\n");
        printf("Choix: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1: {
                int clientChoice;
                do {
                    printf("\n--- Gestion Clients ---\n");
                    printf("1. Afficher Clients\n");
                    printf("2. Ajouter Client\n");
                    printf("3. Modifier Client\n");
                    printf("4. Retour\n");
                    printf("Choix: ");
                    scanf("%d", &clientChoice); getchar();
                    switch(clientChoice) {
                        case 1: afficherClients(); break;
                        case 2: ajouterClient(); break;
                        case 3: {
                            int id;
                            printf("ID du client a modifier: ");
                            scanf("%d", &id); getchar();
                            modifierClient(id);
                            break;
                        }
                        case 4: break;
                        default: printf("Choix invalide !\n");
                    }
                } while(clientChoice != 4);
                break;
            }

            case 2: {
                int fChoice;
                do {
                    printf("\n--- Gestion Fournisseurs ---\n");
                    printf("1. Afficher tous les fournisseurs\n");
                    printf("2. Filtrer fournisseurs actifs\n");
                    printf("3. Filtrer par region\n");
                    printf("4. Retour\n");
                    printf("Choix: ");
                    scanf("%d", &fChoice); getchar();

                    switch(fChoice) {
                        case 1: afficherTousLesFournisseurs(fournisseurs, nbFournisseurs); break;
                        case 2: filtrerFournisseursActifs(fournisseurs, nbFournisseurs); break;
                        case 3: {
                            char region[MAX_CHAR];
                            printf("Entrez la region (province code): ");
                            fgets(region, MAX_CHAR, stdin);
                            region[strcspn(region,"\n")] = 0;
                            filtrerFournisseursParRegion(fournisseurs, nbFournisseurs, region);
                            break;
                        }
                        case 4: break;
                        default: printf("Choix invalide !\n");
                    }
                } while(fChoice != 4);
                break;
            }

            case 3: {
                int medChoice;
                do {
                    printf("\n--- Gestion des Medicaments ---\n");
                    printf("1. Afficher tous les medicaments\n");
                    printf("2. Rechercher par ID\n");
                    printf("3. Rechercher par nom\n");
                    printf("4. Rechercher par prefixe\n");
                    printf("5. Rechercher par categorie\n");
                    printf("6. Retour\n");
                    printf("Choix: ");
                    scanf("%d", &medChoice); getchar();

                    switch(medChoice) {
                        case 1: afficherMed(); break;
                        case 2: {
                            int id;
                            printf("Entrez l'ID du medicament: ");
                            scanf("%d", &id); getchar();
                            Medicament *m = chercherMedParId(id);
                            if(m) printf("ID: %d, Nom: %s, Stock: %d\n", m->medicament_id, m->nom_commercial, m->stock_actuel);
                            else printf("Medicament non trouve.\n");
                            break;
                        }
                        case 3: {
                            char nom[MAX_CHAR];
                            printf("Entrez le nom: "); lireString(nom, MAX_CHAR);
                            chercherMedParNom(nom); break;
                        }
                        case 4: {
                            char prefix[MAX_CHAR];
                            printf("Entrez le prefixe: "); lireString(prefix, MAX_CHAR);
                            rechercherMedParPrefixe(prefix); break;
                        }
                        case 5: {
                            char cat[MAX_CHAR];
                            printf("Entrez la categorie: "); lireString(cat, MAX_CHAR);
                            chercherMedParCat(cat); break;
                        }
                        case 6: break;
                        default: printf("Choix invalide !\n");
                    }
                } while(medChoice != 6);
                break;
            }

            case 4: menuVentes(); break;
            case 5: changePassword(&loggedUser); break;
            case 7: printf("Deconnexion...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while(choice != 7);
}
