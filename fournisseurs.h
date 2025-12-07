#ifndef FOURNISSEUR_H
#define FOURNISSEUR_H

#define MAX_CHAR 100
#define MAX 100
#define NOM_FICHIER "fournisseurs.bin"

typedef struct {
    int fournisseur_id;
    char reference_code[MAX_CHAR];
    char raison_sociale[MAX_CHAR];
    char nom_commercial[MAX_CHAR];
    char contact_prenom[MAX_CHAR];
    char contact_nom[MAX_CHAR];
    char poste[MAX_CHAR];
    char telephone_fixe[MAX_CHAR];
    char telephone_mobile[MAX_CHAR];
    char email[MAX_CHAR];
    char site_web[MAX_CHAR];
    char adresse_ligne1[MAX_CHAR];
    char adresse_ligne2[MAX_CHAR];
    char ville[MAX_CHAR];
    char province_code[MAX_CHAR];
    char code_postal[MAX_CHAR];
    char pays[MAX_CHAR];
    char num_identification_fiscale[MAX_CHAR];
    char num_tva[MAX_CHAR];
    char forme_juridique[MAX_CHAR];
    char banque_nom[MAX_CHAR];
    char banque_rib[MAX_CHAR];
    char iban[MAX_CHAR];
    char swift_bic[MAX_CHAR];
    char conditions_paiement[MAX_CHAR];
    char devise_delivrance[MAX_CHAR];
    int delai_livraison_jours;
    char moyen_transport_prefere[MAX_CHAR];
    int actif;
    char date_inscription[MAX_CHAR];
    char notes[MAX_CHAR];
} Fournisseur;

/* ==== Fonctions ==== */
/* ===== CRUD ===== */
Fournisseur creerFournisseur();
void afficherFournisseur(Fournisseur f);
void modifierFournisseur(Fournisseur *f);

/* ===== Recherche ===== */
Fournisseur* rechercherFournisseurParID(Fournisseur tab[], int n, int id);
int rechercherIndexFournisseurParNom(Fournisseur tab[], int n, char nom[]);
int rechercherIndexFournisseurParID(Fournisseur tab[], int n, int id);
int existeFournisseur(Fournisseur tab[], int n, int id);

/* ===== Tri ===== */
void trierFournisseursParNom(Fournisseur tab[], int n);
void trierFournisseursParPays(Fournisseur tab[], int n);
void trierFournisseursParDate(Fournisseur tab[], int n);

/* ===== Filtres ===== */
void filtrerFournisseursActifs(Fournisseur tab[], int n);
void filtrerFournisseursParRegion(Fournisseur tab[], int n, char region[]);

/* ===== Affichages spécifiques ===== */
void afficherTousLesFournisseurs(Fournisseur tab[], int n);
void afficherFournisseurResume(Fournisseur f);
void afficherFournisseursParPays(Fournisseur tab[], int n, char pays[]);

/* ===== Outils ===== */
int chargerFournisseursDepuisFichier(char *nomFichier, Fournisseur tab[]);
int sauvegarderFournisseursDansFichier(char *nomFichier, Fournisseur tab[], int n);
int compterFournisseursActifs(Fournisseur tab[], int n);

/* ===== Statistiques ===== */
double tauxFournisseursActifs(Fournisseur tab[], int n);
int fournisseurPlusRapide(Fournisseur tab[], int n);

#endif
