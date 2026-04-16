#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nom[30];
    char prenom[20];
    char dateNaissance[11];
    char section[20];
    int groupe;
} Etudiant;

typedef struct {
    char nom[50];
    float coeff;
    float moyenne;
} Matiere;

typedef struct {
    char nom[50];
    float coeffModule;
    Matiere matieres[2];
    float moyenneModule;
} Module;


// Saisie et calcul de la moyenne d'une matiere selon le regime
void saisirMatiere(Matiere *m) {
    int choix;
    float note1, note2, noteExamen;

    printf("\n  >> Matiere : %s (Coefficient %.1f)\n", m->nom, m->coeff);
    printf("1. Regime Mixte       (DS 30%% + Examen 70%%)\n");
    printf("2. Regime Special     (Presence 20%% + TP/Projet 10%% + Examen 70%%)\n");
    printf("3. Note Unique        (Examen 100%%)\n");

    // Controle du choix de regime
    do {
        printf("Choix : ");
        scanf("%d", &choix);
        if (choix < 1 || choix > 3)
            printf("  [Erreur] Entrez 1, 2 ou 3.\n");
    } while (choix < 1 || choix > 3);

    if (choix == 1) {
        do {
            printf("Note DS (sur 20) : ");
            scanf("%f", &note1);
            if (note1 < 0 || note1 > 20)
                printf("  [Erreur] La note doit etre entre 0 et 20.\n");
        } while (note1 < 0 || note1 > 20);

        do {
            printf("Note Examen (sur 20) : ");
            scanf("%f", &noteExamen);
            if (noteExamen < 0 || noteExamen > 20)
                printf("  [Erreur] La note doit etre entre 0 et 20.\n");
        } while (noteExamen < 0 || noteExamen > 20);

        m->moyenne = (note1 * 0.3f) + (noteExamen * 0.7f);
    }
    else if (choix == 2) {
        do {
            printf("Note Presence/DS (sur 20) : ");
            scanf("%f", &note1);
            if (note1 < 0 || note1 > 20)
                printf("  [Erreur] La note doit etre entre 0 et 20.\n");
        } while (note1 < 0 || note1 > 20);

        do {
            printf("Note TP/Projet (sur 20) : ");
            scanf("%f", &note2);
            if (note2 < 0 || note2 > 20)
                printf("  [Erreur] La note doit etre entre 0 et 20.\n");
        } while (note2 < 0 || note2 > 20);

        do {
            printf("Note Examen (sur 20) : ");
            scanf("%f", &noteExamen);
            if (noteExamen < 0 || noteExamen > 20)
                printf("  [Erreur] La note doit etre entre 0 et 20.\n");
        } while (noteExamen < 0 || noteExamen > 20);

        m->moyenne = (note1 * 0.2f) + (note2 * 0.1f) + (noteExamen * 0.7f);
    }
    else {
        do {
            printf("Note Examen (sur 20) : ");
            scanf("%f", &noteExamen);
            if (noteExamen < 0 || noteExamen > 20)
                printf("  [Erreur] La note doit etre entre 0 et 20.\n");
        } while (noteExamen < 0 || noteExamen > 20);

        m->moyenne = noteExamen;
    }

    printf("=> Moyenne %s : %.2f/20\n", m->nom, m->moyenne);
}


// Calcul de la moyenne d'un module
void calculerModule(Module *mod) {
    printf("\n\n");
    printf(" MODULE : %s (Coefficient %.1f)\n", mod->nom, mod->coeffModule);
    printf("\n");

    float totalCoeff = mod->matieres[0].coeff + mod->matieres[1].coeff;

    for (int i = 0; i < 2; i++) {
        saisirMatiere(&mod->matieres[i]);
    }

    mod->moyenneModule = (mod->matieres[0].moyenne * mod->matieres[0].coeff +
                          mod->matieres[1].moyenne * mod->matieres[1].coeff) / totalCoeff;

    printf("\n  => Moyenne MODULE %s : %.2f/20\n", mod->nom, mod->moyenneModule);
}


int main() {
    Module modules[5] = {
        {"Mathematiques 1", 3.0,
            {{"Algebre 1", 1.5, 0}, {"Analyse 1", 1.5, 0}}, 0},

        {"Physique 1", 3.0,
            {{"Electricite electronique 1", 2.0, 0}, {"Propagation et rayonnement 1", 1.0, 0}}, 0},

        {"Algorithme et structure de donnees 1", 3.5,
            {{"Atelier de programmation 1", 2.0, 0}, {"Algorithmique et structures des donnees 1", 1.5, 0}}, 0},

        {"Materiels et logiciels 1", 3.5,
            {{"Systemes logiques 1", 2.0, 0}, {"Systeme d'exploitation 1", 1.5, 0}}, 0},

        {"Langue et culture d'entreprise 1", 2.0,
            {{"Anglais 1", 1.0, 0}, {"Techniques de communication 1", 1.0, 0}}, 0}
    };

    printf("\n\n");
    printf(" Calcul de moyenne - Semestre 1 [IoT1 - CE]\n");
    printf("\n\n");

    // Identification de l'etudiant
    Etudiant etu;

    printf("Nom           : "); scanf(" %[^\n]", etu.nom);
    printf("Prenom        : "); scanf(" %[^\n]", etu.prenom);

    // Controle de la date (format JJ/MM/AAAA)
    int jour, mois, annee;
    do {
        printf("Date naissance (JJ/MM/AAAA) : ");
        scanf(" %[^\n]", etu.dateNaissance);
        sscanf(etu.dateNaissance, "%d/%d/%d", &jour, &mois, &annee);
        if (jour < 1 || jour > 31 || mois < 1 || mois > 12 || annee < 1900 || annee > 2025)
            printf("  [Erreur] Date invalide. Utilisez le format JJ/MM/AAAA.\n");
    } while (jour < 1 || jour > 31 || mois < 1 || mois > 12 || annee < 1900 || annee > 2025);

    printf("Section       : "); scanf(" %[^\n]", etu.section);

    // Controle du groupe
    do {
        printf("Groupe (1-3)  : ");
        scanf("%d", &etu.groupe);
        if (etu.groupe < 1 || etu.groupe > 3)
            printf("  [Erreur] Le groupe doit etre 1, 2 ou 3.\n");
    } while (etu.groupe < 1 || etu.groupe > 3);

    // Saisie des notes et calcul des moyennes
    for (int i = 0; i < 5; i++) {
        calculerModule(&modules[i]);
    }

    // Calcul de la moyenne generale
    float totalCoeffS1 = 0, sommePonderee = 0;
    for (int i = 0; i < 5; i++) {
        sommePonderee += modules[i].moyenneModule * modules[i].coeffModule;
        totalCoeffS1  += modules[i].coeffModule;
    }
    float moyenneGenerale = sommePonderee / totalCoeffS1;

    // Affichage du recapitulatif
    printf("\n\n\n");
    printf(" RECAPITULATIF - %s %s\n", etu.prenom, etu.nom);
    printf("\n");
    for (int i = 0; i < 5; i++) {
        printf(" %-40s | Coeff %.1f | Moy : %.2f/20\n",
               modules[i].nom, modules[i].coeffModule, modules[i].moyenneModule);
    }
    printf("\n");
    printf(" MOYENNE GENERALE S1 : %.2f/20\n", moyenneGenerale);
    printf(" Mention : %s\n",
           moyenneGenerale >= 16 ? "Tres Bien"  :
           moyenneGenerale >= 14 ? "Bien"        :
           moyenneGenerale >= 12 ? "Assez Bien"  :
           moyenneGenerale >= 10 ? "Passable"    : "Insuffisant");
    printf("\n");

    return 0;
}

/*

CREDITS:
    - Mouhib Ben Chaaben (2025 - 2026) - IoT1 Computer Engineering

*/