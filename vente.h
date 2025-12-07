#ifndef VENTE_H
#define VENTE_H

#include "Client.h"

#define MAX_LIGNES_VENTE 20

// Une ligne de vente : référence seulement l'ID du médicament
typedef struct {
    int   idMedicament;   // correspond à Medicament.medicament_id
    int   quantite;
    float prixUnitaire;   // prix au moment de la vente
    float sousTotal;      // prixUnitaire * quantite
} LigneVente;

// Structure principale d'une vente
typedef struct {
    int   id;
    Client client;
    char  date[11];       // "JJ/MM/AAAA"
    char  heure[9];       // "HH:MM:SS"

    LigneVente lignes[MAX_LIGNES_VENTE];
    int   nbLignes;

    float montantTotal;
    float montantPaye;
    float monnaieRendue;
    char  modePaiement[20];
} Vente;

// Prototypes des fonctions
void menuVentes();
Vente effectuerNouvelleVente();
void afficherRecu(Vente *v);
void rechercherVente();
void afficherVentesParDate();
void afficherVentesParClient();
void afficherToutesLesVentes();
void statistiquesVentes();
void modifierVente();
void supprimerVente();
void obtenirDateActuelle(char *date, char *heure);

#endif
