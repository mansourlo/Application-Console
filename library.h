//gestion des etudiants
int etudiant_existe(int numero);
int etudiant_dans_classe(int numero_etudiant, const char* code_classe);
void ajouter_etudiant();
void afficher_liste_etudiants();
void rechercher_etudiant_par_numero();
void rechercher_etudiant_par_nom();
void afficher_etudiants_par_classe();
void modifier_etudiant();
void supprimer_etudiant();

//gestions des classes
int classe_existe(const char* code);
void ajouter_classe();
void afficher_liste_classes();
void rechercher_classe_par_code();
void rechercher_classe_par_nom();
void modifier_classe();
void supprimer_classe();

//gestion de matieres
int matiere_existe(int reference);
void ajouter_matiere();
void afficher_liste_matieres();
void rechercher_matiere();
void rechercher_matiere_par_nom();
void modifier_matiere();
void supprimer_matiere();

//gestion des associations classe-matiere
int association_existe(const char* code_classe, int reference_matiere);
void associer_matiere_classe();
void dissocier_matiere_classe();
void afficher_matieres_par_classe();
void afficher_classes_par_matiere();

//gestion des notes
int note_existe(int numero_etudiant, int reference_matiere);
void  menu_ajout_notes();
void note_etudiant_classe();
void note_classe_matiere();
void note_etudiant_matiere(); 
void  modifier_note();
void supprimer_note();
void menu_consultation_notes(); 
void afficher_etudiant_classe();
void afficher_classe_matiere();
void afficher_etudiant_matiere();

//fonctions utilitaires
int valider_date(const char* date);
void nettoyer_buffer();

//les sous-menus
void sous_menu_classe();
void sous_menu_etudiant();
void sous_menu_matiere();
void sous_menu_notes();
