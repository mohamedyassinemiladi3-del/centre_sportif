#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "equipement.h"





int ajouter(char * filename, equipement e)
{
    FILE * f = fopen(filename, "a");
    if (f != NULL)
    {
        fprintf(f,  "%s  %s  %s  %s  %s   {%d,%d,%d},   %d   %d  %s  %d\n",
                    e.ref, e.nom, e.type, e.centre, e.salle, e.date_aqui.jour, e.date_aqui.mois, e.date_aqui.annee,e.compound, e.quantite_dspo, e.etat, e.reservable);
        fclose(f);
        return 1;
    }
    else return 0;
}


int modifier(char * filename, char ref[15], equipement nouv)
{
    int tr = 0;
    equipement e;
    FILE * f = fopen(filename, "r");
    FILE * f2 = fopen("new.txt", "w");
    if (f != NULL && f2 != NULL)
    {   
        // Updated fscanf to match the new fprintf format
        while(fscanf(f, "%s  %s  %s  %s  %s   {%d,%d,%d},   %d   %d  %s  %d\n",
            e.ref, e.nom, e.type, e.centre, e.salle,
            &e.date_aqui.jour, &e.date_aqui.mois, &e.date_aqui.annee,
            &e.compound, &e.quantite_dspo, e.etat, &e.reservable) != EOF)
        {
            if (strcmp(e.ref, ref) == 0)
            {
                fprintf(f2, "%s  %s  %s  %s  %s   {%d,%d,%d},   %d   %d  %s  %d\n",
                    nouv.ref, nouv.nom, nouv.etat, nouv.centre, nouv.salle,
                    nouv.date_aqui.jour, nouv.date_aqui.mois, nouv.date_aqui.annee,
                    nouv.compound, nouv.quantite_dspo, nouv.type, nouv.reservable);
                tr = 1;
            } else {
                fprintf(f2, "%s  %s  %s  %s  %s   {%d,%d,%d},   %d   %d  %s  %d\n",
                    e.ref, e.nom, e.etat, e.centre, e.salle,
                    e.date_aqui.jour, e.date_aqui.mois, e.date_aqui.annee,
                    e.compound, e.quantite_dspo, e.type, e.reservable);
            }
        }
    }
    fclose(f);
    fclose(f2);
    remove(filename);
    rename("new.txt", filename);
    return tr;
}

int supprimer(char * filename, char ref[15])  
{
    int tr = 0;
    equipement e;
    FILE * f = fopen(filename, "r");
    FILE * f2 = fopen("nouv.txt", "w");
    if (f != NULL && f2 != NULL)
    {
        while(fscanf(f, "%s  %s  %s  %s  %s   {%d,%d,%d},   %d   %d  %s  %d\n",
                     e.ref, e.nom, e.etat, e.centre, e.salle,
                     &e.date_aqui.jour, &e.date_aqui.mois, &e.date_aqui.annee,
                     &e.compound, &e.quantite_dspo, e.type, &e.reservable) != EOF)
        {
            if (strcmp(e.ref, ref) == 0)
            {
                tr = 1;  
            } else {
              
                fprintf(f2, "%s  %s  %s  %s  %s   {%d,%d,%d},   %d   %d  %s  %d\n", 
                    e.ref, e.nom, e.etat, e.centre, e.salle, 
                    e.date_aqui.jour, e.date_aqui.mois, e.date_aqui.annee, 
                    e.compound, e.quantite_dspo, e.type, e.reservable);
            }
        }
    }
    fclose(f);
    fclose(f2);
    remove(filename);
    rename("nouv.txt", filename);
    return tr;
}

int recherche(char *filename, char *etat_filter, char *type_filter, char *prefix, int reservable_check, equipement results[])
{	
	g_print("hello recherche\n");
    int n = 0;
    equipement e;
    FILE *f = fopen(filename, "r");
    
    if (f != NULL)
    {
    	g_print("reading file\n");
        char ligne[512];
        
        // Use fgets() + sscanf() like rafraichir_treeview() - THIS WORKS!
        while (n < 100 && fgets(ligne, sizeof(ligne), f) != NULL)
        {
            // Parse with EXACT format matching your file
            int nb_champs = sscanf(ligne, "%s %s %s %s %s {%d,%d,%d}, %d %d %s %d",
                       e.ref, e.nom, e.etat, e.centre, e.salle, 
                       &e.date_aqui.jour, &e.date_aqui.mois, &e.date_aqui.annee,
                       &e.compound, 
                       &e.quantite_dspo, e.type, &e.reservable);

					
			

            g_print("kammelt9rit l file\n");
            int match = 1;
            
            // Estado filter
            if(etat_filter != NULL && etat_filter[0] != '\0') {
                g_print("  Comparaison État: '%s' == '%s'? ", e.etat, etat_filter);
                if(strcmp(e.etat, etat_filter) != 0) {
                    
                    match = 0;
                } 
            }
        
            // Type filter
            if(type_filter != NULL && type_filter[0] != '\0' && match) {
                g_print("  Comparaison Type: '%s' == '%s'? ", e.type, type_filter);
                if(strcmp(e.type, type_filter) != 0) {
                    
                    match = 0;
                } 
            }
        
            // Name prefix filter
            if(prefix != NULL && prefix[0] != '\0' && match) {
                int len = strlen(prefix);
                g_print("  Comparaison Nom: '%s' commence par '%s'? ", e.nom, prefix);
                if(strncmp(e.nom, prefix, len) != 0) {
                   
                    match = 0;
                } 
            }
        
            // Reservable filter
            if( reservable_check == 1 && e.reservable == 0) {
                g_print("  Réservable: NON (filtré)\n");
                match = 0;
            }
        
            if(match) {
                results[n] = e;
                g_print(" Match trouvé: ref=%s, nom=%s, type=%s, etat=%s\n\n", 
                        e.ref, e.nom, e.type, e.etat);
                n++;
            }
        }
        fclose(f);
    }
    else
    {
        g_print("ERREUR: Impossible d'ouvrir le fichier %s\n", filename);
    }
    
    return n;
}



void statistics(char *filename, int *total, int *maint)
{
    equipement e;
    FILE *f = fopen(filename, "r");
    

    *total = 0;
    *maint = 0;
	if(f != NULL){
    while (fscanf(f, "%s  %s  %s  %s  %s   {%d,%d,%d},   %d   %d  %s  %d\n",
                  e.ref, e.nom, e.type, e.centre, e.salle,
                  &e.date_aqui.jour, &e.date_aqui.mois, &e.date_aqui.annee,
                  &e.compound, &e.quantite_dspo, e.etat, &e.reservable) != EOF)
    {
        (*total)++;
        if (strcmp(e.etat, "en maintenance") == 0) {
            (*maint)++;
        }
    }
	
    fclose(f);
    }
}



						
                     









