#include "library.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>

int main() {
    
    int choix;
    do {
        system("cls || clear");
        printf("\n=== GESTION SCOLAIRE ===\n");
        printf("1. Gestion des etudiants\n");
        printf("2. Gestion des matieres\n");
        printf("3. Gestion des classes\n");
        printf("4. Gestion des notes\n");
        printf("5. Quitter\n");
        
        printf("\nVotre choix : ");
        scanf("%d", &choix);
        nettoyer_buffer();

        switch(choix) {
            case 1:
                sous_menu_etudiant();
                break;
            case 2:
                sous_menu_matiere();
                break;
            case 3:
                sous_menu_classe();
                break;
            case 4:
                sous_menu_notes();
                break;
            case 5:
                printf("\nAu revoir !\n");
                break;
            default:
                printf("\nChoix invalide ! Veuillez reessayer.\n");
                break;
        }
        
        if (choix != 5) {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
        }
    } while (choix != 5);

    return 0;
}