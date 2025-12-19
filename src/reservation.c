
#include "reservation.h"
#include "equipement.h"
#include <stdio.h>
#include <string.h>
#include <gtk/gtk.h>

int valide(char *filename, equipement *e, char *ref)  // ← Receive pointer
{
    FILE *f;
    equipement temp;
    char ligne[512];
    
    f = fopen(filename, "r");
    if (f == NULL) {
        g_print("ERREUR: Impossible d'ouvrir %s\n", filename);
        return 0;
    }
    
    g_print("Recherche de l'équipement ref='%s'\n", ref);
    
    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        int nb = sscanf(ligne, "%s %s %s %s %s {%d,%d,%d}, %d %d %s %d",
                       temp.ref, temp.nom, temp.etat, temp.centre, temp.salle,
                       &temp.date_aqui.jour, &temp.date_aqui.mois, &temp.date_aqui.annee,
                       &temp.compound, &temp.quantite_dspo, temp.type, &temp.reservable);
        
        if (nb >= 12 && strcmp(temp.ref, ref) == 0) {
            *e = temp;  // ← Dereference pointer to copy data
            fclose(f);
            g_print("✓ Équipement trouvé: ref=%s, qté=%d\n", 
                    temp.ref, temp.quantite_dspo);
            return 1;
        }
    }
    
    fclose(f);
    g_print("✗ Équipement non trouvé: ref='%s'\n", ref);
    return 0;
}


int reservee(char * filename, reservation r, int *quantitee)
{
    FILE *f;
    f=fopen(filename,"a");
    if(f != NULL)
    {   
        
        fprintf(f, "%s %s {%d,%d,%d} %s %s %s %s %d\n", r.cours, r.ref, r.date_reservation.jour,r.date_reservation.mois, r.date_reservation.annee, r.duree_reservation, r.centre, r.salle, r.confirmer_ref, r.quantite_reservee);
        quantitee -= r.quantite_reservee;
        fclose(f);
        return 1;
    }else{
        return 0;
    }
}





