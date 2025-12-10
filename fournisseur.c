#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fournisseurs.h"
#include "utils.h"

Fournisseur fournisseurs[MAX_FOURNISSEURS];
int nbFournisseurs = 0;

/* Fournisseurs + Médicaments déclarés ailleurs */
extern Medicament medicaments[MAX_MED];
extern int nbMedicaments;

/* ================= Sauvegarde ================= */
void sauvegarderF() {
    FILE *f = fopen(FICHIER_F, "wb");
    if (!f) {
        printf("Erreur ouverture fichier.\n");
        return;
    }
    fwrite(&nbFournisseurs, sizeof(int), 1, f);
    fwrite(fournisseurs, sizeof(Fournisseur), nbFournisseurs, f);
    fclose(f);
    printf("Sauvegarde OK.\n");
}

/* ================= Chargement ================= */
void chargerF() {
    FILE *f = fopen(FICHIER_F, "rb");
    if (!f) {
        printf("Aucun fichier fournisseur.\n");
        return;
    }
    fread(&nbFournisseurs, sizeof(int), 1, f);
    fread(fournisseurs, sizeof(Fournisseur), nbFournisseurs, f);
    fclose(f);
    printf("Fournisseurs chargés.\n");
}
/* ================= Ajouter================= */
void AjouterF() {
    if (nbFournisseurs >= MAX_FOURNISSEURS) {
        printf("Table pleine.\n");
        return;
    }

    Fournisseur f;

    // ID
    printf("ID : ");
    while (scanf("%d", &f.fournisseur_id) != 1) {
        printf("ID invalide. Reessayez : ");
        while(getchar() != '\n'); // vider buffer
    }
    getchar(); // consommer le \n

    // Référence code
    printf("Reference code : ");
    lireString(f.reference_code, MAX_CHAR);

    // Raison sociale
    printf("Raison sociale : ");
    lireString(f.raison_sociale, MAX_CHAR);

    // Contact prénom
    printf("Contact prenom : ");
    lireString(f.contact_prenom, MAX_CHAR);

    // Contact nom
    printf("Contact nom : ");
    lireString(f.contact_nom, MAX_CHAR);

    // Téléphone
    do {
        printf("Telephone : ");
        lireString(f.telephone, MAX_CHAR);
    } while(!numeroValide(f.telephone));

    // Email
    do {
        printf("Email : ");
        lireString(f.email, MAX_CHAR);
    } while(!isEmail(f.email));

    // Les autres champs sans validation
    printf("Site web : ");
    lireString(f.site_web, MAX_CHAR);

    printf("Adresse : ");
    lireString(f.adresse_ligne, MAX_CHAR);

    printf("Ville : ");
    lireString(f.ville, MAX_CHAR);

    printf("Province code : ");
    lireString(f.province_code, MAX_CHAR);

    printf("Code postal : ");
    lireString(f.code_postal, MAX_CHAR);

    printf("Pays : ");
    lireString(f.pays, MAX_CHAR);

    printf("Num TVA : ");
    lireString(f.num_tva, MAX_CHAR);

    printf("Forme juridique : ");
    lireString(f.forme_juridique, MAX_CHAR);

    printf("Banque nom : ");
    lireString(f.banque_nom, MAX_CHAR);

    printf("Banque RIB : ");
    lireString(f.banque_rib, MAX_CHAR);

    printf("IBAN : ");
    lireString(f.iban, MAX_CHAR);

    printf("Date inscription : ");
    lireString(f.date_inscription, MAX_CHAR);

    f.nbMedicaments = 0;

    // Ajouter dans le tableau
    fournisseurs[nbFournisseurs++] = f;

    // Sauvegarder
    sauvegarderF();

    printf("Fournisseur ajoute avec succes !\n");
}


/* ================= Afficher ================= */
void afficherF() {
    if (nbFournisseurs == 0) {
        printf("\n!!! Aucun fournisseur enregistre !!!\n");
        return;
    }

    printf("\n==============================================================\n");
    printf("                LISTE DES FOURNISSEURS (%d)                   \n", nbFournisseurs);
    printf("==============================================================\n");

    for (int i = 0; i < nbFournisseurs; i++) {
        printf("\n------------------- FOURNISSEUR #%d -------------------\n", i + 1);
        printf("ID : %d\n", fournisseurs[i].fournisseur_id);
        printf("Reference : %s\n", fournisseurs[i].reference_code);
        printf("Raison sociale : %s\n", fournisseurs[i].raison_sociale);
        printf("Contact : %s %s\n", fournisseurs[i].contact_prenom, fournisseurs[i].contact_nom);
        printf("Telephone : %s\n", fournisseurs[i].telephone);
        printf("Email : %s\n", fournisseurs[i].email);
        printf("Site web : %s\n", fournisseurs[i].site_web);
        printf("Adresse : %s, %s, %s, %s, %s\n",
               fournisseurs[i].adresse_ligne,
               fournisseurs[i].ville,
               fournisseurs[i].province_code,
               fournisseurs[i].code_postal,
               fournisseurs[i].pays);
        printf("Num TVA : %s\n", fournisseurs[i].num_tva);
        printf("Forme juridique : %s\n", fournisseurs[i].forme_juridique);
        printf("Banque : %s, RIB : %s, IBAN : %s\n",
               fournisseurs[i].banque_nom,
               fournisseurs[i].banque_rib,
               fournisseurs[i].iban);
        printf("Date inscription : %s\n", fournisseurs[i].date_inscription);
        printf("Nombre de medicaments lies : %d\n", fournisseurs[i].nbMedicaments);
        printf("---------------------------------------------------------\n");
    }

    printf("\nAppuyez sur Entree pour continuer...");
    getchar();
}


/* ================= Modifier ================= */
void modifierF() {
    int id;
    printf("ID à modifier : ");
    scanf("%d", &id);

    Fournisseur *f = rechercherF_parID(id);
    if (!f) {
        printf("Introuvable.\n");
        return;
    }

    lireString(f->raison_sociale, MAX_CHAR);
    lireString(f->telephone, MAX_CHAR);
    lireString(f->email, MAX_CHAR);

    sauvegarderF();
}

/* ================= Recherche ================= */
Fournisseur* rechercherF_parID(int id) {
    for (int i = 0; i < nbFournisseurs; i++)
        if (fournisseurs[i].fournisseur_id == id)
            return &fournisseurs[i];
    return NULL;
}

/* ================= Lier Médicaments ================= */
void lierMedAFournisseur(int fournisseurID, int medicamentID) {
    Fournisseur *f = rechercherF_parID(fournisseurID);
    if (!f) {
        printf("Fournisseur introuvable.\n");
        return;
    }

    if (f->nbMedicaments >= MAX_MED_PAR_FOURNISSEUR) {
        printf("Limite atteinte.\n");
        return;
    }

    f->medicaments_ids[f->nbMedicaments++] = medicamentID;
    sauvegarderF();
}


 void gestionFournisseurMenu() {
    int fChoice;
    do {
        printf("\n--- Gestion Fournisseurs ---\n");
        printf("1. Ajouter Fournisseur\n");
        printf("2. Afficher Fournisseurs\n");
        printf("3. Modifier Fournisseur\n");
        printf("4. Supprimer Fournisseur\n");
        printf("5. Rechercher Fournisseur par ID\n");
        printf("6. Retour\n");
        printf("Choix: ");
        scanf("%d", &fChoice);
        getchar(); // consommer le \n

        switch(fChoice) {
            case 1: // Ajout
                 AjouterF();
                sauvegarderF();
                printf("\nFournisseur ajoute avec succes.\n");
                break;

            case 2: // Affichage
                afficherF();

                break;

            case 3: { // Modification
                int id;
                printf("ID du fournisseur à modifier: ");
                scanf("%d", &id);
                getchar();

                Fournisseur *f = rechercherF_parID(id);
                if (f) {
                    printf("Nouveau nom (actuel : %s) : ", f->raison_sociale);
                    lireString(f->raison_sociale, MAX_CHAR);

                    printf("Nouveau prenom contact (actuel : %s) : ", f->contact_prenom);
                    lireString(f->contact_prenom, MAX_CHAR);

                    printf("Nouveau nom contact (actuel : %s) : ", f->contact_nom);
                    lireString(f->contact_nom, MAX_CHAR);

                    printf("Nouveau telephone (actuel : %s) : ", f->telephone);
                    do {
                        lireString(f->telephone, MAX_CHAR);
                    } while(!numeroValide(f->telephone));

                    printf("Nouvel email (actuel : %s) : ", f->email);
                    do {
                        lireString(f->email, MAX_CHAR);
                    } while(!isEmail(f->email));

                    sauvegarderF();
                    printf("\nFournisseur modifie avec succes.\n");
                } else {
                    printf("\nFournisseur non trouvé.\n");
                }
                break;
            }

            case 4: { // Suppression
                int id;
                printf("ID du fournisseur à supprimer: ");
                scanf("%d", &id);
                getchar();

                Fournisseur *f = rechercherF_parID(id);
                if (f) {
                    int pos = f - fournisseurs;
                    for (int i = pos; i < nbFournisseurs - 1; i++)
                        fournisseurs[i] = fournisseurs[i + 1];
                    nbFournisseurs--;
                    sauvegarderF();
                    printf("\nFournisseur supprime avec succes.\n");
                } else {
                    printf("\nFournisseur non trouve.\n");
                }
                break;
            }

            case 5: { // Recherche par ID
                int id;
                printf("ID du fournisseur à rechercher: ");
                scanf("%d", &id);
                getchar();

                Fournisseur *f = rechercherF_parID(id);
                if (f) {
                    printf("\n--- Fournisseur trouve ---\n");
                    printf("ID : %d\n", f->fournisseur_id);
                    printf("Reference : %s\n", f->reference_code);
                    printf("Raison sociale : %s\n", f->raison_sociale);
                    printf("Contact : %s %s\n", f->contact_prenom, f->contact_nom);
                    printf("Telephone : %s\n", f->telephone);
                    printf("Email : %s\n", f->email);
                    printf("Site web : %s\n", f->site_web);
                    printf("Adresse : %s, %s, %s, %s, %s\n",
                           f->adresse_ligne,
                           f->ville,
                           f->province_code,
                           f->code_postal,
                           f->pays);
                    printf("Num TVA : %s\n", f->num_tva);
                    printf("Forme juridique : %s\n", f->forme_juridique);
                    printf("Banque : %s, RIB : %s, IBAN : %s\n",
                           f->banque_nom,
                           f->banque_rib,
                           f->iban);
                    printf("Date inscription : %s\n", f->date_inscription);
                    printf("Nombre de medicaments lies : %d\n", f->nbMedicaments);
                    printf("-------------------------------\n");
                    printf("\nAppuyez sur Entree pour continuer...");
                    getchar();
                } else {
                    printf("\nFournisseur non trouve.\n");
                }
                break;
            }

            case 6:
                printf("Retour au menu precedent.\n");
                break;

            default:
                printf("Choix invalide !\n");
        }

    } while(fChoice != 6);
}


