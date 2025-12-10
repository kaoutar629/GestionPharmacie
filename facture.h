#ifndef FACTURE_H
#define FACTURE_H

#define MAX_FACTURES 500
#define MAX_LIGNES_FACTURE 50

typedef struct {
    int idVente;
    float montantVente;
} LigneFacture;

typedef struct {
    int id;
    int idFournisseur;
    int nbLignes;
    LigneFacture lignes[MAX_LIGNES_FACTURE];
    float montantTotal;
    char statut[20];
    char date[11];
    char heure[9];
    char dateReglement[11];
} Facture;

// Variables globales externes
extern Facture factures[MAX_FACTURES];
extern int nbFactures;

// Prototypes des fonctions
void sauvegarderFactures();
void chargerFactures();
void menuFactures();
Facture effectuerNouvelleFacture();
void afficherFacture(Facture *fact);
void rechercherFacture();
void afficherFacturesParDate();
void afficherFacturesParFournisseur();
void afficherToutesLesFactures();
void payerFacture();
void supprimerFacture();
void obtenirDateActuelle(char *date, char *heure);

#endif
