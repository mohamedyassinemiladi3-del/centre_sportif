
#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <gtk/gtk.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "equipement.h"

/* Global variables */
extern int type_equipement;
extern int is_reservable;

/* Main window callback */
void on_button_ajouter_clicked(GtkWidget *objet_graphique, gpointer user_data);

/* RadioButton callbacks */
void on_radiobutton_compound_toggled(GtkToggleButton *togglebutton, gpointer user_data);
void on_radiobutton_simple_toggled(GtkToggleButton *togglebutton, gpointer user_data);

/* Checkbox callback */
void on_checkbutton_reservable_toggled(GtkToggleButton *togglebutton, gpointer user_data);

/* Button callbacks */
void on_button_annuler_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button_sauvegarder_clicked(GtkWidget *objet_graphique, gpointer user_data);

void on_button_modifier_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button_sauvegarder_modif_clicked(GtkWidget *objet_graphique, gpointer user_data);




                                        


void
on_treeview1_cursor_changed            (GtkTreeView     *treeview,
                                        gpointer         user_data);

void
on_treeview1_row_activated             (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_Gestion_show                        (GtkWidget       *widget,
                                        gpointer         user_data);
                                        
                                        
void rafraichir_treeview(GtkWidget *treeview);




void
on_button_mod_annuler_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_mod_sauvegarder_clicked      (GtkButton       *button,
                                        gpointer         user_data);
                                        

void
on_button_supprimer_clicked            (GtkButton       *button,
                                        gpointer         user_data);


                                        







void
on_button_recherche_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_refresh_clicked              (GtkButton       *button,
                                        gpointer         user_data);
void
on_button_annuler_recherche_clicked    (GtkButton       *button,
                                        gpointer         user_data);

                                        




void
on_button_reservation_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_reservation__show                   (GtkWidget       *widget,
                                        gpointer         user_data);
#endif





void
on_button_res_sauvegarder_clicked      (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_res_annuler_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_button_res_comf_ref_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_refresh_clicked                     (GtkButton       *button,
                                        gpointer         user_data);

void
on_gest_clicked                        (GtkButton       *button,
                                        gpointer         user_data);

void
on_gest_mod_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_gest_res_clicked                    (GtkButton       *button,
                                        gpointer         user_data);
