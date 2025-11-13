#include "library.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>

// Structures de donnees
typedef struct {
    int numero;
    char nom[30];
    char prenom[20];
    char email[50];
    char date_naissance[11]; 
    char code_classe[10];
} Etudiant;

typedef struct {
    char code[10];
    char nom[30];
    char niveau[20];
} Classe;

typedef struct {
    int reference;
    char libelle[30];
    int coefficient;
} Matiere;

typedef struct {
    char code_classe[10];
    int reference_matiere;
} faire_classe_matiere;

typedef struct {
    float noteDS;
    float noteCC;
    int numero;
    int reference;
}Note;

//fonctions utilitaires
void nettoyer_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
int valider_date(const char* date) {
    int jour, mois, annee;
    if (sscanf(date, "%d/%d/%d", &jour, &mois, &annee) != 3)
        return 0;
    
    if (jour < 1 || jour > 31) return 0;
    if (mois < 1 || mois > 12) return 0;
    if (annee < 1900 || annee > 2025) return 0;
    
    return 1;
}

// Gestion des classes
int classe_existe(const char* code) {
    FILE *fichier = fopen("classe.csv", "r");
    if (fichier == NULL) {
        return 0;
    }

    char ligne[256];
    Classe c;


    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%[^|]|%[^|]", c.code, c.nom, c.niveau);
        if (strcasecmp(c.code, code) == 0) {
            fclose(fichier);
            return 1;
        }
    }

    fclose(fichier);
    return 0;
}

void ajouter_classe() {
    FILE *fichier = fopen("classe.csv", "a+");
    if (fichier == NULL) {
        printf("Erreur lors de l ouverture du fichier.\n");
        return;
    }

    Classe c;
    printf("\n--- Ajout d une nouvelle classe ---\n");

    do {
        printf("Code de la classe (max 9 caracteres) : ");
        fgets(c.code, sizeof(c.code), stdin);
        c.code[strcspn(c.code, "\n")] = '\0';
        
        if (classe_existe(c.code)) {
            printf("Erreur: Ce code existe deja! Veuillez choisir un autre.\n");
        }
    } while (classe_existe(c.code));

    printf("Nom de la classe : ");
    fgets(c.nom, sizeof(c.nom), stdin);
    c.nom[strcspn(c.nom, "\n")] = '\0';

    printf("Niveau : ");
    fgets(c.niveau, sizeof(c.niveau), stdin);
    c.niveau[strcspn(c.niveau, "\n")] = '\0';

    fprintf(fichier, "%s|%s|%s|\n", c.code, c.nom, c.niveau);
    fclose(fichier);

    printf("\nClasse ajoutee avec succes!\n");
}

void afficher_liste_classes() {
    FILE *fichier = fopen("classe.csv", "r");
    Classe e;
    char ligne[256];

    if (fichier == NULL) {
        printf("Aucune classe enregistree.\n");
        return;
    }
printf("| CODE                | NOM               | NIVEAU                           |\n");
printf("------------------------------------------------------------------------------\n");
    
    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%[^|]|%[^|]|", e.code,e.nom, e.niveau);
        printf("| %-18s | %-18s | %-32s |\n", 
                e.code,e.nom, e.niveau);
    }
printf("------------------------------------------------------------------------------\n");    
    fclose(fichier);
}

void rechercher_classe_par_code() {
    char code[10];
    printf("\n--- Rechercher une classe par code ---\n");
    printf("Entrez le code de la classe : ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';

    FILE *fichier = fopen("classe.csv", "r");
    if (fichier == NULL) {
        printf("Aucune classe enregistree.\n");
        return;
    }

    char ligne[256];
    Classe c;
    int trouve = 0;


    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%[^|]|%[^|]", c.code, c.nom, c.niveau);
        if (strcasecmp(c.code, code) == 0) {
            printf("\nClasse trouvee :\n");
            printf("Code : %s\n", c.code);
            printf("Nom : %s\n", c.nom);
            printf("Niveau : %s\n", c.niveau);
            trouve = 1;
            break;
        }
    }

    if (!trouve) {
        printf("Aucune classe trouvee avec ce code.\n");
    }
    fclose(fichier);
}

void rechercher_classe_par_nom() {
    char nom[30];
    printf("\n--- Rechercher une classe par nom ---\n");
    printf("Entrez le nom (ou partie du nom) de la classe : ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    FILE *fichier = fopen("classe.csv", "r");
    if (fichier == NULL) {
        printf("Aucune classe enregistree.\n");
        return;
    }

    char ligne[256];
    Classe c;
    int trouve = 0;


    printf("\nResultats de la recherche :\n");
    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%[^|]|%[^|]", c.code, c.nom, c.niveau);
        if (strstr(c.nom, nom) != NULL) {
            printf("Code : %s | Nom : %s | Niveau : %s\n", c.code, c.nom, c.niveau);
            trouve = 1;
        }
    }

    if (!trouve) {
        printf("Aucune classe trouvee avec ce nom.\n");
    }
    fclose(fichier);
}

void modifier_classe() {
    char code[10];
    printf("\n--- Modifier une classe ---\n");
    printf("Entrez le code de la classe a modifier : ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';

    FILE *fichier = fopen("classe.csv", "r");
    if (fichier == NULL) {
        printf("Aucune classe enregistree.\n");
        return;
    }

    FILE *temp = fopen("temp6.csv", "w");
    if (temp == NULL) {
        fclose(fichier);
        printf("Erreur lors de la creation du fichier temporaire.\n");
        return;
    }

    char ligne[256];
    Classe c;
    int trouve = 0;

    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%[^|]|%[^|]", c.code, c.nom, c.niveau);
        
        if (strcasecmp(c.code, code) == 0) {
            trouve = 1;
            printf("\nClasse actuelle :\n");
            printf("Code : %s\n", c.code);
            printf("Nom : %s\n", c.nom);
            printf("Niveau : %s\n", c.niveau);
            
            printf("\nNouveau nom (laissez vide pour ne pas modifier) : ");
            char nouveau_nom[30];
            fgets(nouveau_nom, sizeof(nouveau_nom), stdin);
            nouveau_nom[strcspn(nouveau_nom, "\n")] =  '\0';
            
            if (strlen(nouveau_nom) > 0) {
                strcpy(c.nom, nouveau_nom);
            }
            
            printf("Nouveau niveau (laissez vide pour ne pas modifier) : ");
            char nouveau_niveau[20];
            fgets(nouveau_niveau, sizeof(nouveau_niveau), stdin);
            nouveau_niveau[strcspn(nouveau_niveau, "\n")] = '\0';
            
            if (strlen(nouveau_niveau) > 0) {
                strcpy(c.niveau, nouveau_niveau);
            }
            
            fprintf(temp, "%s|%s|%s|\n", c.code, c.nom, c.niveau);
            printf("Classe modifiee avec succes!\n");
        } else {
            fprintf(temp, "%s", ligne);
        }
    }

    fclose(fichier);
    fclose(temp);

    if (!trouve) {
        printf("Aucune classe trouvee avec ce code.\n");
        remove("temp6.csv");
    } else {
        remove("classe.csv");
        rename("temp6.csv", "classe.csv");
    }
}

void supprimer_classe(){
    char code[10];
    char ligne[256];
    Classe c;
    int trouve = 0;
    printf("\n--- Supprimer une classe ---\n");
    printf("Entrez le code de la classe a supprimer : ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = '\0';
    FILE *fichier = fopen("classe.csv", "r");
    if (fichier == NULL) {
        printf("Aucune classe enregistree.\n");
        return;
    }

    FILE *temp = fopen("temp5.csv", "w");
    if (temp == NULL) {
        fclose(fichier);
        printf("Erreur lors de la creation du fichier temporaire.\n");
        return;
    }
    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%[^|]|%[^|]", c.code, c.nom, c.niveau);
        
        if (strcasecmp(c.code, code) == 0) {
            trouve = 1;
        } else {
            fprintf(temp, "%s", ligne);
        }
    }

    fclose(fichier);
    fclose(temp);

    if (!trouve) {
        printf("Aucune classe trouvee avec ce code.\n");
        remove("temp5.csv");
    } else {
        printf("Classe supprimee avec succes.\n");
        remove("classe.csv");
        rename("temp5.csv", "classe.csv");
    }

}

// Gestion des etudiants
int etudiant_existe(int numero) {
    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        return 0;
    }

    char ligne[256];
    Etudiant e;


    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
        if (e.numero == numero) {
            fclose(fichier);
            return 1;
        }
    }

    fclose(fichier);
    return 0;
}

int etudiant_dans_classe(int numero_etudiant, const char* code_classe) {
    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        return 0;
    }

    char ligne[256];
    Etudiant e;

    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
        if (e.numero == numero_etudiant && strcmp(e.code_classe, code_classe) == 0) {
            fclose(fichier);
            return 1;
        }
    }

    fclose(fichier);
    return 0;
}

void ajouter_etudiant() {
    FILE *fichier = fopen("etudiants.csv", "a+");
    if (fichier == NULL) {
        printf("Erreur lors de l ouverture du fichier.\n");
        return;
    }
    Etudiant e;
    printf("\n--- Ajout d un nouvel etudiant ---\n");

    do {
        printf("Numero de l etudiant : ");
        scanf("%d", &e.numero);
        nettoyer_buffer();
        
        if (etudiant_existe(e.numero)) {
            printf("Erreur: Ce numero existe deja! Veuillez choisir un autre.\n");
        }
    } while (etudiant_existe(e.numero));

    printf("Nom : ");
    fgets(e.nom, sizeof(e.nom), stdin);
    e.nom[strcspn(e.nom, "\n")] = '\0';

    printf("Prenom : ");
    fgets(e.prenom, sizeof(e.prenom), stdin);
    e.prenom[strcspn(e.prenom, "\n")] = '\0';

    printf("Email : ");
    fgets(e.email, sizeof(e.email), stdin);
    e.email[strcspn(e.email, "\n")] = '\0';

    do {
        printf("Date de naissance (JJ/MM/AAAA) : ");
        fgets(e.date_naissance, sizeof(e.date_naissance), stdin);
        e.date_naissance[strcspn(e.date_naissance, "\n")] = '\0';
        
        if (!valider_date(e.date_naissance)) {
            printf("Format de date invalide! Veuillez reessayer.\n");
        }
    } while (!valider_date(e.date_naissance));
     
    char quitter[2];
    // Gestion de la  classe pour savoir si la classe existe ou non
    do {
        getchar();
        printf("Code de la classe (max 9 caracteres) : ");
        fgets(e.code_classe, sizeof(e.code_classe), stdin);
        e.code_classe[strcspn(e.code_classe, "\n")] = '\0';
        
        if (!classe_existe(e.code_classe)) {
            printf("Erreur: Cette classe n existe pas! Veuillez choisir une classe valide.\n");
            printf("Voici la liste des classes disponibles :\n");
            afficher_liste_classes();
            printf("Veuilez saisir q pour sortir ou n importe quelle lettre pour continuer\n");
            scanf("%c",quitter);
         if (strcasecmp(quitter,"q") == 0){ 
            return;
         };
        }
    } while (!classe_existe(e.code_classe));
    

    fprintf(fichier, "%d|%s|%s|%s|%s|%s|\n", e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
    fclose(fichier);
    printf("\netudiant ajoute avec succes a la classe %s!\n", e.code_classe);
}

void afficher_liste_etudiants() {
    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        printf("Aucun etudiant enregistre.\n");
        return;
    }

    printf("\n--- Liste des etudiants ---\n");
    char ligne[256];
    Etudiant e;
    
    
    printf("%-32s|%-32s|%-32s|%-32s|%-32s|%-10s|\n","NUMERO","NOM","PRENOM","EMAIL","DATE NAISSANCE","CODE");
    printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    
    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
        printf("%-32d|%-32s|%-32s|%-32s|%-32s|%-10s|\n", 
               e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
    }
    printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    fclose(fichier);
}

void afficher_etudiants_par_classe() {
    char code_classe[10];
    printf("\n--- Afficher les etudiants par classe ---\n");
    printf("Entrez le code de la classe : ");
    fgets(code_classe, sizeof(code_classe), stdin);
    code_classe[strcspn(code_classe, "\n")] = '\0';

    // Verifier si la classe existe
    if (!classe_existe(code_classe)) {
        printf("Cette classe n existe pas.\n");
        return;
    }

    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        printf("Aucun etudiant enregistre.\n");
        return;
    }

    char ligne[256];
    Etudiant e;
    int trouve = 0;
    int count = 0;

    printf("\n=== Liste des etudiants de la classe %s ===\n", code_classe);
    printf("+--------+---------------------+---------------------+--------------------------------+\n");
    printf("| Numero | Nom                 | Prenom              | Email                          |\n");
    printf("+--------+---------------------+---------------------+--------------------------------+\n");

    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", 
              &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
        
        if (strcmp(e.code_classe, code_classe) == 0) {
            printf("| %-6d | %-19s | %-19s | %-30s |\n", 
                  e.numero, e.nom, e.prenom, e.email);
            trouve = 1;
            count++;
        }
    }

    printf("+--------+---------------------+---------------------+--------------------------------+\n");
    printf("Total: %d etudiant(s)\n", count);

    if (!trouve) {
        printf("Aucun etudiant trouve dans cette classe.\n");
    }

    fclose(fichier);
}

void rechercher_etudiant_par_numero() {
    int numero;
    printf("\n--- Rechercher un etudiant par numero ---\n");
    printf("Entrez le numero de l etudiant : ");
    scanf("%d", &numero);
    nettoyer_buffer();

    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        printf("Aucun etudiant enregistre.\n");
        return;
    }

    char ligne[256];
    Etudiant e;
    int trouve = 0;

    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
        if (e.numero == numero) {
            printf("\netudiant trouve :\n");
            printf("Numero : %d\n", e.numero);
            printf("Nom : %s\n", e.nom);
            printf("Prenom : %s\n", e.prenom);
            printf("Email : %s\n", e.email);
            printf("Date de naissance : %s\n", e.date_naissance);
            printf("Classe : %s\n", e.code_classe);
            trouve = 1;
            break;
        }
    }

    if (!trouve) {
        printf("Aucun etudiant trouve avec ce numero.\n");
    }
    fclose(fichier);
}

void rechercher_etudiant_par_nom() {
    char nom[30];
    printf("\n--- Rechercher un etudiant par nom ---\n");
    printf("Entrez le nom (ou partie du nom) de l etudiant : ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        printf("Aucun etudiant enregistre.\n");
        return;
    }

    char ligne[256];
    Etudiant e;
    int trouve = 0;

    printf("\nResultats de la recherche :\n");
    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
        if (strstr(e.nom, nom) != NULL) {
            printf("Numero : %d | Nom : %s | Prenom : %s | Email : %s | Classe : %s\n", 
                   e.numero, e.nom, e.prenom, e.email, e.code_classe);
            trouve = 1;
        }
    }

    if (!trouve) {
        printf("Aucun etudiant trouve avec ce nom.\n");
    }
    fclose(fichier);
}

void modifier_etudiant() {
    int numero;
    printf("\n--- Modifier un etudiant ---\n");
    printf("Entrez le numero de l etudiant a modifier : ");
    scanf("%d", &numero);
    nettoyer_buffer();

    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        printf("Aucun etudiant enregistre.\n");
        return;
    }

    FILE *temp = fopen("temp4.csv", "w");
    if (temp == NULL) {
        fclose(fichier);
        printf("Erreur lors de la creation du fichier temporaire.\n");
        return;
    }

    char ligne[256];
    Etudiant e;
    int trouve = 0;



    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
        
        if (e.numero == numero) {
            trouve = 1;
            printf("\netudiant actuel :\n");
            printf("Numero : %d\n", e.numero);
            printf("Nom : %s\n", e.nom);
            printf("Prenom : %s\n", e.prenom);
            printf("Email : %s\n", e.email);
            printf("Date de naissance : %s\n", e.date_naissance);
            printf("Classe actuelle : %s\n", e.code_classe);
            
            printf("\nNouveau nom (laissez vide pour ne pas modifier) : ");
            char nouveau_nom[30];
            fgets(nouveau_nom, sizeof(nouveau_nom), stdin);
            nouveau_nom[strcspn(nouveau_nom, "\n")] = '\0';
            
            if (strlen(nouveau_nom) > 0) {
                strcpy(e.nom, nouveau_nom);
            }
            
            printf("Nouveau prenom (laissez vide pour ne pas modifier) : ");
            char nouveau_prenom[20];
            fgets(nouveau_prenom, sizeof(nouveau_prenom), stdin);
            nouveau_prenom[strcspn(nouveau_prenom, "\n")] = '\0';
            
            if (strlen(nouveau_prenom) > 0) {
                strcpy(e.prenom, nouveau_prenom);
            }
            
            printf("Nouvel email (laissez vide pour ne pas modifier) : ");
            char nouvel_email[50];
            fgets(nouvel_email, sizeof(nouvel_email), stdin);
            nouvel_email[strcspn(nouvel_email, "\n")] = '\0';
            
            if (strlen(nouvel_email) > 0) {
                strcpy(e.email, nouvel_email);
            }
            
            do {
                printf("Nouvelle date de naissance (JJ/MM/AAAA, laissez vide pour ne pas modifier) : \n");
                char nouvelle_date[11];
                fgets(nouvelle_date, sizeof(nouvelle_date), stdin);
                nouvelle_date[strcspn(nouvelle_date, "\n")] = '\0';
                
                if (strlen(nouvelle_date) == 0) break;
                
                if (valider_date(nouvelle_date)) {
                    strcpy(e.date_naissance, nouvelle_date);
                    break;
                } else {
                    printf("Format de date invalide! Veuillez reessayer.\n");
                }
            } while (1);
            
            
            do {
                printf("Nouveau code de classe (laissez vide pour ne pas modifier) : \n");
                char nouveau_code_classe[10];
            
                fgets(nouveau_code_classe, sizeof(nouveau_code_classe), stdin);
                nouveau_code_classe[strcspn(nouveau_code_classe, "\n")] = '\0';
                
                if (strlen(nouveau_code_classe) == 0) break;
                
                if (classe_existe(nouveau_code_classe)) {
                    strcpy(e.code_classe, nouveau_code_classe);
                    break;
                } else {
                    printf("Erreur: Cette classe n existe pas! Veuillez choisir une classe valide.\n");
                    printf("Voici la liste des classes disponibles :\n");
                    afficher_liste_classes();
                }
            } while (1);
            
            fprintf(temp, "%d|%s|%s|%s|%s|%s|\n", e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
            printf("etudiant modifie avec succes!\n");
        } else {
            fprintf(temp, "%s", ligne);
        }
    }

    fclose(fichier);
    fclose(temp);

    if (!trouve) {
        printf("Aucun etudiant trouve avec ce numero.\n");
        remove("temp4.csv");
    } else {
        remove("etudiants.csv");
        rename("temp4.csv", "etudiants.csv");
    }
}

void supprimer_etudiant(){
    int numero;
    printf("\n--- Supprimer un etudiant ---\n");
    printf("Entrez le numero de l etudiant a supprimer : ");
    scanf("%d", &numero);
    nettoyer_buffer();

    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        printf("Aucun etudiant enregistre.\n");
        return;
    }

    FILE *temp = fopen("temp3.csv", "w");
    if (temp == NULL) {
        fclose(fichier);
        printf("Erreur lors de la creation du fichier temporaire.\n");
        return;
    }

    char ligne[256];
    Etudiant e;
    int trouve = 0;

    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);
        
        if (e.numero == numero) {
            trouve = 1;
        } else {
            fprintf(temp, "%s", ligne);
        }
    }
    fclose(fichier);
    fclose(temp);

    if (!trouve) {
        printf("Aucun etudiant trouve avec ce numero.\n");
        remove("temp3.csv");
    } else {
        printf("Etudiant supprimme(e) avec succes.\n");
        remove("etudiants.csv");
        rename("temp3.csv", "etudiants.csv");
    }
}

//gestion des matieres
int matiere_existe(int reference) {
    FILE *fichier = fopen("matieres.csv", "r");
    if (fichier == NULL) {
        return 0;
    }

    char ligne[256];
    Matiere m;

    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%d", &m.reference, m.libelle, &m.coefficient);
        if (m.reference == reference) {
            fclose(fichier);
            return 1;
        }
    }

    fclose(fichier);
    return 0;
}

void ajouter_matiere() {
    FILE *fichier = fopen("matieres.csv", "a+");
    if (fichier == NULL) {
        printf("Erreur lors de l ouverture du fichier.\n");
        return;
    }

    
    rewind(fichier);

    Matiere m;
    printf("\n--- Ajout d une nouvelle matiere ---\n");

    do {
        printf("Reference de la matiere : ");
        scanf("%d", &m.reference);
        nettoyer_buffer();
        
        if (matiere_existe(m.reference)) {
            printf("Erreur: Cette reference existe deja! Veuillez choisir une autre.\n");
        }
    } while (matiere_existe(m.reference));

    printf("Libelle : ");
    fgets(m.libelle, sizeof(m.libelle), stdin);
    m.libelle[strcspn(m.libelle, "\n")] = '\0';

    do {
        printf("Coefficient (1-10) : ");
        scanf("%d", &m.coefficient);
        nettoyer_buffer();
        
        if (m.coefficient < 1 || m.coefficient > 10) {
            printf("Le coefficient doit  etre entre 1 et 10.\n");
        }
    } while (m.coefficient < 1 || m.coefficient > 10);

    fprintf(fichier, "%d|%s|%d|\n", m.reference, m.libelle, m.coefficient);
    fclose(fichier);
    printf("\nMatiere ajoutee avec succes!\n");
}

void afficher_liste_matieres() {
    FILE *fichier = fopen("matieres.csv", "r");
    if (fichier == NULL) {
        printf("Aucune matiere enregistree.\n");
        return;
    }
Matiere m;
    printf("\n--- Liste des matieres ---\n");
    char ligne[256];
        printf("|%-18s|%-32s|%-18s|\n","REFERENCE","LIBELLE","COEFFICIENT");
printf("------------------------------------------------------------------------\n");
    
    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%d|",  &m.reference,m.libelle, &m.coefficient);
        printf("|%-18d|%-32s|%-18d|\n", 
                m.reference,m.libelle, m.coefficient);
    }
printf("------------------------------------------------------------------------\n");    
}

void rechercher_matiere() {
    int ref;
    printf("\n--- Rechercher une matiere ---\n");
    printf("Entrez la reference de la matiere : ");
    scanf("%d", &ref);
    nettoyer_buffer();

    FILE *fichier = fopen("matieres.csv", "r");
    if (fichier == NULL) {
        printf("Aucune matiere enregistree.\n");
        return;
    }

    char ligne[256];
    Matiere m;
    int trouve = 0;


    while (fgets(ligne, sizeof(ligne), fichier)) {
        if (sscanf(ligne, "%d|%[^|]|%d", &m.reference, m.libelle, &m.coefficient) == 3) {
            if (m.reference == ref) {
                printf("\nMatiere trouvee :\n");
                printf("Reference : %d\n", m.reference);
                printf("Libelle : %s\n", m.libelle);
                printf("Coefficient : %d\n", m.coefficient);
                trouve = 1;
                break;
            }
        }
    }

    if (!trouve) {
        printf("Aucune matiere trouvee avec cette reference.\n");
    }
    fclose(fichier);
}

void rechercher_matiere_par_nom() {
    char nom[30];
    printf("\n--- Rechercher une matiere par nom ---\n");
    printf("Entrez le nom (ou partie du nom) de la matiere : ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    FILE *fichier = fopen("matieres.csv", "r");
    if (fichier == NULL) {
        printf("Aucune matiere enregistree.\n");
        return;
    }

    char ligne[256];
    Matiere m;
    int trouve = 0;


    printf("\nResultats de la recherche :\n");
    while (fgets(ligne, sizeof(ligne), fichier)) {
        if (sscanf(ligne, "%d|%[^|]|%d", &m.reference, m.libelle, &m.coefficient) == 3) {
            if (strstr(m.libelle, nom) != NULL) {
                printf("Reference : %d | Libelle : %s | Coefficient : %d\n", 
                       m.reference, m.libelle, m.coefficient);
                trouve = 1;
            }
        }
    }

    if (!trouve) {
        printf("Aucune matiere trouvee avec ce nom.\n");
    }
    fclose(fichier);
}

void modifier_matiere() {
    int ref;
    printf("\n--- Modifier une matiere ---\n");
    printf("Entrez la reference de la matiere a modifier : ");
    scanf("%d", &ref);
    nettoyer_buffer();

    FILE *fichier = fopen("matieres.csv", "r");
    if (fichier == NULL) {
        printf("Aucune matiere enregistree.\n");
        return;
    }

    FILE *temp = fopen("temp2.csv", "w");
    if (temp == NULL) {
        fclose(fichier);
        printf("Erreur lors de la creation du fichier temporaire.\n");
        return;
    }

    char ligne[256];
    Matiere m;
    int trouve = 0;


    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%d", &m.reference, m.libelle, &m.coefficient);
        
        if (m.reference == ref) {
            trouve = 1;
            printf("\nMatiere actuelle :\n");
            printf("Reference : %d\n", m.reference);
            printf("Libelle : %s\n", m.libelle);
            printf("Coefficient : %d\n", m.coefficient);
            
            printf("\nNouveau libelle (laissez vide pour ne pas modifier) : ");
            char nouveau_libelle[30];
            fgets(nouveau_libelle, sizeof(nouveau_libelle), stdin);
            nouveau_libelle[strcspn(nouveau_libelle, "\n")] = '\0';
            
            if (strlen(nouveau_libelle) > 0) {
                strcpy(m.libelle, nouveau_libelle);
            }
            
            printf("Nouveau coefficient (0 pour ne pas modifier) : ");
            int nouveau_coeff;
            scanf("%d", &nouveau_coeff);
            nettoyer_buffer();
            
            if (nouveau_coeff > 0 && nouveau_coeff <= 10) {
                m.coefficient = nouveau_coeff;
            }
            
            fprintf(temp, "%d|%s|%d|\n", m.reference, m.libelle, m.coefficient);
            printf("Matiere modifiee avec succes!\n");
        } else {
            fprintf(temp, "%s", ligne);
        }
    }

    fclose(fichier);
    fclose(temp);

    if (!trouve) {
        printf("Aucune matiere trouvee avec cette reference.\n");
        remove("temp2.csv");
    } else {
        remove("matieres.csv");
        rename("temp2.csv", "matieres.csv");
    }
}

void supprimer_matiere() {
    int ref;
    printf("\n--- Supprimer une matiere ---\n");
    printf("Entrez la reference de la matiere a supprimer: ");
    scanf("%d", &ref);
    getchar();

    FILE *fichier = fopen("matieres.csv", "r");
    if (fichier == NULL) {
        printf("Aucune matiere enregistree.\n");
        return;
    }

    FILE *temp = fopen("temp1.csv", "w");
    if (temp == NULL) {
        fclose(fichier);
        printf("Erreur lors de la creation du fichier temporaire.\n");
        return;
    }

    char ligne[256];
    Matiere m;
    int trouve = 0;  

while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%d|%[^|]|%d", &m.reference, m.libelle, &m.coefficient);
        
        if (m.reference == ref) {
            trouve = 1;
        } else {
            fprintf(temp, "%s", ligne);
        }
    }

    fclose(fichier);
    fclose(temp);

    if (!trouve) {
        printf("Aucune matiere trouvee avec cette reference.\n");
        remove("temp1.csv");
    } else {
        printf("Matiere supprime avec succes. \n");
        remove("matieres.csv");
        rename("temp1.csv", "matieres.csv");
    }
}

// Gestion des associations classe-matiere
int association_existe(const char* code_classe, int reference_matiere) {
    FILE *fichier = fopen("classe_matiere.csv", "r");//On va creer le fichier classe_matiere.csv dans lequelle on met les relations matieres classe qui  existe
    if (fichier == NULL) {
        return 0;
    }

    char ligne[256];
    faire_classe_matiere cm;// j ai cree un structure  faire_classe_matiere qui  contient comme attribut le code de la classe et la reference de la matiere

    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%d", cm.code_classe, &cm.reference_matiere);
        if (strcmp(cm.code_classe, code_classe) == 0 && cm.reference_matiere == reference_matiere) {
            fclose(fichier);
            return 1;
        }
    }

    fclose(fichier);
    return 0;
}

void associer_matiere_classe() {
    FILE *fichier = fopen("classe_matiere.csv", "a+");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return;
    }

    // Verifier si le fichier est vide pour ajouter l en-t ete
    

    faire_classe_matiere cm;
    printf("\n--- Associer une matiere a une classe ---\n");

    // Saisie de la classe
    do {
        printf("Code de la classe : ");
        fgets(cm.code_classe, sizeof(cm.code_classe), stdin); // je demande a l utilisateur de saisir le code de la classe qu il veut associer
        cm.code_classe[strcspn(cm.code_classe, "\n")] = '\0';
        
        if (!classe_existe(cm.code_classe)) {// on verifie l existence de la classe 
            printf("Cette classe n existe pas. Voici la liste des classes :\n");
            afficher_liste_classes();
        }
    } while (!classe_existe(cm.code_classe));

    // Saisie de la matiere
    do {
        printf("Reference de la matiere : "); // je demande a l utilisateur de saisir la reference de la matiere qu il veut associer
        scanf("%d", &cm.reference_matiere);
        nettoyer_buffer();
        
        if (!matiere_existe(cm.reference_matiere)) {// on verifie l existence de la matiere
            printf("Cette matiere n existe pas. Voici la liste des matieres :\n");
            afficher_liste_matieres();
        }
    } while (!matiere_existe(cm.reference_matiere));

    // Verifier si l association existe deja
    if (association_existe(cm.code_classe, cm.reference_matiere)) {
        printf("Cette association existe deja.\n");
        fclose(fichier);
        return; // permet d arreter la fonction
    }

    fprintf(fichier, "%s|%d|\n", cm.code_classe, cm.reference_matiere);
    fclose(fichier);
    printf("\nAssociation creee avec succes!\n");
}

void dissocier_matiere_classe() {
    char code_classe[10];
    int ref_matiere;
    
    printf("\n--- Dissocier une matiere d une classe ---\n");
    

    do {
        printf("Code de la classe : ");
        fgets(code_classe, sizeof(code_classe), stdin);
        code_classe[strcspn(code_classe, "\n")] = '\0';
        
        if (!classe_existe(code_classe)) {
            printf("Cette classe n existe pas. Voici la liste des classes :\n");
            afficher_liste_classes();
        }
    } while (!classe_existe(code_classe));

    do {
        printf("Reference de la matiere : ");
        scanf("%d", &ref_matiere);
        nettoyer_buffer();
        
        if (!matiere_existe(ref_matiere)) {
            printf("Cette matiere n existe pas. Voici la liste des matieres :\n");
            afficher_liste_matieres();
        }
    } while (!matiere_existe(ref_matiere));

    if (!association_existe(code_classe, ref_matiere)) {
        printf("Cette association n existe pas.\n");
        return;
    }

    FILE *fichier = fopen("classe_matiere.csv", "r");
    if (fichier == NULL) {
        printf("Aucune association enregistree.\n");
        return;
    }

    FILE *temp = fopen("temp.csv", "w");
    if (temp == NULL) {
        fclose(fichier);
        printf("Erreur lors de la creation du fichier temporaire.\n");
        return;
    }

    char ligne[256];
    faire_classe_matiere cm;
    int trouve = 0;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%d", cm.code_classe, &cm.reference_matiere);
        
        if (strcmp(cm.code_classe, code_classe) == 0 && cm.reference_matiere == ref_matiere) {
            trouve = 1;
            printf("Association supprimee : %s - %d\n", code_classe, ref_matiere);
        } else {
            fprintf(temp, "%s", ligne);
        }
    }

    fclose(fichier);
    fclose(temp);

    if (trouve) {
        remove("classe_matiere.csv");
        rename("temp.csv", "classe_matiere.csv");
        printf("Dissociation effectuee avec succes!\n");
    } else {
        printf("Aucune association trouvee.\n");
        remove("temp.csv"); 
    }
}

void afficher_matieres_par_classe() {
    char code_classe[10];
    
    printf("\n--- Afficher les matieres d une classe ---\n");
    
    // Saisie de la classe
    do {
        printf("Code de la classe : ");
        fgets(code_classe, sizeof(code_classe), stdin);
        code_classe[strcspn(code_classe, "\n")] = '\0';
        
        if (!classe_existe(code_classe)) {
            printf("Cette classe n existe pas. Voici la liste des classes :\n");
            afficher_liste_classes();
        }
    } while (!classe_existe(code_classe));

    FILE *fichier = fopen("classe_matiere.csv", "r");
    if (fichier == NULL) {
        printf("Aucune association enregistree.\n");
        return;
    }

    FILE *fichier_matieres = fopen("matieres.csv", "r");
    if (fichier_matieres == NULL) {
        fclose(fichier);
        printf("Aucune matiere enregistree.\n");
        return;
    }

    char ligne[256];
    faire_classe_matiere cm;
    Matiere m;
    int trouve = 0;

    printf("\nMatieres de la classe %s :\n", code_classe);
    printf("+------------+----------------------+-------------+\n");
    printf("| Reference  | Libelle              | Coefficient |\n");
    printf("+------------+----------------------+-------------+\n");


    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%d", cm.code_classe, &cm.reference_matiere);
        
        if (strcmp(cm.code_classe, code_classe) == 0) {
            // Rechercher les details de la matiere
            rewind(fichier_matieres);
            while (fgets(ligne, sizeof(ligne), fichier_matieres)) {
                sscanf(ligne, "%d|%[^|]|%d", &m.reference, m.libelle, &m.coefficient);
                if (m.reference == cm.reference_matiere) {
                    printf("| %-10d | %-20s | %-11d |\n", 
                          m.reference, m.libelle, m.coefficient);
                    trouve = 1;
                    break;
                }
            }
        }
    }

    printf("+------------+----------------------+-------------+\n");

    if (!trouve) {
        printf("Aucune matiere associee a cette classe.\n");
    }

    fclose(fichier);
    fclose(fichier_matieres);
}

void afficher_classes_par_matiere() {
    int ref_matiere;
    
    printf("\n--- Afficher les classes d une matiere ---\n");
    
    // Saisie de la matiere
    do {
        printf("Reference de la matiere : ");
        scanf("%d", &ref_matiere);
        nettoyer_buffer();
        
        if (!matiere_existe(ref_matiere)) {
            printf("Cette matiere n existe pas. Voici la liste des matieres :\n");
            afficher_liste_matieres();
        }
    } while (!matiere_existe(ref_matiere));

    FILE *fichier = fopen("classe_matiere.csv", "r");
    if (fichier == NULL) {
        printf("Aucune association enregistree.\n");
        return;
    }

    FILE *fichier_classes = fopen("classe.csv", "r");
    if (fichier_classes == NULL) {
        fclose(fichier);
        printf("Aucune classe enregistree.\n");
        return;
    }

    char ligne[256];
    faire_classe_matiere cm;
    Classe c;
    int trouve = 0;

    printf("\nClasses associees a la matiere %d :\n", ref_matiere);
    printf("+------------+----------------------+----------------+\n");
    printf("| Code       | Nom                  | Niveau         |\n");
    printf("+------------+----------------------+----------------+\n");
    while (fgets(ligne, sizeof(ligne), fichier)) {
        sscanf(ligne, "%[^|]|%d", cm.code_classe, &cm.reference_matiere);
        
        if (cm.reference_matiere == ref_matiere) {
            // Rechercher les details de la classe
            rewind(fichier_classes);
            
            while (fgets(ligne, sizeof(ligne), fichier_classes)) {
                sscanf(ligne, "%[^|]|%[^|]|%[^|]", c.code, c.nom, c.niveau);
                if (strcmp(c.code, cm.code_classe) == 0) {
                    printf("| %-10s | %-20s | %-14s |\n", 
                          c.code, c.nom, c.niveau);
                    trouve = 1;
                    break;
                }
            }
        }
    }

    printf("+------------+----------------------+----------------+\n");

    if (!trouve) {
        printf("Aucune classe associee a cette matiere.\n");
    }

    fclose(fichier);
    fclose(fichier_classes);
}

//gestion des notes
int note_existe(int numero_etudiant, int reference_matiere) {
    FILE *fic = fopen("note.csv", "r");
    if (fic == NULL) return 0;

    char ligne[256];
    int num, ref;
    float ds, cc;

    while (fgets(ligne, sizeof(ligne), fic)) {
        if (sscanf(ligne, "%d|%d|%f|%f", &num, &ref, &ds, &cc) == 4) {
            if (num == numero_etudiant && ref == reference_matiere) {
                fclose(fic);
                return 1;
            }
        }
    }

    fclose(fic);
    return 0;
}

void note_etudiant_matiere() {
    Etudiant e;
    Matiere m;
    Note n;
    int trouve_etudiant = 0;
    int trouve_matiere = 0;

    
    FILE *fic_notes = fopen("note.csv", "a");
    if (fic_notes == NULL) {
        printf("\nErreur lors de l ouverture du fichier note.csv.\n");
        return;
    }

    
    do {
        printf("Numero de l etudiant : ");
        scanf("%d", &e.numero);
        nettoyer_buffer();
        
        if (!etudiant_existe(e.numero)) {
            printf("Erreur: Cet etudiant n existe pas! Voici la liste des etudiants.\n");
            afficher_liste_etudiants();
        }
    } while (!etudiant_existe(e.numero));

    
    do {
        printf("Reference de la matiere : ");
        scanf("%d", &m.reference);
        nettoyer_buffer();
        
        if (!matiere_existe(m.reference)) {
            printf("Erreur: Cette matiere n existe pas! Voici la liste des matieres.\n");
            afficher_liste_matieres();
        }
    } while (!matiere_existe(m.reference));

    
    FILE *fic_etudiants = fopen("etudiants.csv", "r");
    if (fic_etudiants == NULL) {
        printf("Erreur: Impossible d acceder aux donnees des etudiants.\n");
        fclose(fic_notes);
        return;
    }

    char ligne[256];
    while (fgets(ligne, sizeof(ligne), fic_etudiants)) {
        Etudiant etud;
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", &etud.numero, etud.nom, etud.prenom, 
               etud.email, etud.date_naissance, etud.code_classe);
        
        if (etud.numero == e.numero) {
            strcpy(e.code_classe, etud.code_classe);
            if (note_existe(e.numero, m.reference)) {
                printf("Note deja enregistree pour %s %s\n", etud.prenom, etud.nom);
                return;
            }
            trouve_etudiant = 1;
            break;
        }
    }
    fclose(fic_etudiants);

    if (!trouve_etudiant) {
        printf("Erreur: etudiant non trouve dans le fichier.\n");
        fclose(fic_notes);
        return;
    }

  
    if (!association_existe(e.code_classe, m.reference)) {
        printf("Erreur: La matiere n est pas enseignee dans la classe de cet etudiant.\n");
        fclose(fic_notes);
        return;
    }

 

    printf("\nSaisie des notes pour l etudiant %d dans la matiere %d\n", e.numero, m.reference);
    
    printf("Note de DS : ");
    while (scanf("%f", &n.noteDS) != 1 || n.noteDS < 0 || n.noteDS > 20) {
        nettoyer_buffer();
        printf("Note invalide! Veuillez saisir une valeur entre 0 et 20 : ");
    }
    nettoyer_buffer();
    
    printf("Note de CC : ");
    while (scanf("%f", &n.noteCC) != 1 || n.noteCC < 0 || n.noteCC > 20) {
        nettoyer_buffer();
        printf("Note invalide! Veuillez saisir une valeur entre 0 et 20 : ");
    }
    nettoyer_buffer();

   
    fprintf(fic_notes, "%d|%d|%.2f|%.2f\n", e.numero, m.reference, n.noteDS, n.noteCC);
    fclose(fic_notes);
    
    printf("\nNotes enregistrees avec succes pour l etudiant %d dans la matiere %d!\n", e.numero, m.reference);
}

void note_etudiant_classe() {
    int numero_etudiant;
    char code_classe[10] = "";
    Note n;
    int trouve = 0;
    int notes_ajoutees = 0;

    printf("\n--- Ajout des notes d un etudiant dans toutes ses matieres ---\n");

    do {
        printf("Numero de l etudiant : ");
        scanf("%d", &numero_etudiant);
        nettoyer_buffer();

        if (!etudiant_existe(numero_etudiant)) {
            printf("Erreur: Cet etudiant n existe pas ! Voici la liste :\n");
            afficher_liste_etudiants();
        }
    } while (!etudiant_existe(numero_etudiant));

    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        printf("Erreur : fichier etudiants.csv introuvable.\n");
        return;
    }

    char ligne[256];
    fgets(ligne, sizeof(ligne), fichier); // sauter en-tête

    while (fgets(ligne, sizeof(ligne), fichier)) {
        Etudiant e;
        if (sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", 
                  &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe) >= 5) {
            if (e.numero == numero_etudiant) {
                strcpy(code_classe, e.code_classe);
                break;
            }
        }
    }
    fclose(fichier);

    if (strlen(code_classe) == 0) {
        printf("Classe non trouvee pour l etudiant %d\n", numero_etudiant);
        return;
    }

    FILE *fichier_associations = fopen("classe_matiere.csv", "r");
    if (fichier_associations == NULL) {
        printf("Erreur : fichier classe_matiere.csv introuvable.\n");
        return;
    }

    FILE *fic = fopen("note.csv", "a");
    if (fic == NULL) {
        fclose(fichier_associations);
        printf("Erreur douverture du fichier de notes.\n");
        return;
    }

    while (fgets(ligne, sizeof(ligne), fichier_associations)) {
        faire_classe_matiere cm;
        if (sscanf(ligne, "%[^|]|%d", cm.code_classe, &cm.reference_matiere) == 2) {
            if (strcmp(cm.code_classe, code_classe) == 0) {
                trouve = 1;
                if (note_existe(numero_etudiant, cm.reference_matiere)) {
                    printf("Note deja enregistree pour la matiere %d\n", cm.reference_matiere);
                    continue;
                }

                printf("\nMatiere : %d\n", cm.reference_matiere);
                 do
                {
                    printf(" Note de DS: ");
                    scanf("%f", &n.noteDS);
                } while (n.noteDS<0 || n.noteDS>20);
                do
                {
                    printf("Note de CC: ");
                    scanf("%f", &n.noteCC);
                } while (n.noteCC<0 || n.noteCC>20);
                nettoyer_buffer();

                n.reference = cm.reference_matiere;
                fprintf(fic, "%d|%d|%.2f|%.2f\n", numero_etudiant, n.reference, n.noteDS, n.noteCC);
                notes_ajoutees++;
            }
        }
    }

    fclose(fichier_associations);
    fclose(fic);

    if (!trouve) {
        printf("Aucune matiere trouvee pour la classe %s\n", code_classe);
    } else {
        printf("\n%d note(s) ajoutee(s) pour letudiant %d.\n", notes_ajoutees, numero_etudiant);
    }
}

void note_classe_matiere() {
    Matiere m;
    Classe c;
    Etudiant e;
    Note n;
    int trouve = 0;

    FILE *fic = fopen("note.csv", "a");
    if (fic == NULL) {
        printf("\nErreur lors de louverture de note.csv\n");
        return;
    }

    do {
        printf("Reference de la matiere : ");
        scanf("%d", &m.reference);
        nettoyer_buffer();

        if (!matiere_existe(m.reference)) {
            printf("Cette matiere nexiste pas !\n");
            afficher_liste_matieres();
        }
    } while (!matiere_existe(m.reference));

    do {
        printf("Code de la classe : ");
        scanf("%s", c.code);
        nettoyer_buffer();

        if (!classe_existe(c.code)) {
            printf("Cette classe nexiste pas !\n");
            afficher_liste_classes();
        }
    } while (!classe_existe(c.code));

    if (!association_existe(c.code, m.reference)) {
        printf("La matiere %d nest pas associee à la classe %s.\n", m.reference, c.code);
        fclose(fic);
        return;
    }

    FILE *fichier = fopen("etudiants.csv", "r");
    if (fichier == NULL) {
        printf("Erreur douverture de etudiants.csv\n");
        fclose(fic);
        return;
    }

    char ligne[256];
    fgets(ligne, sizeof(ligne), fichier); // en-tête

    while (fgets(ligne, sizeof(ligne), fichier)) {
        if (sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]", 
                   &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe) == 6) {
            if (strcasecmp(c.code, e.code_classe) == 0) {
                trouve = 1;

                if (note_existe(e.numero, m.reference)) {
                    printf("Note deja enregistree pour %s %s\n", e.prenom, e.nom);
                    continue;
                }

                printf("\nNote de letudiant %s %s\n", e.prenom, e.nom);
                do
                {
                    printf(" Note de DS: ");
                    scanf("%f", &n.noteDS);
                } while (n.noteDS<0 || n.noteDS>20);
                do
                {
                    printf("Note de CC: ");
                    scanf("%f", &n.noteCC);
                } while (n.noteCC<0 || n.noteCC>20);
                nettoyer_buffer();

                fprintf(fic, "%d|%d|%.2f|%.2f\n", e.numero, m.reference, n.noteDS, n.noteCC);
            }
        }
    }

    fclose(fichier);
    fclose(fic);

    if (trouve) {
        printf("\nNotes enregistrees pour la classe %s.\n", c.code);
    } else {
        printf("Aucun etudiant trouve dans la classe %s.\n", c.code);
    }
}

void  menu_ajout_notes() {
    int choix;
   do{

    system("cls || clear");
    printf("\n----------------sous Menu Ajout Note----------------\n");
    printf("1. Ajouter des notes d un etudiant dans une matiere\n");
    printf("2. Ajout des notes d un etudiant dans toutes ses matieres\n");
    printf("3. Ajout des notes d une classe dans une matiere\n");
    printf("4. Retour  menu gestion notes\n");
    printf("------------------------------------------------------\n");
    printf("Veuillez saisir votre choix\n");
    scanf("%d",&choix);
    switch(choix){
        case 1:
           note_etudiant_matiere();
        break;
        case 2:  
           note_etudiant_classe();
        break;
        case 3:
            note_classe_matiere();
        break;
        case 4:
            printf("Retour au menu principal...\n");
        break;
        default :
            printf("Choix invalide\n");
        break;
    }
     if (choix != 4) {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
        }
    } while (choix != 4);
}

void modifier_note() {
    int num_etudiant;
    int ref_matiere;
    Note n;
    char ligne[256];
    int trouve = 0;
    float nouvelle_note_CC, nouvelle_note_DS;

    printf("\n--- Modification de note ---\n");
    
    
    do {
        printf("Numero de l etudiant : ");
        scanf("%d", &num_etudiant);
        nettoyer_buffer();
        
        if (!etudiant_existe(num_etudiant)) {
            printf("Erreur: Cet etudiant n existe pas! Voici la liste des etudiants.\n");
            afficher_liste_etudiants();
        }
    } while (!etudiant_existe(num_etudiant));

    
    do {
        printf("Reference de la matiere : ");
        scanf("%d", &ref_matiere);
        nettoyer_buffer();
        
        if (!matiere_existe(ref_matiere)) {
            printf("Erreur: Cette reference n existe pas! Voici la liste des matieres.\n");
            afficher_liste_matieres();
        }
    } while (!matiere_existe(ref_matiere));

    
    char code_classe[10];
    FILE *fic_etudiant = fopen("etudiants.csv", "r");
    while (fgets(ligne, sizeof(ligne), fic_etudiant)) {
        Etudiant e;
        if (sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%9[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe) == 6) {
            if (e.numero == num_etudiant) {
                strcpy(code_classe, e.code_classe);
                break;
            }
        }
    }
    fclose(fic_etudiant);

    if (!association_existe(code_classe, ref_matiere)) {
        printf("Erreur: Cette matiere n est pas enseignee dans la classe de l etudiant.\n");
        return;
    }

    
    FILE *fic_notes = fopen("note.csv", "r");
    FILE *fic_temp = fopen("temp7.csv", "w");
    
   
    while (fgets(ligne, sizeof(ligne), fic_notes)) {
        if (sscanf(ligne, "%d|%d|%f|%f", &n.numero, &n.reference, &n.noteCC, &n.noteDS) == 4) {
            if (n.numero == num_etudiant && n.reference == ref_matiere) {
                trouve = 1;
                
                
            do
                {
                    printf("Nouvelle note de CC (%.2f) : ", n.noteCC);
                    scanf("%f", &nouvelle_note_CC);   
                } while (nouvelle_note_CC<0 || nouvelle_note_CC>20);
            do
                {
                    printf("Nouvelle note de DS (%.2f) : ", n.noteDS);
                    scanf("%f", &nouvelle_note_DS);
                } while (nouvelle_note_DS<0 || nouvelle_note_DS>20);
                
             
                fprintf(fic_temp, "%d|%d|%.2f|%.2f\n", num_etudiant, ref_matiere, nouvelle_note_CC, nouvelle_note_DS);
            } else {
                
                fprintf(fic_temp, "%s", ligne);
            }
        }
    }
    
    fclose(fic_notes);
    fclose(fic_temp);
    
    if (trouve) {
        remove("note.csv");
        rename("temp7.csv", "note.csv");
        printf("Note modifiee avec succes!\n");
    } else {
        remove("temp7.csv");
        printf("Aucune note existante a modifier.\n");
    }
}

void supprimer_note()
{
    int num_etudiant;
    int ref_matiere;
    Note n;
    char ligne[256];
    int trouve = 0;
    
    printf("\n--- Suppression de note ---\n");
    
    
   do {
        printf("Numero de l etudiant : ");
        scanf("%d", &num_etudiant);
        nettoyer_buffer();
        
        if (!etudiant_existe(num_etudiant)) {
            printf("Erreur: Cet etudiant n existe pas! Voici la liste des etudiants.\n");
            afficher_liste_etudiants();
        }
    } while (!etudiant_existe(num_etudiant));

    char code_classe[10];
    FILE *fichier = fopen("etudiants.csv", "r");
    while (fgets(ligne, sizeof(ligne), fichier)) {
        Etudiant e;
        if (sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%9[^|]", &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe) == 6) {
            if (e.numero == num_etudiant) {
                strcpy(code_classe, e.code_classe);
                break;
            }
        }
    }
    fclose(fichier);

    do {
        printf("Reference de la matiere : ");
        scanf("%d", &ref_matiere);
        nettoyer_buffer();
        
        if (!matiere_existe(ref_matiere)) {
            printf("Erreur: Cette reference n existe pas! Voici la liste des matieres.\n");
            afficher_liste_matieres();
        }
    } while (!matiere_existe(ref_matiere));

     FILE *fic_notes = fopen("note.csv", "r");
    FILE *fic_temp = fopen("temp8.csv", "w");
    
    while (fgets(ligne, sizeof(ligne), fic_notes)) {
        if (sscanf(ligne, "%d|%d|%f|%f", &n.numero, &n.reference, &n.noteDS, &n.noteCC) == 4) {
            if (n.numero == num_etudiant && n.reference == ref_matiere) {
                trouve = 1;
                continue; 
            }
        }
        fprintf(fic_temp, "%s", ligne);
    }
    
    fclose(fic_notes);
    fclose(fic_temp);
    
    if (trouve) {
        remove("note.csv");
        rename("temp8.csv", "note.csv");
        printf("Note supprimee avec succes!\n");
    } else {
        remove("temp8.csv");
        printf("Aucune note trouvee pour cette combinaison\n");
    }

}

void afficher_note_etudiant_matiere() {
    Note n;
    Etudiant e;
    FILE *ficNotes = fopen("note.csv", "r");
    if (ficNotes == NULL) {
        printf("Erreur lors de l ouverture du fichier note.csv\n");
        return;
    }

    int reference;
    int numero;

    do {
        printf("Reference de la matiere : ");
        scanf("%d", &reference);
        nettoyer_buffer();

        if (!matiere_existe(reference)) {
            printf("Erreur : Cette matiere n existe pas ! Voici la liste des matieres :\n");
            afficher_liste_matieres();
        }
    } while (!matiere_existe(reference));


    do {
        printf("Numero de l etudiant : ");
        scanf("%d", &numero);
        nettoyer_buffer();

        if (!etudiant_existe(numero)) {
            printf("Erreur : Cet etudiant n existe pas ! Voici la liste des etudiants :\n");
            afficher_liste_etudiants();
        }
    } while (!etudiant_existe(numero));

    FILE *fichEtudiants = fopen("etudiants.csv", "r");
    if (fichEtudiants == NULL) {
        printf("Erreur lors de l ouverture de etudiants.csv\n");
        fclose(ficNotes);
        return;
    }

    char ligne[256];
    int trouve = 0;

    while (fgets(ligne, sizeof(ligne), fichEtudiants)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|\n]", 
               &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);

        if (e.numero == numero) {
        
            if (association_existe(e.code_classe, reference)) {
                char ligneNote[256];

                while (fgets(ligneNote, sizeof(ligneNote), ficNotes)) {
                    sscanf(ligneNote, "%d|%d|%f|%f", &n.numero, &n.reference, &n.noteCC, &n.noteDS);

                    if (n.numero == numero && n.reference == reference) {
                        printf("Prenom : %s | Nom : %s | Note CC : %.2f | Note DS : %.2f\n",
                               e.prenom, e.nom, n.noteCC, n.noteDS);
                        trouve = 1;
                        break;
                    }
                }

                if (!trouve) {
                    printf("Aucune note trouvee pour cet etudiant dans cette matiere.\n");
                }

            } else {
                printf("Cette matiere n est pas enseignee dans la classe de l etudiant.\n");
            }
            break; 
        }
    }

    fclose(ficNotes);
    fclose(fichEtudiants);
}

void afficher_note_etudiant_classe() {
    int numero;
    Note n;
    Etudiant e;
    Matiere m;

    FILE *ficNotes = fopen("note.csv", "r");
    if (ficNotes == NULL) {
        printf("Erreur lors de l ouverture du fichier note.csv\n");
        return;
    }

    do {
        printf("Numero de l etudiant : ");
        scanf("%d", &numero);
        nettoyer_buffer();

        if (!etudiant_existe(numero)) {
            printf("Erreur : Cet etudiant n existe pas ! Voici la liste des etudiants :\n");
            afficher_liste_etudiants();
        }
    } while (!etudiant_existe(numero));


    FILE *fichEtudiants = fopen("etudiants.csv", "r");
    if (fichEtudiants == NULL) {
        printf("Erreur lors de l ouverture de etudiants.csv\n");
        fclose(ficNotes);
        return;
    }


    char ligne[256];
    int trouve = 0;

    while (fgets(ligne, sizeof(ligne), fichEtudiants)) {
        sscanf(ligne, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|\n]",
               &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe);

        if (e.numero == numero) {
            trouve = 1;
            break;
        }
    }

    fclose(fichEtudiants);

    if (!trouve) {
        printf("etudiant introuvable.\n");
        fclose(ficNotes);
        return;
    }

    printf("\nNotes de %s %s dans les matieres de la classe %s :\n", e.prenom, e.nom, e.code_classe);

    
    FILE *ficMatiere = fopen("matieres.csv", "r");
    if (ficMatiere == NULL) {
        printf("Erreur lors de l ouverture du fichier matieres.csv\n");
        fclose(ficNotes);
        return;
    }

    char ligneMatiere[256];
    int matiereTrouvee = 0;

    while (fgets(ligneMatiere, sizeof(ligneMatiere), ficMatiere)) {
        if (sscanf(ligneMatiere, "%d|%[^|]|%d", &m.reference, m.libelle, &m.coefficient) == 3) {
            if (association_existe(e.code_classe, m.reference)) {
                matiereTrouvee = 1;
                rewind(ficNotes); 
                int noteTrouvee = 0;
                char ligneNote[256];

                while (fgets(ligneNote, sizeof(ligneNote), ficNotes)) {
                    if (sscanf(ligneNote, "%d|%d|%f|%f", &n.numero, &n.reference, &n.noteCC, &n.noteDS) == 4) {
                        if (n.numero == numero && n.reference == m.reference) {
                            printf("Matiere : %s | Note CC : %.2f | Note DS : %.2f\n",
                                   m.libelle, n.noteCC, n.noteDS);
                            noteTrouvee = 1;
                        }
                    }
                }

                if (!noteTrouvee) {
                    printf("Matiere : %s | Aucune note trouvee.\n", m.libelle);
                }
            }
        }
    }

    if (!matiereTrouvee) {
        printf("Aucune matiere associee a la classe %s.\n", e.code_classe);
    }

    fclose(ficNotes);
    fclose(ficMatiere);
}

void afficher_classe_matiere() {
    int reference;
    Matiere m;
    Etudiant e;
    Note n;


    FILE *ficMatiere = fopen("matieres.csv", "r");
    if (ficMatiere == NULL) {
        printf("Erreur lors de l ouverture de matieres.csv\n");
        return;
    }

    do {
        printf("Reference de la matiere : ");
        scanf("%d", &reference);
        nettoyer_buffer();

        if (!matiere_existe(reference)) {
            printf("Erreur : Cette matiere n existe pas !\n");
            
        }
    } while (!matiere_existe(reference));

    char ligneMatiere[256];
    int trouveMatiere = 0;

    while (fgets(ligneMatiere, sizeof(ligneMatiere), ficMatiere)) {
        if (sscanf(ligneMatiere, "%d|%[^|]|%d", &m.reference, m.libelle, &m.coefficient) == 3) {
            if (m.reference == reference) {
                trouveMatiere = 1;
                break;
            }
        }
    }

    fclose(ficMatiere);

    if (!trouveMatiere) {
        printf("Matiere introuvable.\n");
        return;
    }

    char code_classe[20];
    printf("Code de la classe : ");
    fgets(code_classe, sizeof(code_classe), stdin);
    strtok(code_classe, "\n");  

    if (!association_existe(code_classe, reference)) {
        printf("La matiere %s n est pas enseignee dans la classe %s.\n", m.libelle, code_classe);
        return;
    }
    FILE *ficEtudiants = fopen("etudiants.csv", "r");
    FILE *ficNotes = fopen("note.csv", "r");
    if (ficEtudiants == NULL || ficNotes == NULL) {
        printf("Erreur lors de l ouverture de etudiants.csv ou note.csv\n");
        if (ficEtudiants) fclose(ficEtudiants);
        if (ficNotes) fclose(ficNotes);
        return;
    }

    char ligneEtu[256];
    printf("\netudiants de la classe %s ayant des notes dans la matiere %s :\n", code_classe, m.libelle);
    printf("-----------------------------------------------------------------------\n");

    while (fgets(ligneEtu, sizeof(ligneEtu), ficEtudiants)) {
        if (sscanf(ligneEtu, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|\n]",
                   &e.numero, e.nom, e.prenom, e.email, e.date_naissance, e.code_classe) == 6) {

            if (strcmp(e.code_classe, code_classe) == 0) {
                rewind(ficNotes);  

                char ligneNote[256];
                while (fgets(ligneNote, sizeof(ligneNote), ficNotes)) {
                    if (sscanf(ligneNote, "%d|%d|%f|%f", &n.numero, &n.reference, &n.noteCC, &n.noteDS) == 4) {
                        if (n.numero == e.numero && n.reference == reference) {
                            printf("Nom : %s | Prenom : %s | Note CC : %.2f | Note DS : %.2f\n",
                                   e.nom, e.prenom, n.noteCC, n.noteDS);
                        }
                    }
                }
            }
        }
    }

    fclose(ficEtudiants);
    fclose(ficNotes);
}

void menu_consultation_notes(){ 
        int choix;
   do{
    system("cls || clear");
    printf("\n----------------Sous Menu Consultation Note----------------\n");
    printf("1. Afficher les notes d un etudiant dans une matiere\n");
    printf("2. Afficher les notes d un etudiant dans toutes ses matieres\n");
    printf("3. Afficher les notes d une classe dans une matiere\n");
    printf("4. Retour menu gestions des notes\n");
    printf("\n------------------------------------------------------------\n");
    printf("Veuillez saisir votre chox\n");
    scanf("%d",&choix);
    switch(choix){
        case 1:
           afficher_note_etudiant_matiere();
        break;
        case 2:  
          afficher_note_etudiant_classe();
        break;
        case 3:
          afficher_classe_matiere();
        break;
        case 4:
          printf("Retour au menu gestion des notes...\n");
        break;
        default :
           printf("Choix invalide\n");
        break;
    }
     if (choix != 4) {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
        }
 
    } while (choix != 4);
}

//Sous-menus
void sous_menu_classe() {
    int choix;
    do {
        system("cls || clear");
        printf("\n===== GESTION DES CLASSES =====\n");
        printf("1. Ajouter une classe\n");
        printf("2. Afficher la liste des classes\n");
        printf("3. Rechercher une classe par code\n");
        printf("4. Rechercher une classe par nom\n");
        printf("5. Modifier une classe\n");
        printf("6. Supprimer une classe\n");
        printf("7. Retour au menu principal\n");
        printf("==============================\n");
        
        printf("Votre choix : ");
        scanf("%d", &choix);
        nettoyer_buffer();

        switch (choix) {
            case 1:
                ajouter_classe();
                break;
            case 2:
                afficher_liste_classes();
                break;
            case 3:
                rechercher_classe_par_code();
                break;
            case 4:
                rechercher_classe_par_nom();
                break;
            case 5:
                modifier_classe();
                break;
            case 6:
                supprimer_classe();
                break;
            case 7:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide! Veuillez reessayer.\n");
                break;
        }
        
        if (choix != 7) {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
        }
    } while (choix != 7);
}

void sous_menu_etudiant() {
    int choix;
    do {
        system("cls || clear");
        printf("\n===== GESTION DES eTUDIANTS =====\n");
        printf("1. Ajouter un etudiant\n");
        printf("2. Afficher tous les etudiants\n");
        printf("3. Rechercher par numero\n");
        printf("4. Rechercher par nom\n");
        printf("5. Afficher par classe\n");
        printf("6. Modifier un etudiant\n");
        printf("7. Supprimer un etudiant\n");
        printf("8. Retour au menu principal\n");
        printf("=================================\n");
        
        printf("Votre choix : ");
        scanf("%d", &choix);
        nettoyer_buffer();

        switch (choix) {
            case 1:
                ajouter_etudiant();
                break;
            case 2:
                afficher_liste_etudiants();
                break;
            case 3:
                rechercher_etudiant_par_numero();
                break;
            case 4:
                rechercher_etudiant_par_nom();
                break;
            case 5:
                afficher_etudiants_par_classe();
                break;
            case 6:
                modifier_etudiant();
                break;
            case 7:
                supprimer_etudiant();
                break;
            case 8:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide! Veuillez reessayer.\n");
                break;
        }
        
        if (choix != 8) {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
        }
    } while (choix != 8);
}

void sous_menu_matiere() {
    int choix;
    do {
        system("cls || clear");
        printf("\n===== GESTION DES MATIERES =====\n");
        printf("1. Ajouter une matiere\n");
        printf("2. Rechercher par reference\n");
        printf("3. Rechercher par nom\n");
        printf("4. Afficher la liste des matieres\n");
        printf("5. Modifier une matiere\n");
        printf("6. Supprimer une matiere \n");
        printf("7. Associer a une classe\n");
        printf("8. Dissocier d une classe\n");
        printf("9. Afficher par classe\n");
        printf("10. Afficher les classes d une matiere\n");
        printf("11. Retour au menu principal\n");
        printf("================================\n");
        
        printf("Votre choix : ");
        scanf("%d", &choix);
        nettoyer_buffer();

        switch (choix) {
            case 1:
                ajouter_matiere();
                break;
            case 2:
                rechercher_matiere();
                break;
            case 3:
                rechercher_matiere_par_nom();
                break;
            case 4:
                afficher_liste_matieres();
                break;
            case 5:
                modifier_matiere();
                break;
            case 6:
                supprimer_matiere();
                break;    
            case 7:
                associer_matiere_classe();
                break;
            case 8:
                dissocier_matiere_classe();
                break;
            case 9:
                afficher_matieres_par_classe();
                break;
            case 10:
                afficher_classes_par_matiere();
                break;
            case 11:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide! Veuillez reessayer.\n");
                break;
        }
        
        if (choix != 11) {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
        }
    } while (choix != 11);
}

void sous_menu_notes() {
       int choix;
       do{
        system("cls || clear");
        printf("\n===== GESTION DES NOTES =====\n");
        printf("1. Ajouter des notes\n");
        printf("2. Modifier une note\n");
        printf("3. Supprimer une note\n");
        printf("4. Consulter des notes\n");
        printf("5. Retour au menu principal\n");
        printf("==============================\n");


       
       
        printf("Votre choix : ");
        scanf("%d", &choix);
        nettoyer_buffer();         
    switch (choix) {
            case 1:
             menu_ajout_notes(); 
                break;
            case 2:
               modifier_note();
                break;
            case 3:
              supprimer_note();
                break;
            case 4:
                menu_consultation_notes(); 
                break;
            case 5:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide!\n");
                break;
        }
        if (choix != 5) {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
        }
    } while (choix != 5);
   
}