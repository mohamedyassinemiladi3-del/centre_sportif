#ifndef RESERVATION

#include "equipement.h"



typedef struct{
    int heure;
    int minute;
}periode;




    
 typedef struct{
        char cours[100];
        char ref[10];
        int quantite_reservee;              // Reference to the equipment being reserved
        date date_reservation;       // Date when reservation was made (YYYY-MM-DD)
        periode heure_reservation;            // Start time (HH:MM)
        char duree_reservation[50];
        char centre[50];                  // Center ID
        char salle[50];
        char confirmer_ref[10];                   
    
    }reservation;

    int reservee(char *, reservation , int *);
    int valide(char * ,equipement *e , char *ref);

#endif

