#include <stdlib.h>
#include <string.h>
#include "fournisseurs.h"
#include "utils.h"

Fournisseur fournisseurs[MAX];
int nbFournisseurs = 0;

// ========================= Création =========================
Fournisseur creerFournisseur() {
    Fournisseur f;
    char tmp[100];

    printf("ID du fournisseur: ");
    lireString(tmp, 10);
    f.fournisseur_id = atoi(tmp);

    printf("Reference code: "); lireString(f.reference_code, MAX_CHAR);
    printf("Raison sociale: "); lireString(f.raison_sociale, MAX_CHAR);
    printf("Nom commercial: "); lireString(f.nom_commercial, MAX_CHAR);
    printf("Prenom du contact: "); lireString(f.contact_prenom, MAX_CHAR);
    printf("Nom du contact: "); lireString(f.contact_nom, MAX_CHAR);
    printf("Poste du contact: "); lireString(f.poste, MAX_CHAR);

    do {
        printf("Telephone fixe: "); lireString(f.telephone_fixe, MAX_CHAR);
        if (!isNumber(f.telephone_fixe)) printf("? Numero invalide!\n");
        else break;
    } while(1);

    do {
        printf("Telephone mobile: "); lireString(f.telephone_mobile, MAX_CHAR);
        if (!isNumber(f.telephone_mobile)) printf("? Numero invalide!\n");
        else break;
    } while(1);

    do {
        printf("Email: "); lireString(f.email, MAX_CHAR);
        if (!isEmail(f.email)) printf("? Email invalide!\n");
        else break;
    } while(1);

    printf("Site web: "); lireString(f.site_web, MAX_CHAR);
    printf("Adresse ligne 1: "); lireString(f.adresse_ligne1, MAX_CHAR);
    printf("Adresse ligne 2: "); lireString(f.adresse_ligne2, MAX_CHAR);
    printf("Ville: "); lireString(f.ville, MAX_CHAR);
    printf("Province code: "); lireString(f.province_code, MAX_CHAR);
    printf("Code postal: "); lireString(f.code_postal, MAX_CHAR);
    printf("Pays: "); lireString(f.pays, MAX_CHAR);
    printf("Num identification fiscale: "); lireString(f.num_identification_fiscale, MAX_CHAR);
    printf("Num TVA: "); lireString(f.num_tva, MAX_CHAR);
    printf("Forme juridique: "); lireString(f.forme_juridique, MAX_CHAR);
    printf("Banque nom: "); lireString(f.banque_nom, MAX_CHAR);
    printf("RIB: "); lireString(f.banque_rib, MAX_CHAR);
    printf("IBAN: "); lireString(f.iban, MAX_CHAR);
    printf("SWIFT/BIC: "); lireString(f.swift_bic, MAX_CHAR);
    printf("Conditions paiement: "); lireString(f.conditions_paiement, MAX_CHAR);
    printf("Devise delivrance: "); lireString(f.devise_delivrance, MAX_CHAR);
    printf("Delai livraison (jours): "); lireString(tmp, 10); f.delai_livraison_jours = atoi(tmp);
    printf("Moyen transport prefere: "); lireString(f.moyen_transport_prefere, MAX_CHAR);
    printf("Actif (1=oui, 0=non): "); lireString(tmp, 10); f.actif = atoi(tmp);
    printf("Date inscription (JJ/MM/AAAA): "); lireString(f.date_inscription, MAX_CHAR);
    printf("Notes: "); lireString(f.notes, MAX_CHAR);

    return f;
}

// ========================= Affichage =========================
void afficherFournisseur(Fournisseur f) {
    printf("\n=== Fournisseur ===\n");
    printf("ID: %d\nReference: %s\nRaison sociale: %s\nNom commercial: %s\n",
           f.fournisseur_id, f.reference_code, f.raison_sociale, f.nom_commercial);
    printf("Contact: %s %s (%s)\nTel fixe: %s, Tel mobile: %s\nEmail: %s\n",
           f.contact_prenom, f.contact_nom, f.poste, f.telephone_fixe, f.telephone_mobile, f.email);
    printf("Adresse: %s, %s, %s, %s, %s\nPays: %s\n",
           f.adresse_ligne1, f.adresse_ligne2, f.ville, f.province_code, f.code_postal, f.pays);
    printf("Banque: %s, RIB: %s, IBAN: %s, SWIFT: %s\n",
           f.banque_nom, f.banque_rib, f.iban, f.swift_bic);
    printf("Paiement: %s, Devise: %s\nDelai livraison: %d jours, Transport: %s\n",
           f.conditions_paiement, f.devise_delivrance, f.delai_livraison_jours, f.moyen_transport_prefere);
    printf("Actif: %s, Date inscription: %s\nNotes: %s\n",
           f.actif ? "Oui" : "Non", f.date_inscription, f.notes);
}

// ========================= Modification =========================
void modifierFournisseur(Fournisseur *f) {
    char tmp[MAX_CHAR];
    printf("\n--- Modifier fournisseur ID %d ---\n", f->fournisseur_id);

    printf("Nouveau nom commercial (laisser vide pour garder): ");
    lireString(tmp, MAX_CHAR);
    if (strlen(tmp) > 0) strcpy(f->nom_commercial, tmp);

    printf("Nouveau telephone mobile (laisser vide pour garder): ");
    lireString(tmp, MAX_CHAR);
    if (strlen(tmp) > 0 && isNumber(tmp)) strcpy(f->telephone_mobile, tmp);

    printf("Nouvel email (laisser vide pour garder): ");
    lireString(tmp, MAX_CHAR);
    if (strlen(tmp) > 0 && isEmail(tmp)) strcpy(f->email, tmp);

    printf("Actif? (1=oui, 0=non, -1 pour garder): ");
    lireString(tmp, 10);
    int val = atoi(tmp);
    if (val == 0 || val == 1) f->actif = val;

    printf("Notes (laisser vide pour garder): ");
    lireString(tmp, MAX_CHAR);
    if (strlen(tmp) > 0) strcpy(f->notes, tmp);
}

// ========================= Recherche =========================
Fournisseur* rechercherFournisseurParID(Fournisseur tab[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (tab[i].fournisseur_id == id)
            return &tab[i];
    return NULL;
}

int rechercherIndexFournisseurParNom(Fournisseur tab[], int n, char nom[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(tab[i].nom_commercial, nom) == 0)
            return i;
    return -1; // non trouvé
}

int existeFournisseur(Fournisseur tab[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (tab[i].fournisseur_id == id)
            return 1;
    return 0;
}
// ===== Filtres =====
void filtrerFournisseursActifs(Fournisseur tab[], int n) {
    for (int i = 0; i < n; i++)
        if (tab[i].actif)
            afficherFournisseur(tab[i]);
}

void filtrerFournisseursParRegion(Fournisseur tab[], int n, char region[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(tab[i].province_code, region) == 0)
            afficherFournisseur(tab[i]);
}
// ===== Affichage résumé =====
void afficherFournisseurResume(Fournisseur f) {
    printf("ID: %d | Nom: %s | Tel: %s | Email: %s | Actif: %s\n",
           f.fournisseur_id, f.nom_commercial, f.telephone_mobile, f.email,
           f.actif ? "Oui" : "Non");
}

// ===== Affichage tous les fournisseurs =====
void afficherTousLesFournisseurs(Fournisseur tab[], int n) {
    for (int i = 0; i < n; i++)
        afficherFournisseur(tab[i]);
}

// ===== Affichage par pays =====
void afficherFournisseursParPays(Fournisseur tab[], int n, char pays[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(tab[i].pays, pays) == 0)
            afficherFournisseur(tab[i]);
}
// ===== Outils =====
int chargerFournisseursDepuisFichier(char *nomFichier, Fournisseur tab[]) {
    FILE *f = fopen(nomFichier, "rb");
    if (!f) return 0;
    int n = 0;
    while (fread(&tab[n], sizeof(Fournisseur), 1, f) == 1) n++;
    fclose(f);
    return n;
}


int sauvegarderFournisseursDansFichier(char *nomFichier, Fournisseur tab[], int n) {
    FILE *f = fopen(nomFichier, "wb");
    if (!f) return 0;
    fwrite(tab, sizeof(Fournisseur), n, f);
    fclose(f);
    return 1;
}

int compterFournisseursActifs(Fournisseur tab[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (tab[i].actif) count++;
    return count;
}
// ===== Statistiques =====
double tauxFournisseursActifs(Fournisseur tab[], int n) {
    int actifs = compterFournisseursActifs(tab, n);
    return n > 0 ? (double)actifs / n * 100.0 : 0.0;
}

int fournisseurPlusRapide(Fournisseur tab[], int n) {
    if (n == 0) return -1;
    int index = 0;
    for (int i = 1; i < n; i++)
        if (tab[i].delai_livraison_jours < tab[index].delai_livraison_jours)
            index = i;
    return index;
}

