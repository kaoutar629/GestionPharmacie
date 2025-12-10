	#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "medicaments.h"
#include "utils.h"

#define FICHIER "medicaments.bin"
#define MAX_MED 100

// Table global
Medicament med[MAX_MED];
int nbMed = 0;


//------------------GESTION FICHIER------------------
// Charger les medicaments depuis le fichier
void chargerMed() {
    FILE *f = fopen(FICHIER, "rb");
    if (!f) {
        nbMed = 0;
        return;
    }
    //on lit le nombre de medicaments
    fread(&nbMed, sizeof(int), 1, f);

    // on lit toute la liste
    fread(med, sizeof(Medicament), nbMed, f);

    fclose(f);
}

// Sauvegarder
void sauvegarderMed() {
    FILE *f = fopen(FICHIER, "wb");
    if (!f) {
        printf("Erreur lors de la sauvegarde.\n");
        return;
    }
    //on ecrit le nombre des medicaments
    fwrite(&nbMed, sizeof(int), 1, f);

    // on ecrit toute la liste
    fwrite(med, sizeof(Medicament), nbMed, f);

    fclose(f);
}

int estExiste(int id) {
    for (int i = 0; i < nbMed; i++) {
        if (med[i].medicament_id == id)
            return i;   // retourne son index
    }
    return -1; // s'il n'existe pas
}

//---------CRUD------------
void ajouterMed() {
    Medicament nouveauMed;
    char tmp[100];
    int id;

    printf("\n=== AJOUT D'UN NOUVEAU MEDICAMENT ===\n");
    printf("ID du medicament: "); scanf("%d", &id);
getchar();
    nouveauMed.medicament_id = id;
    int idx = estExiste(id);

    // s'il existe on incremente la qtte dans le stock
    if (idx != -1) {
        int q;
        printf("Ce medicament existe deja (ID: %d).\n", nouveauMed.medicament_id);
        printf("Quantite a ajouter: ");
        scanf("%d", &q);
        getchar();

        med[idx].stock_actuel += q;
        sauvegarderMed();
        printf("Stock mis a jour avec succes !\n");
        printf("Nouveau stock: %d\n", med[idx].stock_actuel);
        return;
    }

    if (nbMed >= MAX_MED) {
        printf("Stock plein, impossible d'ajouter.\n");
        return;
    }

    // sinon on cree un nouveau medicament
    printf("Code barre: "); lireString(nouveauMed.code_barre, MAX_CHAR);
    printf("Nom commercial: "); lireString(nouveauMed.nom_commercial, MAX_CHAR);
    printf("Nom scientifique: "); lireString(nouveauMed.nom_scientifique, MAX_CHAR);
    printf("Categorie: "); lireString(nouveauMed.categorie, MAX_CHAR);
    printf("Forme pharmaceutique: "); lireString(nouveauMed.forme_pharmaceutique, MAX_CHAR);
    printf("Dosage: "); lireString(nouveauMed.dosage, MAX_CHAR);
    printf("Unite dosage: "); lireString(nouveauMed.unite_dosage, MAX_CHAR);
    printf("Presentation: "); lireString(nouveauMed.presentation, MAX_CHAR);
    printf("Fabricant: "); lireString(nouveauMed.fabricant, MAX_CHAR);
    printf("Pays origine: "); lireString(nouveauMed.pays_origine, MAX_CHAR);
    printf("Date fabrication (JJ/MM/AAAA): "); lireString(nouveauMed.date_fabrication, MAX_CHAR);
    printf("Date expiration (JJ/MM/AAAA): "); lireString(nouveauMed.date_expiration, MAX_CHAR);
    printf("Stock actuel: "); lireString(tmp, 10); nouveauMed.stock_actuel = atoi(tmp);
    printf("Stock min: "); lireString(tmp, 10); nouveauMed.stock_min = atoi(tmp);
    printf("Emplacement stock: "); lireString(nouveauMed.emplacement_stock, MAX_CHAR);
    printf("Prix achat: "); lireString(tmp, 20); nouveauMed.prix_achat = atof(tmp);
    printf("Prix vente: "); lireString(tmp, 20); nouveauMed.prix_vente = atof(tmp);
    printf("Mode administration: "); lireString(nouveauMed.mode_administration, MAX_CHAR);
    printf("Ordonnance obligatoire (oui/non): "); lireString(nouveauMed.ordonnance_obligatoire, MAX_CHAR);

    med[nbMed++] = nouveauMed;
    sauvegarderMed();
    printf("\n*** Medicament ajoute avec succes ! ***\n");
    printf("Total medicaments: %d\n", nbMed);
}

void afficherMed() {
    if (nbMed == 0) {
        printf("\n!!! Aucun medicament dans la base de donnees !!!\n");
        printf("Appuyez sur Entree pour continuer...");
        getchar();
        return;
    }

    printf("\n");
    printf("===============================================================\n");
    printf("           LISTE DE TOUS LES MEDICAMENTS (%d)                \n", nbMed);
    printf("===============================================================\n");

    for (int i = 0; i < nbMed; i++) {
        printf("\n");
        printf("===================== MEDICAMENT #%d =====================\n", i+1);
        printf("ID: %d\n", med[i].medicament_id);

        printf("Code barre: %s\n", med[i].code_barre);
        printf("Nom commercial: %s\n", med[i].nom_commercial);
        printf("Nom scientifique: %s\n", med[i].nom_scientifique);
        printf("Categorie: %s\n", med[i].categorie);
        printf("Forme pharmaceutique: %s\n", med[i].forme_pharmaceutique);
        printf("Dosage: %s %s\n", med[i].dosage, med[i].unite_dosage);
        printf("Presentation: %s\n", med[i].presentation);
        printf("Fabricant: %s\n", med[i].fabricant);
        printf("Pays origine: %s\n", med[i].pays_origine);
        printf("Date fabrication: %s\n", med[i].date_fabrication);
        printf("Date expiration: %s\n", med[i].date_expiration);
        printf("Stock actuel: %d unites\n", med[i].stock_actuel);
        printf("Stock minimum: %d unites\n", med[i].stock_min);
        printf("Emplacement: %s\n", med[i].emplacement_stock);
        printf("Prix achat: %.2f DH\n", med[i].prix_achat);
        printf("Prix vente: %.2f DH\n", med[i].prix_vente);
        printf("Mode administration: %s\n", med[i].mode_administration);
        printf("Ordonnance obligatoire: %s\n", med[i].ordonnance_obligatoire);

        printf("=======================================================\n");
    }

    printf("\n*** Total: %d medicament(s) affiche(s) ***\n", nbMed);
    printf("\nAppuyez sur Entree pour continuer...");
    getchar();
}

void modifierMed() {
    int id;
    char tmp[100];
    printf("ID du medicament a modifier: ");
    scanf(" %d", &id);
    getchar();

    int idx = estExiste(id);
    if (idx == -1) {
        printf("Medicament non trouve.\n");
        return;
    }

    printf("\n--- Modification du medicament ID: %d ---\n", med[idx].medicament_id);
    printf("Nouveau Code barre [%s]: ", med[idx].code_barre);
    lireString(med[idx].code_barre, MAX_CHAR);
    printf("Nouveau Nom commercial [%s]: ", med[idx].nom_commercial);
    lireString(med[idx].nom_commercial, MAX_CHAR);
    printf("Nouveau Nom scientifique [%s]: ", med[idx].nom_scientifique);
    lireString(med[idx].nom_scientifique, MAX_CHAR);
    printf("Nouvelle Categorie [%s]: ", med[idx].categorie);
    lireString(med[idx].categorie, MAX_CHAR);
    printf("Nouvelle Forme pharmaceutique [%s]: ", med[idx].forme_pharmaceutique);
    lireString(med[idx].forme_pharmaceutique, MAX_CHAR);
    printf("Nouveau Dosage [%s]: ", med[idx].dosage);
    lireString(med[idx].dosage, MAX_CHAR);
    printf("Nouvelle Unite dosage [%s]: ", med[idx].unite_dosage);
    lireString(med[idx].unite_dosage, MAX_CHAR);
    printf("Presentation [%s]: ", med[idx].presentation);
    lireString(med[idx].presentation, MAX_CHAR);
    printf("Fabricant [%s]: ", med[idx].fabricant);
    lireString(med[idx].fabricant, MAX_CHAR);
    printf("Pays origine [%s]: ", med[idx].pays_origine);
    lireString(med[idx].pays_origine, MAX_CHAR);
    printf("Date fabrication (JJ/MM/AAAA) [%s]: ", med[idx].date_fabrication);
    lireString(med[idx].date_fabrication, MAX_CHAR);
    printf("Date expiration (JJ/MM/AAAA) [%s]: ", med[idx].date_expiration);
    lireString(med[idx].date_expiration, MAX_CHAR);
    printf("Nouveau Stock actuel [%d]: ", med[idx].stock_actuel);
    lireString(tmp, 10);
    if (strlen(tmp) > 0) med[idx].stock_actuel = atoi(tmp);
    printf("Nouveau Stock min [%d]: ", med[idx].stock_min);
    lireString(tmp, 10);
    if (strlen(tmp) > 0) med[idx].stock_min = atoi(tmp);
    printf("Emplacement stock [%s]: ", med[idx].emplacement_stock);
    lireString(med[idx].emplacement_stock, MAX_CHAR);
    printf("Nouveau Prix achat [%.2f]: ", med[idx].prix_achat);
    lireString(tmp, 20);
    if (strlen(tmp) > 0) med[idx].prix_achat = atof(tmp);
    printf("Nouveau Prix vente [%.2f]: ", med[idx].prix_vente);
    lireString(tmp, 20);
    if (strlen(tmp) > 0) med[idx].prix_vente = atof(tmp);
    printf("Mode administration [%s]: ", med[idx].mode_administration);
    lireString(med[idx].mode_administration, MAX_CHAR);
    printf("Ordonnance obligatoire (oui/non) [%s]: ", med[idx].ordonnance_obligatoire);
    lireString(med[idx].ordonnance_obligatoire, MAX_CHAR);
    sauvegarderMed();
    printf("\nMedicament modifie avec succes !\n");
}

void vendreMedicament() {
    int id ;
    int q;

    printf("ID du medicament a vendre: ");
    scanf(" %d", &id);

    int idx = estExiste(id);
    if (idx == -1) {
        printf("Medicament introuvable.\n");
        return;
    }

    printf("Quantite a vendre: ");
    scanf("%d", &q);

    if (q <= 0) {
        printf("Quantite invalide.\n");
        return;
    }

    if (med[idx].stock_actuel < q) {
        printf("Stock insuffisant ! Stock actuel: %d\n", med[idx].stock_actuel);
        return;
    }

    med[idx].stock_actuel -= q;
    sauvegarderMed();

    float montant = med[idx].prix_vente * q;
    printf("\n=== Vente effectuee avec succes ===\n");
    printf("Medicament: %s\n", med[idx].nom_commercial);
    printf("Quantite vendue: %d\n", q);
    printf("Prix unitaire: %.2f DH\n", med[idx].prix_vente);
    printf("Montant total: %.2f DH\n", montant);
    printf("Stock restant: %d\n", med[idx].stock_actuel);
}

// -----------RECHERCHE---------------
Medicament* chercherMedParId(int id) {
    int idx = estExiste(id);
    if (idx != -1) return &med[idx];
    return NULL;
    }


void chercherMedParNom(char *nom_commercial) {
    int trouve = 0;
    printf("\n=== Resultats pour le nom: %s ===\n", nom_commercial);
    for (int i = 0; i < nbMed; i++) {
        if (strstr(med[i].nom_commercial, nom_commercial) != NULL) {
            printf("\n--- Medicament trouve ---\n");
            printf("ID: %d\n", med[i].medicament_id);
            printf("Nom commercial: %s\n", med[i].nom_commercial);
            printf("Nom scientifique: %s\n", med[i].nom_scientifique);
            printf("Categorie: %s\n", med[i].categorie);
            printf("Stock: %d\n", med[i].stock_actuel);
            printf("Prix vente: %.2f DH\n", med[i].prix_vente);
            printf("---------------------------------------------------------------\n");
            trouve = 1;
        }
    }
    if (!trouve) printf("Aucun medicament trouve.\n");
}

void rechercherMedParPrefixe(char *prefix) {
    int longueur = strlen(prefix);
    int trouve = 0;
    printf("\n=== Resultats pour \"%s\" ===\n", prefix);
    for (int i = 0; i < nbMed; i++) {
        if (strncmp(med[i].nom_commercial, prefix, longueur) == 0) {
            printf("\nID: %d - %s (Stock: %d)\n",
                   med[i].medicament_id,
                   med[i].nom_commercial,
                   med[i].stock_actuel);
            trouve = 1;
        }
    }
    if (!trouve) printf("Aucun medicament trouve avec ce prefixe.\n");
}

void chercherMedParCat(char *cat) {
    int trouve = 0;
    printf("\n=== Resultats pour la categorie: %s ===\n", cat);
    for (int i = 0; i < nbMed; i++) {
        if (strcmp(med[i].categorie, cat) == 0) {
            printf("\nID: %d\n", med[i].medicament_id);
            printf("Nom: %s\n", med[i].nom_commercial);
            printf("Categorie: %s\n", med[i].categorie);
            printf("Stock: %d\n", med[i].stock_actuel);
            printf("Prix: %.2f DH\n", med[i].prix_vente);
            printf("---------------------------------------------------------------\n");
            trouve = 1;
        }
    }
    if (!trouve) printf("Aucun medicament trouve.\n");
}

//----------STATISTIQUES--------

// Nombre total des medicaments
int nombreMedicaments() {
    printf("Nombre de medicaments dans le stock: %d\n", nbMed);
    return nbMed;
}

// Nombre total par categorie
int nombreMedParCat(char *cat) {
    int cmp = 0;
    for (int i = 0; i < nbMed; i++)
        if (strcmp(med[i].categorie, cat) == 0) cmp++;
    return cmp;
}

// Prix moyen
float PrixMoyenAchat() {
    if (nbMed == 0) return 0.0f;
    float somme = 0.0f;
    for (int i = 0; i < nbMed; i++) {
        somme += med[i].prix_achat;
    }
    return somme / nbMed;
}

// Medicament le plus cher
Medicament MedPlusCher() {
    Medicament maxMed = med[0];
    for (int i = 1; i < nbMed; i++)
        if (med[i].prix_achat > maxMed.prix_achat) maxMed = med[i];
    return maxMed;
}

// Medicament le moins cher
Medicament MedMoinsCher() {
    Medicament minMed = med[0];
    for (int i = 1; i < nbMed; i++)
        if (med[i].prix_achat < minMed.prix_achat) minMed = med[i];
    return minMed;
}


void gestionMedicamentsMenu() {
    int medChoice;
    do {
        printf("\n--- Gestion Medicaments ---\n");
        printf("1. Afficher tous les medicaments\n");
        printf("2. Ajouter un medicament\n");
        printf("3. Modifier un medicament\n");
        printf("4. Vendre un medicament\n");
        printf("5. Rechercher un medicament par ID\n");
        printf("6. Rechercher un medicament par nom\n");
        printf("7. Retour\n");
        printf("Choix: ");
        scanf("%d", &medChoice);
        getchar();  // pour consommer le \n après scanf

        switch(medChoice) {
            case 1:
                afficherMed();
                break;
            case 2:
                ajouterMed();
                break;
            case 3: {
                int id;
                modifierMed(id);
                break;
            }
            case 4: {
                int id, quantite;
                vendreMedicament(id, quantite);
                break;
            }
            case 5: {
                int id;
                Medicament *m = chercherMedParId(id);
                if(m) {
                    // Vous pouvez créer une fonction pour afficher un seul médicament
                    afficherMed(*m);
                } else {
                    printf("Medicament non trouve.\n");
                }
                break;
            }
            case 6: {
                char nom[MAX_CHAR];
                printf("Nom commercial du médicament: ");
                fgets(nom, MAX_CHAR, stdin);
                nom[strcspn(nom, "\n")] = 0; // enlever le \n
                chercherMedParNom(nom);
                break;
            }
            case 7:
                break;
            default:
                printf("Choix invalide !\n");
        }

    } while(medChoice != 7);
}



