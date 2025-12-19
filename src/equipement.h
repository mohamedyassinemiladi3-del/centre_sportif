#ifndef EQUIP
#define EQUIP




typedef struct{
    int total;
    int en_maintenance;
    int res;
} equip_stat;

typedef struct{
    int jour;
    int mois;
    int annee;
} date;

typedef struct{
    char ref[15];
    char nom[40];
    char etat[100];
    char centre[100];
    char salle[100];
    date date_aqui;
    int compound;
    int quantite_dspo;
    char type[100];
    int reservable;
} equipement;






int ajouter(char *, equipement );
int modifier(char *, char[], equipement );
int supprimer(char *, char [] );
int recherche(char * ,char *,char *,char *, int , equipement[] );
void statistics(char *, int * , int *);
int recherche_ref(char* , equipement , char *);


#endif

