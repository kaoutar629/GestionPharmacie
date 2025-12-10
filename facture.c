#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "facture.h"
#include "fournisseurs.h"
#include "Vente.h"
#include "utils.h"

#define FICHIER_FACTURES "factures.dat"

// Tableau global des factures
 Facture factures[MAX_FACTURES];
 int nbFactures = 0;

// Données externes
extern Fournisseur fournisseurs[];
extern int nbFournisseurs;

// Tableau et nombre de ventes déclarés dans vente.c
extern Vente ventes[];
extern int nbVentes;

/* ----------------------------------------------------
   SAUVEGARDE ET CHARGEMENT
---------------------------------------------------- */
void sauvegarderFactures() {
    FILE *f = fopen(FICHIER_FACTURES, "wb");
    if (!f) {
        printf("Erreur ouverture fichier factures.\n");
        return;
    }
    fwrite(&nbFactures, sizeof(int), 1, f);
    fwrite(factures, sizeof(Facture), nbFactures, f);
    fclose(f);
}

void chargerFactures() {
    FILE *f = fopen(FICHIER_FACTURES, "rb");
    if (!f) {
        printf("Aucun fichier factures existant.\n");
        return;
    }
    fread(&nbFactures, sizeof(int), 1, f);
    fread(factures, sizeof(Facture), nbFactures, f);
    fclose(f);
    printf("Factures chargees : %d\n", nbFactures);
}

/* ----------------------------------------------------
   OUTILS INTERNES
---------------------------------------------------- */
static int trouverIndiceFactureParId(int id) {
    for (int i = 0; i < nbFactures; i++) {
        if (factures[i].id == id) return i;
    }
    return -1;
}

/* ----------------------------------------------------
   DATE / HEURE
---------------------------------------------------- */


/* ----------------------------------------------------
   MENU FACTURES
---------------------------------------------------- */
void menuFactures() {
    int choix;
    do {
        printf("\n=============================================\n");
        printf("          GESTION DES FACTURES\n");
        printf("=============================================\n");
        printf("1. Créer une nouvelle facture\n");
        printf("2. Rechercher une facture\n");
        printf("3. Afficher les factures par date\n");
        printf("4. Afficher les factures par fournisseur\n");
        printf("5. Afficher toutes les factures\n");
        printf("6. Payer une facture\n");
        printf("7. Supprimer une facture\n");
        printf("0. Retour\n");
        printf("=============================================\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        clearBuffer();

        switch (choix) {
            case 1: {
                if (nbFactures >= MAX_FACTURES) {
                    printf("Capacité maximale de factures atteinte.\n");
                } else {
                    Facture fact = effectuerNouvelleFacture();
                    if (fact.id != 0) {
                        factures[nbFactures++] = fact;
                        sauvegarderFactures();
                        printf("\n*** Facture créée avec succès ! ***\n");
                    }
                }
                pauseConsole();
                break;
            }

            case 2:
                rechercherFacture();
                break;

            case 3:
                afficherFacturesParDate();
                break;

            case 4:
                afficherFacturesParFournisseur();
                break;

            case 5:
                afficherToutesLesFactures();
                break;

            case 6:
                payerFacture();
                break;

            case 7:
                supprimerFacture();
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
   CREATION D'UNE NOUVELLE FACTURE
---------------------------------------------------- */
Facture effectuerNouvelleFacture() {
    Facture fact;
    memset(&fact, 0, sizeof(Facture));
    fact.id = nbFactures + 1;
    fact.nbLignes = 0;
    fact.montantTotal = 0;
    strcpy(fact.statut, "IMPAYEE");

    obtenirDateActuelle(fact.date, fact.heure);

    if (nbFournisseurs == 0) {
        printf("Aucun fournisseur enregistré.\n");
        return fact;
    }

    printf("ID du fournisseur : ");
    scanf("%d", &fact.idFournisseur);
    clearBuffer();

    Fournisseur *four = rechercherF_parID(fact.idFournisseur);
    if (!four) {
        printf("Fournisseur introuvable.\n");
        return fact;
    }

    printf("Fournisseur : %s\n", four->raison_sociale);

    char continuer = 'o';
    while ((continuer == 'o' || continuer == 'O') && fact.nbLignes < MAX_LIGNES_FACTURE) {
        LigneFacture ligne;
        printf("\n--- Ligne %d ---\n", fact.nbLignes + 1);
        printf("ID de la vente : ");
        scanf("%d", &ligne.idVente);
        clearBuffer();

        Vente *v = rechercherVente_parID(ligne.idVente);
        if (!v) {
            printf("Cette vente n'existe pas.\n");
            continue;
        }

        ligne.montantVente = v->montantTotal;
        printf("Montant vente : %.2f DH\n", ligne.montantVente);

        fact.lignes[fact.nbLignes++] = ligne;
        fact.montantTotal += ligne.montantVente;

        printf("Total actuel de la facture : %.2f DH\n", fact.montantTotal);

        printf("Ajouter une autre vente ? (o/n) : ");
        scanf(" %c", &continuer);
        clearBuffer();
    }

    if (fact.nbLignes == 0) {
        printf("Aucune vente ajoutée. Facture annulée.\n");
        memset(&fact, 0, sizeof(Facture));
    }

    afficherFacture(&fact);
    return fact;
}

/* ----------------------------------------------------
   AFFICHAGE FACTURE
---------------------------------------------------- */
void afficherFacture(Facture *fact) {
    if (!fact || fact->id == 0) return;

    printf("\n===============================================\n");
    printf("             FACTURE #%d\n", fact->id);
    printf("===============================================\n");
    printf("Date : %s  Heure : %s\n", fact->date, fact->heure);
    printf("Statut : %s\n", fact->statut);
    if (strlen(fact->dateReglement) > 0) {
        printf("Date de règlement : %s\n", fact->dateReglement);
    }

    Fournisseur *four = rechercherF_parID(fact->idFournisseur);
    if (four) {
        printf("\n--- FOURNISSEUR ---\n");
        printf("Raison sociale : %s\n", four->raison_sociale);
        printf("Contact : %s %s\n", four->contact_prenom, four->contact_nom);
        printf("Téléphone : %s\n", four->telephone);
        printf("Email : %s\n", four->email);
        printf("Adresse : %s, %s, %s\n",
               four->adresse_ligne, four->ville, four->pays);
    }

    printf("\n-----------------------------------------------\n");
    printf("%-10s %15s\n", "ID Vente", "Montant");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < fact->nbLignes; i++) {
        printf("%-10d %15.2f DH\n",
               fact->lignes[i].idVente,
               fact->lignes[i].montantVente);
    }

    printf("-----------------------------------------------\n");
    printf("%-25s %15.2f DH\n", "MONTANT TOTAL :", fact->montantTotal);
    printf("===============================================\n");
}




/* ----------------------------------------------------
   RECHERCHER FACTURE
---------------------------------------------------- */
void rechercherFacture() {
    if (nbFactures == 0) {
        printf("Aucune facture enregistrée.\n");
        pauseConsole();
        return;
    }

    int id;
    printf("ID de la facture : ");
    scanf("%d", &id);
    clearBuffer();

    int pos = trouverIndiceFactureParId(id);
    if (pos == -1) {
        printf("Facture introuvable.\n");
    } else {
        afficherFacture(&factures[pos]);
    }

    pauseConsole();
}

/* ----------------------------------------------------
   AFFICHER PAR DATE
---------------------------------------------------- */
void afficherFacturesParDate() {
    if (nbFactures == 0) {
        printf("Aucune facture enregistrée.\n");
        pauseConsole();
        return;
    }

    char date[11];
    printf("Date (JJ/MM/AAAA) : ");
    lireString(date, 11);

    float total = 0;
    int trouve = 0;

    printf("\n=== Factures du %s ===\n", date);
    printf("%-5s %-20s %-15s %12s\n", "ID", "Fournisseur", "Statut", "Montant");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < nbFactures; i++) {
        if (strcmp(factures[i].date, date) == 0) {
            Fournisseur *four = rechercherF_parID(factures[i].idFournisseur);
            char nomFour[30] = "Inconnu";
            if (four) {
                strncpy(nomFour, four->raison_sociale, 29);
                nomFour[29] = '\0';
            }

            printf("%-5d %-20s %-15s %12.2f DH\n",
                   factures[i].id,
                   nomFour,
                   factures[i].statut,
                   factures[i].montantTotal);
            total += factures[i].montantTotal;
            trouve = 1;
        }
    }

    printf("------------------------------------------------------------\n");
    if (!trouve) {
        printf("Aucune facture pour cette date.\n");
    } else {
        printf("Total : %.2f DH\n", total);
    }

    pauseConsole();
}

/* ----------------------------------------------------
   AFFICHER PAR FOURNISSEUR
---------------------------------------------------- */
void afficherFacturesParFournisseur() {
    if (nbFactures == 0) {
        printf("Aucune facture enregistrée.\n");
        pauseConsole();
        return;
    }

    int idFour;
    printf("ID du fournisseur : ");
    scanf("%d", &idFour);
    clearBuffer();

    Fournisseur *four = rechercherF_parID(idFour);
    if (!four) {
        printf("Fournisseur introuvable.\n");
        pauseConsole();
        return;
    }

    float total = 0;
    int count = 0;

    printf("\n=== Factures pour : %s ===\n", four->raison_sociale);
    printf("%-5s %-12s %-15s %12s\n", "ID", "Date", "Statut", "Montant");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < nbFactures; i++) {
        if (factures[i].idFournisseur == idFour) {
            printf("%-5d %-12s %-15s %12.2f DH\n",
                   factures[i].id,
                   factures[i].date,
                   factures[i].statut,
                   factures[i].montantTotal);
            total += factures[i].montantTotal;
            count++;
        }
    }

    printf("------------------------------------------------------------\n");
    if (count == 0) {
        printf("Aucune facture pour ce fournisseur.\n");
    } else {
        printf("Nombre de factures : %d\n", count);
        printf("Total : %.2f DH\n", total);
    }

    pauseConsole();
}

/* ----------------------------------------------------
   AFFICHER TOUTES LES FACTURES
---------------------------------------------------- */
void afficherToutesLesFactures() {
    if (nbFactures == 0) {
        printf("Aucune facture enregistrée.\n");
        pauseConsole();
        return;
    }

    printf("\n===============================================\n");
    printf("       LISTE DE TOUTES LES FACTURES\n");
    printf("===============================================\n");
    printf("%-5s %-12s %-20s %-12s %10s\n",
           "ID", "Date", "Fournisseur", "Statut", "Montant");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < nbFactures; i++) {
        Fournisseur *four = rechercherF_parID(factures[i].idFournisseur);
        char nomFour[25] = "Inconnu";
        if (four) {
            strncpy(nomFour, four->raison_sociale, 24);
            nomFour[24] = '\0';
        }

        printf("%-5d %-12s %-20s %-12s %10.2f DH\n",
               factures[i].id,
               factures[i].date,
               nomFour,
               factures[i].statut,
               factures[i].montantTotal);
    }

    printf("---------------------------------------------------------------\n");
    printf("Total : %d facture(s)\n", nbFactures);
    pauseConsole();
}

/* ----------------------------------------------------
   PAYER UNE FACTURE
---------------------------------------------------- */
void payerFacture() {
    if (nbFactures == 0) {
        printf("Aucune facture enregistrée.\n");
        pauseConsole();
        return;
    }

    int id;
    printf("ID de la facture à payer : ");
    scanf("%d", &id);
    clearBuffer();

    int pos = trouverIndiceFactureParId(id);
    if (pos == -1) {
        printf("Facture introuvable.\n");
        pauseConsole();
        return;
    }

    Facture *fact = &factures[pos];

    if (strcmp(fact->statut, "PAYEE") == 0) {
        printf("Cette facture est déjà payée.\n");
        pauseConsole();
        return;
    }

    printf("\n--- Facture #%d ---\n", fact->id);
    printf("Montant : %.2f DH\n", fact->montantTotal);
    printf("Confirmer le paiement ? (o/n) : ");

    char confirm;
    scanf(" %c", &confirm);
    clearBuffer();

    if (confirm == 'o' || confirm == 'O') {
        strcpy(fact->statut, "PAYEE");
        obtenirDateActuelle(fact->dateReglement, fact->heure);
        sauvegarderFactures();
        printf("Facture payée avec succès.\n");
    } else {
        printf("Paiement annulé.\n");
    }

    pauseConsole();
}

/* ----------------------------------------------------
   SUPPRESSION D'UNE FACTURE
---------------------------------------------------- */
void supprimerFacture() {
    if (nbFactures == 0) {
        printf("Aucune facture enregistrée.\n");
        pauseConsole();
        return;
    }

    int id;
    printf("ID de la facture à supprimer : ");
    scanf("%d", &id);
    clearBuffer();

    int pos = trouverIndiceFactureParId(id);
    if (pos == -1) {
        printf("Facture introuvable.\n");
        pauseConsole();
        return;
    }

    printf("Confirmer la suppression de la facture %d ? (o/n) : ", id);
    char confirm;
    scanf(" %c", &confirm);
    clearBuffer();

    if (confirm == 'o' || confirm == 'O') {
        for (int i = pos; i < nbFactures - 1; i++)
            factures[i] = factures[i + 1];

        nbFactures--;
        sauvegarderFactures();
        printf("Facture supprimée avec succès.\n");
    } else {
        printf("Suppression annulée.\n");
    }

    pauseConsole();
}
