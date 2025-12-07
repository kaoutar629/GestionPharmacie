#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "Vente.h"
#include "Client.h"
#include "medicaments.h"
#include "utils.h"

#define MAX_VENTES 1000

// Tableau global des ventes (en mémoire uniquement)
static Vente ventes[MAX_VENTES];
static int nbVentes = 0;

// Données externes
extern Client clients[];
extern int nbClients;

extern Medicament med[];
extern int nbMed;

/* ----------------------------------------------------
   OUTILS INTERNES
   ---------------------------------------------------- */

// Retourne la position d'une vente par son ID
static int trouverIndiceVenteParId(int id) {
    for (int i = 0; i < nbVentes; i++) {
        if (ventes[i].id == id) return i;
    }
    return -1;
}

/* ----------------------------------------------------
   DATE / HEURE
   ---------------------------------------------------- */
void obtenirDateActuelle(char *date, char *heure) {
    time_t t = time(NULL);
    struct tm *tmInfo = localtime(&t);

    sprintf(date, "%02d/%02d/%04d",
            tmInfo->tm_mday,
            tmInfo->tm_mon + 1,
            tmInfo->tm_year + 1900);

    sprintf(heure, "%02d:%02d:%02d",
            tmInfo->tm_hour,
            tmInfo->tm_min,
            tmInfo->tm_sec);
}

/* ----------------------------------------------------
   MENU VENTES
   ---------------------------------------------------- */
void menuVentes() {
    int choix;

    do {
        printf("\n=============================================\n");
        printf("           GESTION DES VENTES\n");
        printf("=============================================\n");
        printf("1. Effectuer une nouvelle vente\n");
        printf("2. Rechercher une vente\n");
        printf("3. Afficher les ventes par date\n");
        printf("4. Afficher les ventes par client\n");
        printf("5. Statistiques des ventes\n");
        printf("6. Modifier une vente (client)\n");
        printf("7. Supprimer une vente\n");
        printf("8. Afficher toutes les ventes\n");
        printf("0. Retour\n");
        printf("=============================================\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        clearBuffer();

        switch (choix) {
            case 1:
                if (nbVentes >= MAX_VENTES) {
                    printf("Capacite maximale de ventes atteinte.\n");
                } else {
                    Vente v = effectuerNouvelleVente();
                    if (v.id != 0) {
                        ventes[nbVentes++] = v;
                        printf("\n*** Vente enregistree avec succes ! ***\n");
                    }
                }
                pauseConsole();
                break;

            case 2:
                rechercherVente();
                break;

            case 3:
                afficherVentesParDate();
                break;

            case 4:
                afficherVentesParClient();
                break;

            case 5:
                statistiquesVentes();
                break;

            case 6:
                modifierVente();
                break;

            case 7:
                supprimerVente();
                break;

            case 8:
                afficherToutesLesVentes();
                break;

            case 0:
                printf("Retour...\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);
}

/* ----------------------------------------------------
   CREATION D'UNE NOUVELLE VENTE
   ---------------------------------------------------- */

Vente effectuerNouvelleVente() {
    Vente v;
    v.id = nbVentes + 1;
    v.nbLignes = 0;
    v.montantTotal = 0;
    v.montantPaye = 0;
    v.monnaieRendue = 0;
    v.modePaiement[0] = '\0';

    obtenirDateActuelle(v.date, v.heure);

    printf("\n===== NOUVELLE VENTE =====\n");

    /* ---- CLIENT ---- */
    printf("ID du client (0 = inconnu) : ");
    int idClient;
    scanf("%d", &idClient);
    clearBuffer();

    if (idClient == 0) {
        v.client.id = 0;
        strcpy(v.client.nom, "Inconnu");
        strcpy(v.client.prenom, "");
        strcpy(v.client.telephone, "");
    } else {
        int pos = rechercherClient(idClient);
        if (pos >= 0) {
            v.client = clients[pos];
            printf("Client trouve : %s %s\n", v.client.nom, v.client.prenom);
        } else {
            printf("Client non trouve. Creation d'un nouveau client.\n");
            v.client.id = idClient;
            printf("Nom : ");   lireString(v.client.nom, 30);
            printf("Prenom : ");lireString(v.client.prenom, 30);
            printf("Tel : ");   lireString(v.client.telephone, 20);

            // Ajouter le nouveau client
            if (nbClients < 100) {
                clients[nbClients++] = v.client;
                sauvegarderClients();
            }
        }
    }

    /* ---- LIGNES ---- */
    char continuer = 'o';
    while (continuer == 'o' || continuer == 'O') {
        if (v.nbLignes >= MAX_LIGNES_VENTE) {
            printf("Nombre maximum de lignes atteint.\n");
            break;
        }

        LigneVente l;
        printf("\n--- Article %d ---\n", v.nbLignes + 1);
        printf("ID medicament : ");
        scanf("%d", &l.idMedicament);
        clearBuffer();

        char idStr[20];
        sprintf(idStr, "%d", l.idMedicament);
        Medicament *m = chercherMedParId(idStr);

        if (!m) {
            printf("Medicament introuvable.\n");
            printf("Continuer ? (o/n) : ");
            scanf(" %c", &continuer);
            clearBuffer();
            continue;
        }

        printf("Medicament : %s\n", m->nom_commercial);
        printf("Stock disponible : %d\n", m->stock_actuel);
        printf("Prix unitaire : %.2f DH\n", m->prix_vente);

        printf("Quantite : ");
        scanf("%d", &l.quantite);
        clearBuffer();

        if (l.quantite <= 0) {
            printf("Quantite invalide.\n");
            continue;
        }

        if (l.quantite > m->stock_actuel) {
            printf("Stock insuffisant ! Stock disponible : %d\n", m->stock_actuel);
            continue;
        }

        // Mettre à jour le stock
        m->stock_actuel -= l.quantite;
        sauvegarderMed();

        // Enregistrer le prix au moment de la vente
        l.prixUnitaire = m->prix_vente;
        l.sousTotal = l.quantite * l.prixUnitaire;

        v.lignes[v.nbLignes++] = l;
        v.montantTotal += l.sousTotal;

        printf("Sous-total : %.2f DH\n", l.sousTotal);
        printf("Total actuel : %.2f DH\n", v.montantTotal);

        printf("\nAjouter un autre article ? (o/n) : ");
        scanf(" %c", &continuer);
        clearBuffer();
    }

    if (v.nbLignes == 0) {
        printf("Aucun article ajoute. Vente annulee.\n");
        Vente vide;
        memset(&vide, 0, sizeof(Vente));
        return vide;
    }

    /* ---- PAIEMENT ---- */
    printf("\n========== PAIEMENT ==========\n");
    printf("Montant total : %.2f DH\n", v.montantTotal);
    printf("Mode paiement :\n");
    printf("  1. Especes\n");
    printf("  2. Carte bancaire\n");
    printf("  3. Cheque\n");
    printf("Votre choix : ");

    int mode;
    scanf("%d", &mode);
    clearBuffer();

    if (mode == 1) {
        strcpy(v.modePaiement, "ESPECES");
        printf("Montant donne par le client : ");
        scanf("%f", &v.montantPaye);
        clearBuffer();

        if (v.montantPaye < v.montantTotal) {
            printf("Montant insuffisant ! Vente annulee.\n");

            // Restaurer les stocks
            for (int i = 0; i < v.nbLignes; i++) {
                char idStr[20];
                sprintf(idStr, "%d", v.lignes[i].idMedicament);
                Medicament *m = chercherMedParId(idStr);
                if (m) {
                    m->stock_actuel += v.lignes[i].quantite;
                }
            }
            sauvegarderMed();

            Vente vide;
            memset(&vide, 0, sizeof(Vente));
            return vide;
        }

        v.monnaieRendue = v.montantPaye - v.montantTotal;
        printf("Monnaie a rendre : %.2f DH\n", v.monnaieRendue);

    } else if (mode == 2) {
        strcpy(v.modePaiement, "CARTE");
        v.montantPaye = v.montantTotal;
        v.monnaieRendue = 0;
        printf("Paiement par carte accepte.\n");

    } else if (mode == 3) {
        strcpy(v.modePaiement, "CHEQUE");
        v.montantPaye = v.montantTotal;
        v.monnaieRendue = 0;
        printf("Paiement par cheque accepte.\n");

    } else {
        printf("Mode de paiement invalide. Vente annulee.\n");

        // Restaurer les stocks
        for (int i = 0; i < v.nbLignes; i++) {
            char idStr[20];
            sprintf(idStr, "%d", v.lignes[i].idMedicament);
            Medicament *m = chercherMedParId(idStr);
            if (m) {
                m->stock_actuel += v.lignes[i].quantite;
            }
        }
        sauvegarderMed();

        Vente vide;
        memset(&vide, 0, sizeof(Vente));
        return vide;
    }

    // Afficher le reçu
    afficherRecu(&v);

    return v;
}

/* ----------------------------------------------------
   AFFICHER LE RECU
   ---------------------------------------------------- */
void afficherRecu(Vente *v) {
    printf("\n");
    printf("===============================================\n");
    printf("              RECU DE VENTE #%d              \n", v->id);
    printf("===============================================\n");
    printf("Date : %s  Heure : %s\n", v->date, v->heure);
    printf("Client : %s %s\n", v->client.nom, v->client.prenom);
    if (v->client.id != 0 && strlen(v->client.telephone) > 0) {
        printf("Tel : %s\n", v->client.telephone);
    }
    printf("-----------------------------------------------\n");
    printf("%-4s %-25s %5s %8s %10s\n", "ID", "Medicament", "Qte", "P.U.", "Total");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < v->nbLignes; i++) {
        char idStr[20];
        sprintf(idStr, "%d", v->lignes[i].idMedicament);
        Medicament *m = chercherMedParId(idStr);

        char nomAffiche[26];
        if (m) {
            strncpy(nomAffiche, m->nom_commercial, 25);
            nomAffiche[25] = '\0';
        } else {
            strcpy(nomAffiche, "Inconnu");
        }

        printf("%-4d %-25s %5d %8.2f %10.2f\n",
               v->lignes[i].idMedicament,
               nomAffiche,
               v->lignes[i].quantite,
               v->lignes[i].prixUnitaire,
               v->lignes[i].sousTotal);
    }

    printf("-----------------------------------------------\n");
    printf("%-39s %10.2f DH\n", "TOTAL :", v->montantTotal);
    printf("%-39s %s\n", "Mode de paiement :", v->modePaiement);
    printf("%-39s %10.2f DH\n", "Montant paye :", v->montantPaye);
    if (v->monnaieRendue > 0) {
        printf("%-39s %10.2f DH\n", "Monnaie rendue :", v->monnaieRendue);
    }
    printf("===============================================\n");
    printf("      Merci pour votre visite !\n");
    printf("===============================================\n");
}

/* ----------------------------------------------------
   RECHERCHER UNE VENTE
   ---------------------------------------------------- */

void rechercherVente() {
    if (nbVentes == 0) {
        printf("Aucune vente enregistree.\n");
        pauseConsole();
        return;
    }

    int id;
    printf("ID de la vente : ");
    scanf("%d", &id);
    clearBuffer();

    int pos = trouverIndiceVenteParId(id);
    if (pos == -1) {
        printf("Vente introuvable.\n");
    } else {
        Vente *v = &ventes[pos];
        afficherRecu(v);
    }

    pauseConsole();
}

/* ----------------------------------------------------
   AFFICHER PAR DATE
   ---------------------------------------------------- */
void afficherVentesParDate() {
    if (nbVentes == 0) {
        printf("Aucune vente enregistree.\n");
        pauseConsole();
        return;
    }

    char date[11];
    printf("Date (JJ/MM/AAAA) : ");
    lireString(date, 11);

    float total = 0;
    int trouve = 0;

    printf("\n=== Ventes du %s ===\n", date);
    printf("%-5s %-20s %-20s %12s\n", "ID", "Client", "Heure", "Montant");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < nbVentes; i++) {
        if (strcmp(ventes[i].date, date) == 0) {
            printf("%-5d %-20s %-20s %12.2f DH\n",
                   ventes[i].id,
                   ventes[i].client.nom,
                   ventes[i].heure,
                   ventes[i].montantTotal);
            total += ventes[i].montantTotal;
            trouve = 1;
        }
    }

    printf("------------------------------------------------------------\n");
    if (!trouve) {
        printf("Aucune vente pour cette date.\n");
    } else {
        printf("Total des ventes : %.2f DH\n", total);
    }

    pauseConsole();
}

/* ----------------------------------------------------
   AFFICHER PAR CLIENT
   ---------------------------------------------------- */
void afficherVentesParClient() {
    if (nbVentes == 0) {
        printf("Aucune vente enregistree.\n");
        pauseConsole();
        return;
    }

    char nom[30];
    printf("Nom du client : ");
    lireString(nom, 30);

    float total = 0;
    int count = 0;

    printf("\n=== Ventes pour le client : %s ===\n", nom);
    printf("%-5s %-12s %-12s %12s\n", "ID", "Date", "Heure", "Montant");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < nbVentes; i++) {
        if (strstr(ventes[i].client.nom, nom) ||
            strstr(ventes[i].client.prenom, nom)) {
            printf("%-5d %-12s %-12s %12.2f DH\n",
                   ventes[i].id,
                   ventes[i].date,
                   ventes[i].heure,
                   ventes[i].montantTotal);
            total += ventes[i].montantTotal;
            count++;
        }
    }

    printf("------------------------------------------------------------\n");
    if (count == 0) {
        printf("Aucune vente pour ce client.\n");
    } else {
        printf("Nombre de ventes : %d\n", count);
        printf("Total des achats : %.2f DH\n", total);
    }

    pauseConsole();
}

/* ----------------------------------------------------
   AFFICHER TOUTES LES VENTES
   ---------------------------------------------------- */
void afficherToutesLesVentes() {
    if (nbVentes == 0) {
        printf("Aucune vente enregistree.\n");
        pauseConsole();
        return;
    }

    printf("\n===============================================\n");
    printf("         LISTE DE TOUTES LES VENTES\n");
    printf("===============================================\n");
    printf("%-5s %-12s %-20s %12s\n", "ID", "Date", "Client", "Montant");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < nbVentes; i++) {
        printf("%-5d %-12s %-20s %12.2f DH\n",
               ventes[i].id,
               ventes[i].date,
               ventes[i].client.nom,
               ventes[i].montantTotal);
    }

    printf("---------------------------------------------------------------\n");
    printf("Total : %d vente(s)\n", nbVentes);
    pauseConsole();
}

/* ----------------------------------------------------
   STATISTIQUES
   ---------------------------------------------------- */
void statistiquesVentes() {
    if (nbVentes == 0) {
        printf("Aucune vente enregistree.\n");
        pauseConsole();
        return;
    }

    float total = 0, maxV = ventes[0].montantTotal, minV = ventes[0].montantTotal;
    int idMax = ventes[0].id, idMin = ventes[0].id;

    for (int i = 0; i < nbVentes; i++) {
        float t = ventes[i].montantTotal;
        total += t;
        if (t > maxV) {
            maxV = t;
            idMax = ventes[i].id;
        }
        if (t < minV) {
            minV = t;
            idMin = ventes[i].id;
        }
    }

    printf("\n========== STATISTIQUES DES VENTES ==========\n");
    printf("Nombre total de ventes : %d\n", nbVentes);
    printf("Chiffre d'affaires total : %.2f DH\n", total);
    printf("Montant moyen par vente : %.2f DH\n", total / nbVentes);
    printf("Vente maximale : %.2f DH (ID %d)\n", maxV, idMax);
    printf("Vente minimale : %.2f DH (ID %d)\n", minV, idMin);
    printf("=============================================\n");

    pauseConsole();
}

/* ----------------------------------------------------
   MODIFIER UNE VENTE (CLIENT UNIQUEMENT)
   ---------------------------------------------------- */
void modifierVente() {
    if (nbVentes == 0) {
        printf("Aucune vente enregistree.\n");
        pauseConsole();
        return;
    }

    int id;
    printf("ID de la vente a modifier : ");
    scanf("%d", &id);
    clearBuffer();

    int pos = trouverIndiceVenteParId(id);
    if (pos == -1) {
        printf("Vente introuvable.\n");
        pauseConsole();
        return;
    }

    Vente *v = &ventes[pos];
    printf("\n--- Modification de la vente %d ---\n", v->id);
    printf("Client actuel : %s %s\n", v->client.nom, v->client.prenom);

    printf("\nNouveau ID client (0 pour laisser inchange) : ");
    int newId;
    scanf("%d", &newId);
    clearBuffer();

    if (newId > 0) {
        int pos = rechercherClient(newId);
        if (pos >= 0) {
            v->client = clients[pos];
            printf("Client modifie avec succes.\n");
        } else {
            printf("Client non trouve.\n");
        }
    }

    pauseConsole();
}

/* ----------------------------------------------------
   SUPPRESSION
   ---------------------------------------------------- */
void supprimerVente() {
    if (nbVentes == 0) {
        printf("Aucune vente enregistree.\n");
        pauseConsole();
        return;
    }

    int id;
    printf("ID de la vente a supprimer : ");
    scanf("%d", &id);
    clearBuffer();

    int pos = trouverIndiceVenteParId(id);
    if (pos == -1) {
        printf("Vente introuvable.\n");
        pauseConsole();
        return;
    }

    printf("Confirmer la suppression de la vente %d ? (o/n) : ", id);
    char confirm;
    scanf(" %c", &confirm);
    clearBuffer();

    if (confirm == 'o' || confirm == 'O') {
        // Décaler toutes les ventes suivantes
        for (int i = pos; i < nbVentes - 1; i++)
            ventes[i] = ventes[i + 1];

        nbVentes--;
        printf("Vente supprimee avec succes.\n");
    } else {
        printf("Suppression annulee.\n");
    }

    pauseConsole();
}
