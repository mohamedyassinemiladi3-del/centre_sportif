#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "equipement.h"
#include "reservation.h" 


int type_equipement = 1;
int is_reservable = 0;



void on_button_ajouter_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *window_gestion;
    GtkWidget *window_ajout;
    
    window_gestion = gtk_widget_get_toplevel(objet_graphique);
    
    
    window_ajout = create_Ajouter_equipements();
    gtk_widget_show(window_ajout);
     g_object_set_data(G_OBJECT(window_ajout), "window_gestion", window_gestion);
	gtk_widget_show(window_ajout);
	
}


void on_button_modifier_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
     GtkWidget *treeview;
     GtkWidget *window_gestion;
     GtkWidget *window_modif;
     GtkTreeSelection *selection;
     GtkTreeModel *model;
     GtkTreeIter iter;
     char *ref = NULL;  
     
     window_gestion = gtk_widget_get_toplevel(objet_graphique);
     treeview = lookup_widget(window_gestion, "equipements");
     
     if (treeview == NULL) {
        g_print("ERREUR: TreeView introuvable\n");
        return;
     }
        
     selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
     
     if (gtk_tree_selection_get_selected(selection, &model, &iter)) {

        gtk_tree_model_get(model, &iter, 0, &ref, -1);
        
        if (ref == NULL) {
            g_print("ERREUR: Référence NULL!\n");
            return;
        }
        
        g_print("Référence sélectionnée: %s\n", ref);
        
        window_modif = create_modification_d_equipement();
        

        g_object_set_data_full(G_OBJECT(window_modif), "ref_original",
                               g_strdup(ref), g_free);
        g_object_set_data(G_OBJECT(window_modif), "window_gestion",
                          window_gestion); 
        
        gtk_widget_show(window_modif);
        

        g_free(ref);
        
     } else {
        g_print("Aucun équipement sélectionné!\n");
     } 
}



	

void on_radiobutton_compound_toggled(GtkToggleButton *togglebutton, gpointer user_data)
{

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    {
        type_equipement = 1;
        printf("DEBUG: Equipment Type = Compound (1)\n");
    }
}

void on_radiobutton_simple_toggled(GtkToggleButton *togglebutton, gpointer user_data)
{

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    {
        type_equipement = 2;
        printf("DEBUG: Equipment Type = Simple (2)\n");
    }
}




void on_checkbutton_reservable_toggled(GtkToggleButton *togglebutton, gpointer user_data)
{
    if (gtk_toggle_button_get_active(GTK_CHECK_BUTTON(togglebutton)))
    {
        is_reservable = 1;
        printf("DEBUG: Equipment IS RESERVABLE\n");
    }
    else
    {
        is_reservable = 0;
        printf("DEBUG: Equipment is NOT RESERVABLE\n");
    }
}



void on_button_annuler_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *entry_ref;
    GtkWidget *entry_nom;
    GtkWidget *entry_centre;
    GtkWidget *entry_salle;
    GtkWidget *spinbutton_quantite;
    GtkWidget *spinbutton_jour;
    GtkWidget *spinbutton_mois;
    GtkWidget *spinbutton_ans;
    GtkWidget *combobox_type;
    GtkWidget *combobox_etat;
    GtkWidget *radiobutton_compound;
    GtkWidget *checkbutton_reservable;


    entry_ref = lookup_widget(objet_graphique, "entry_ref");
    entry_nom = lookup_widget(objet_graphique, "entry_nom");
    entry_centre = lookup_widget(objet_graphique, "entry_centre");
    entry_salle = lookup_widget(objet_graphique, "entry_salle");
    spinbutton_quantite = lookup_widget(objet_graphique, "spinbutton_quantite");
    spinbutton_jour = lookup_widget(objet_graphique, "spinbutton_jour");
    spinbutton_mois = lookup_widget(objet_graphique, "spinbutton_mois");
    spinbutton_ans = lookup_widget(objet_graphique, "spinbutton_ans");
    combobox_type = lookup_widget(objet_graphique, "combobox_type");
    combobox_etat = lookup_widget(objet_graphique, "combobox_etat");
    radiobutton_compound = lookup_widget(objet_graphique, "radiobutton_compound");
    checkbutton_reservable = lookup_widget(objet_graphique, "checkbutton_reservable");


    gtk_entry_set_text(GTK_ENTRY(entry_ref), "");
    gtk_entry_set_text(GTK_ENTRY(entry_nom), "");
    gtk_entry_set_text(GTK_ENTRY(entry_centre), "");
    gtk_entry_set_text(GTK_ENTRY(entry_salle), "");


    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_quantite), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_jour), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_mois), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_ans), 1);


    gtk_combo_box_set_active(GTK_COMBO_BOX(combobox_type), 0);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combobox_etat), 0);


    gtk_toggle_button_set_active(GTK_RADIO_BUTTON(radiobutton_compound), TRUE);

    /* Reset checkbox */
    gtk_toggle_button_set_active(GTK_CHECK_BUTTON(checkbutton_reservable), FALSE);


    type_equipement = 1;
    is_reservable = 0;

    printf("DEBUG: Form reset successfully\n");
}

void on_button_sauvegarder_clicked(GtkWidget *objet_graphique, gpointer user_data)
{

    GtkWidget *entry_ref;
    GtkWidget *entry_nom;
    GtkWidget *entry_centre;
    GtkWidget *entry_salle;
    GtkWidget *spinbutton_quantite;
    GtkWidget *spinbutton_jour;
    GtkWidget *spinbutton_mois;
    GtkWidget *spinbutton_ans;
    GtkWidget *combobox_type;
    GtkWidget *combobox_etat;
    GtkWidget *checkbutton_reservable;
    GtkWidget *window_ajout = gtk_widget_get_toplevel(objet_graphique);
    GtkWidget *window_gestion = g_object_get_data(G_OBJECT(window_ajout), "window_gestion");



    equipement new_equipment;


    char ref[50] = "";
    char nom[100] = "";
    char centre[100] = "";
    char salle[50] = "";
    char type_str[100] = "";
    char etat_str[100] = "";
    int quantite = 0;
    int jour = 0;
    int mois = 0;
    int annee = 0;
    int reservable = 0;


    entry_ref = lookup_widget(objet_graphique, "entry_ref");
    entry_nom = lookup_widget(objet_graphique, "entry_nom");
    entry_centre = lookup_widget(objet_graphique, "entry_centre");
    entry_salle = lookup_widget(objet_graphique, "entry_salle");
    spinbutton_quantite = lookup_widget(objet_graphique, "spinbutton_quantite");
    spinbutton_jour = lookup_widget(objet_graphique, "spinbutton_jour");
    spinbutton_mois = lookup_widget(objet_graphique, "spinbutton_mois");
    spinbutton_ans = lookup_widget(objet_graphique, "spinbutton_ans");
    combobox_type = lookup_widget(objet_graphique, "combobox_type");
    combobox_etat = lookup_widget(objet_graphique, "combobox_etat");
    checkbutton_reservable = lookup_widget(objet_graphique, "checkbutton_reservable");


    strcpy(ref, gtk_entry_get_text(GTK_ENTRY(entry_ref)));
    strcpy(nom, gtk_entry_get_text(GTK_ENTRY(entry_nom)));
    strcpy(centre, gtk_entry_get_text(GTK_ENTRY(entry_centre)));
    strcpy(salle, gtk_entry_get_text(GTK_ENTRY(entry_salle)));


    quantite = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_quantite));
    jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_jour));
    mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_mois));
    annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_ans));


    strcpy(type_str, gtk_combo_box_get_active_text(GTK_COMBO_BOX(combobox_type)));
    strcpy(etat_str, gtk_combo_box_get_active_text(GTK_COMBO_BOX(combobox_etat)));


    reservable = gtk_toggle_button_get_active(GTK_CHECK_BUTTON(checkbutton_reservable));


    if (strlen(ref) == 0 || strlen(nom) == 0 )
    {
        g_warning("ERREUR: La référence et le nom sont obligatoires!");
        return;
    }


    strcpy(new_equipment.ref, ref);
    strcpy(new_equipment.nom, nom);
    strcpy(new_equipment.type, type_str);
    strcpy(new_equipment.centre, centre);
    strcpy(new_equipment.salle, salle);
    strcpy(new_equipment.etat, etat_str);

    new_equipment.date_aqui.jour = jour;
    new_equipment.date_aqui.mois = mois;
    new_equipment.date_aqui.annee = annee;


    GtkWidget *radiobutton_compound = lookup_widget(objet_graphique, "radiobutton_compound");
    GtkWidget *radiobutton_simple = lookup_widget(objet_graphique, "radiobutton_simple");
    

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radiobutton_compound))) {
        new_equipment.compound = 1;
        printf("DEBUG: Compound button IS ACTIVE -> compound = 1\n");
    } else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radiobutton_simple))) {
        new_equipment.compound = 2;
        printf("DEBUG: Simple button IS ACTIVE -> compound = 2\n");
    }


    new_equipment.quantite_dspo = quantite;
    new_equipment.reservable = reservable;




    int save_result = ajouter("equipements.txt", new_equipment);

    if (save_result == 1)
    {
        printf("DEBUG: Equipment saved successfully via ajouter()\n");


        GtkWidget *dialog = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Équipement ajouté avec succès!");

        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        if(window_gestion != NULL){
     		GtkWidget *treeview = lookup_widget(window_gestion, "equipements");
     	if(treeview != NULL){
     		rafraichir_treeview(treeview);
     		g_print("sahit kacem treeview mise a jour");
     
     	}else{
     		g_print("hhhhhhhh 3awed aamel copier l chat");
     	}
     	}else{
     		g_print("window gestion non trouve");
     
     }  
     gtk_widget_destroy(window_ajout);
        


        on_button_annuler_clicked(objet_graphique, user_data);
    }
    else
    {
        printf("DEBUG: Equipment save FAILED\n");
        g_warning("ERREUR: Impossible de sauvegarder l'équipement");
        return;
    }
     
     
}

void on_button_mod_sauvegarder_clicked      (GtkButton       *button,
                                             gpointer       user_data)
{
   GtkWidget *window_modif;
   char ref_original[50];
   equipement nouv_equipment;
   
   g_print("===debut sauvegarde modificatin \n");
   window_modif = gtk_widget_get_toplevel(button);
   char *ref_temp = g_object_get_data(G_OBJECT(window_modif), "ref_original");
   if (ref_temp == NULL) {
        g_warning("ERREUR: Référence originale introuvable!");
        return;
    }
   strcpy(ref_original, ref_temp);
   g_print("Référence originale: %s\n", ref_original);
   
   
   
   
   GtkWidget *entry_mod_ref = lookup_widget(button, "entry_mod_ref");
   GtkWidget *entry_mod_nom = lookup_widget(button, "entry_mod_nom");
   GtkWidget *entry_mod_centre = lookup_widget(button, "entry_mod_centre");
   GtkWidget *entry_mod_salle = lookup_widget(button, "entry_mod_salle");
   GtkWidget *spinbutton_mod_quant = lookup_widget(button, "spinbutton_mod_quant");
   GtkWidget *spinbutton_mod_jour = lookup_widget(button, "spinbutton_mod_jour");
   GtkWidget *spinbutton_mod_mois = lookup_widget(button, "spinbutton_mod_mois");
   GtkWidget *spinbutton_mod_ans = lookup_widget(button, "spinbutton_mod_ans");
   GtkWidget *combobox_mod_type = lookup_widget(button, "combobox_mod_type");
   GtkWidget *combobox_mod_etat = lookup_widget(button, "combobox_mod_etat");
   GtkWidget *checkbutton_mod_reservable = lookup_widget(button, "checkbutton_mod_reservable");
   
   
   
   

    strcpy(nouv_equipment.ref, gtk_entry_get_text(GTK_ENTRY(entry_mod_ref)));
    strcpy(nouv_equipment.nom, gtk_entry_get_text(GTK_ENTRY(entry_mod_nom)));
    strcpy(nouv_equipment.centre, gtk_entry_get_text(GTK_ENTRY(entry_mod_centre)));
    strcpy(nouv_equipment.salle, gtk_entry_get_text(GTK_ENTRY(entry_mod_salle)));
    
    nouv_equipment.quantite_dspo = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_mod_quant));
    nouv_equipment.date_aqui.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_mod_jour));
    nouv_equipment.date_aqui.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_mod_mois));
    nouv_equipment.date_aqui.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_mod_ans));
    
    strcpy(nouv_equipment.type, gtk_combo_box_get_active_text(GTK_COMBO_BOX(combobox_mod_type)));
    strcpy(nouv_equipment.etat, gtk_combo_box_get_active_text(GTK_COMBO_BOX(combobox_mod_etat)));
    
    nouv_equipment.reservable = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(checkbutton_mod_reservable));
    

    GtkWidget *radiobutton_mod_compound = lookup_widget(GTK_WIDGET(button), "radiobutton_mod_compound");
    GtkWidget *radiobutton_mod_simple = lookup_widget(GTK_WIDGET(button), "radiobutton_mod_simple");
    
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radiobutton_mod_compound))) {
        nouv_equipment.compound = 1;
    } else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radiobutton_mod_simple))) {
        nouv_equipment.compound = 2;
    }

    

    g_print("Appel de modifier() avec ref_original=%s\n", ref_original);
    int result = modifier("equipements.txt", ref_original, nouv_equipment);
    if(result == 1){
	GtkWidget *dialog = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Équipement modifié avec succès!");
        
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);   
   
    GtkWidget *window_gestion = g_object_get_data(G_OBJECT(window_modif), "window_gestion");
    if (window_gestion != NULL) {
        GtkWidget *treeview = lookup_widget(window_gestion, "equipements");
        if (treeview != NULL) {
            rafraichir_treeview(treeview);
            g_print("✓ TreeView rafraîchi!\n");
        }
    }
    
    gtk_widget_destroy(window_modif);
    }else{
    
        GtkWidget *dialog = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur: Impossible de modifier l'équipement!");
        
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);    	
    
    }
    g_print("=== FIN Sauvegarde Modification ===\n");
    
    
}









void
on_treeview1_cursor_changed            (GtkTreeView     *treeview,
                                        gpointer         user_data)
{

}


void
on_treeview1_row_activated             (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{

}



void rafraichir_treeview(GtkWidget *treeview) {
    GtkListStore *store;
    GtkTreeIter iter;
    FILE *f;
    equipement e;
    int num = 0;
    
    g_print("=== Rafraîchissement TreeView ===\n");
    
    store = gtk_list_store_new(10,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING);
   
    

    f = fopen("equipements.txt", "r");
    if (f != NULL) {
        char ligne[512];
        g_print("fichier ouvert");
        
        while (fgets(ligne, sizeof(ligne), f) != NULL) {
            int nb_champs = sscanf(ligne, "%s %s %s %s %s {%d,%d,%d}, %d %d %s %d",
                                   e.ref, e.nom, e.etat, e.centre, e.salle,
                                   &e.date_aqui.jour, &e.date_aqui.mois, &e.date_aqui.annee,
                                   &e.compound, 
                                   &e.quantite_dspo, e.type, &e.reservable);
            
            
                
                char comp[50], date_str[20], quant_str[40], res_str[10];
                
                sprintf(date_str, "%d/%d/%d", e.date_aqui.jour, e.date_aqui.mois, e.date_aqui.annee);
                
                
				if (e.compound == 1) {  
    				strcpy(comp, "Compound");
				} else if (e.compound == 2) {
    				strcpy(comp, "Simple");
				}	 
                
                
                sprintf(quant_str, "%d", e.quantite_dspo);
                if(e.reservable == 1){
                strcpy(res_str, "oui");
                }else{
                strcpy(res_str, "non");
                }
                
                gtk_list_store_append(store, &iter);
                gtk_list_store_set(store, &iter,
                                   0, e.ref, 1, e.nom, 2, e.type,
                                   3, e.centre, 4, e.salle, 5, date_str,
                                   6, comp, 7, quant_str, 8, e.etat,
                                   9, res_str, -1);
                                   
				g_print("ligne lue dU fichier\n");
            	g_print("++++storage avec succes++++\n");
            	
            }
           
        }
        fclose(f);
    
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
    
    g_print("TreeView rafraîchi: %d lignes\n", num);
}





void rafraichir_treeview1(GtkWidget *treeview) {
    GtkListStore *store;
    GtkTreeIter iter;
    FILE *f;
    reservation r;
    int num = 0;
    
    g_print("=== Rafraîchissement TreeView ===\n");
    

    store = gtk_list_store_new(8,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING);
   
    

    f = fopen("res.txt", "r");
    if (f != NULL) {
        char ligne[512];
        g_print("fichier ouvert");
        
        while (fgets(ligne, sizeof(ligne), f) != NULL) {
		int nb_champs = sscanf(ligne, "%s %s {%d,%d,%d} %s %s %s %s %d",
                       r.cours, r.ref, 
                       &r.date_reservation.jour, &r.date_reservation.mois, &r.date_reservation.annee,
                       r.duree_reservation, r.centre, r.salle, 
                       r.confirmer_ref, &r.quantite_reservee);

		if (nb_champs >= 10) {
            
                
                char date_str[20], quant_str[40];
                
                sprintf(date_str, "%d/%d/%d", r.date_reservation.jour , r.date_reservation.mois , r.date_reservation.annee);
                             
                
                sprintf(quant_str, "%d", r.quantite_reservee);

                
                gtk_list_store_append(store, &iter);
                gtk_list_store_set(store, &iter,
                                   0, r.cours, 1, r.ref, 2, date_str ,
                                   3, r.duree_reservation, 4, r.centre, 5, r.salle,
                                   6, r.confirmer_ref, 7, quant_str, -1);
                                   
				g_print("ligne lue dU fichier\n");
            	g_print("++++storage avec succes++++\n");
            	
            }
           
        }
        fclose(f);
    
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
    
    g_print("TreeView rafraîchi: %d lignes\n", num);
}

}



void on_Gestion_show(GtkWidget *widget, gpointer user_data) {
	GtkWidget *total;
	GtkWidget *en_maintenance;
    GtkWidget *treeview1;
    GtkWidget *treeview2;
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    g_print("debut de gestion show");

    char tot[2], main[2];
	int totale, maint;
	statistics("equipements.txt", &totale, &maint);
	printf("Total = %d, en maintenance = %d\n", totale, maint);

    sprintf(tot, "%d", total);
    sprintf(main, "%d", maint);


    treeview1 = lookup_widget(widget, "equipements");
    treeview2 = lookup_widget(widget, "reservation");
    total = lookup_widget(GTK_WIDGET(widget),"total");
    en_maintenance = lookup_widget(GTK_WIDGET(widget),"en_maintenance");

    
    gtk_label_set_text(GTK_LABEL(total), tot);
    gtk_label_set_text(GTK_LABEL(en_maintenance), main);

    
    
    
    
    
    if (treeview1 == NULL) {
        g_print("ERREUR: TreeView equipement introuvable!\n");
        return;  
    }
    if (treeview2 == NULL) {
        g_print("ERREUR: TreeView reservation introuvable!\n");
        return;  
    }
    g_print("TreeView equipement/reservation trouvé: OK\n");
    
    



    if (gtk_tree_view_get_column(GTK_TREE_VIEW(treeview1), 0) == NULL) {
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Référence", 
                                                          renderer, "text", 0, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Nom", 
                                                          renderer, "text", 1, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("etat", 
                                                          renderer, "text", 2, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Centre", 
                                                          renderer, "text", 3, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Salle", 
                                                          renderer, "text", 4, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Date Acquisition", 
                                                          renderer, "text", 5, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Compound 1", 
                                                          renderer, "text", 6, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Quantité", 
                                                          renderer, "text", 7, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("type", 
                                                          renderer, "text", 8, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Réservable", 
                                                          renderer, "text", 9, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview1), column);
    }
     rafraichir_treeview(treeview1);
    if (gtk_tree_view_get_column(GTK_TREE_VIEW(treeview2), 0) == NULL) {
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Nom de cours", 
                                                          renderer, "text", 0, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview2), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("reference", 
                                                          renderer, "text", 1, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview2), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("date de reservation", 
                                                          renderer, "text", 2, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview2), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("duree", 
                                                          renderer, "text", 3, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview2), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Centre", 
                                                          renderer, "text", 4, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview2), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Salle", 
                                                          renderer, "text", 5, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview2), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Equipement reservee", 
                                                          renderer, "text", 6, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview2), column);
        
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Quantité reservee", 
                                                          renderer, "text", 7, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview2), column);
        

    }
    rafraichir_treeview1(treeview2);
     

  
}






void on_button_mod_annuler_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
	
    GtkWidget *entry_mod_ref;
    GtkWidget *entry_mod_nom;
    GtkWidget *entry_mod_centre;
    GtkWidget *entry_mod_salle;
    GtkWidget *spinbutton_mod_quant;
    GtkWidget *spinbutton_mod_jour;
    GtkWidget *spinbutton_mod_mois;
    GtkWidget *spinbutton_mod_ans;
    GtkWidget *combobox_mod_type;
    GtkWidget *combobox_mod_etat;
    GtkWidget *radiobutton_compound;
    GtkWidget *checkbutton_mod_reservable;


    entry_mod_ref = lookup_widget(GTK_WIDGET(button), "entry_mod_ref");
    entry_mod_nom = lookup_widget(GTK_WIDGET(button), "entry_mod_nom");
    entry_mod_centre = lookup_widget(GTK_WIDGET(button), "entry_mod_centre");
    entry_mod_salle = lookup_widget(GTK_WIDGET(button), "entry_mod_salle");
    spinbutton_mod_quant = lookup_widget(GTK_WIDGET(button), "spinbutton_mod_quant");
    spinbutton_mod_jour = lookup_widget(GTK_WIDGET(button), "spinbutton_mod_jour");
    spinbutton_mod_mois = lookup_widget(GTK_WIDGET(button), "spinbutton_mod_mois");
    spinbutton_mod_ans = lookup_widget(GTK_WIDGET(button), "spinbutton_mod_ans");
    combobox_mod_type = lookup_widget(GTK_WIDGET(button), "combobox_mod_type");
    combobox_mod_etat = lookup_widget(GTK_WIDGET(button), "combobox_mod_etat");
    radiobutton_compound = lookup_widget(GTK_WIDGET(button), "radiobutton_compound");
    checkbutton_mod_reservable = lookup_widget(GTK_WIDGET(button), "checkbutton_mod_reservable");


    gtk_entry_set_text(GTK_ENTRY(entry_mod_ref), "");
    gtk_entry_set_text(GTK_ENTRY(entry_mod_nom), "");
    gtk_entry_set_text(GTK_ENTRY(entry_mod_centre), "");
    gtk_entry_set_text(GTK_ENTRY(entry_mod_salle), "");


    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_mod_quant), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_mod_jour), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_mod_mois), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_mod_ans), 1);


    gtk_combo_box_set_active(GTK_COMBO_BOX(combobox_mod_type), 0);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combobox_mod_etat), 0);


    gtk_toggle_button_set_active(GTK_RADIO_BUTTON(radiobutton_compound), TRUE);


    gtk_toggle_button_set_active(GTK_CHECK_BUTTON(checkbutton_mod_reservable), FALSE);


    type_equipement = 1;
    is_reservable = 0;

    printf("DEBUG: Modification form reset successfully\n");

}





void on_button_supprimer_clicked(GtkButton *button, gpointer user_data)
{
    GtkWidget *treeview;
    GtkWidget *window_gestion;
    GtkTreeSelection *selection;
    GtkTreeModel *model;
    GtkTreeIter iter;
    char *ref = NULL;
    
    g_print("=== Début Suppression ===\n");
    

    window_gestion = gtk_widget_get_toplevel(GTK_WIDGET(button));
    

    treeview = lookup_widget(window_gestion, "equipements");
    if (treeview == NULL) {
        g_print("ERREUR: TreeView introuvable\n");
        return;
    }
    

    selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {

        gtk_tree_model_get(model, &iter, 0, &ref, -1);
        
        if (ref == NULL) {
            g_print("ERREUR: Référence NULL!\n");
            return;
        }
        
        g_print("Référence à supprimer: %s\n", ref);
        
        // Show confirmation dialog
        GtkWidget *dialog = gtk_message_dialog_new(
            GTK_WINDOW(window_gestion),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_QUESTION,
            GTK_BUTTONS_YES_NO,
            "Voulez-vous vraiment supprimer l'équipement '%s'?", ref);
        
        int response = gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        
        if (response == GTK_RESPONSE_YES) {

            int result = supprimer("equipements.txt", ref);
            
            if (result == 1) {

                g_print(" Équipement supprimé avec succès\n");
                

                GtkWidget *success_dialog = gtk_message_dialog_new(
                    GTK_WINDOW(window_gestion),
                    GTK_DIALOG_MODAL,
                    GTK_MESSAGE_INFO,
                    GTK_BUTTONS_OK,
                    "Équipement supprimé avec succès!");
                
                gtk_dialog_run(GTK_DIALOG(success_dialog));
                gtk_widget_destroy(success_dialog);
                

                rafraichir_treeview(treeview);
                g_print("✓ TreeView rafraîchi!\n");
                
            } else {

                g_print(" Échec de la suppression\n");
                
                GtkWidget *error_dialog = gtk_message_dialog_new(
                    GTK_WINDOW(window_gestion),
                    GTK_DIALOG_MODAL,
                    GTK_MESSAGE_ERROR,
                    GTK_BUTTONS_OK,
                    "Erreur: Équipement '%s' introuvable!", ref);
                
                gtk_dialog_run(GTK_DIALOG(error_dialog));
                gtk_widget_destroy(error_dialog);
            }
        } else {
            g_print("Suppression annulée par l'utilisateur\n");
        }
        

        g_free(ref);
        
    } else {

        g_print("Aucun équipement sélectionné!\n");
        
        GtkWidget *warning_dialog = gtk_message_dialog_new(
            GTK_WINDOW(window_gestion),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Veuillez sélectionner un équipement à supprimer!");
        
        gtk_dialog_run(GTK_DIALOG(warning_dialog));
        gtk_widget_destroy(warning_dialog);
    }
    
    g_print("=== Fin Suppression ===\n");
}




void afficher_resultats_recherche(GtkWidget *treeview, equipement results[], int count)
{
    GtkListStore *store;
    GtkTreeIter iter;
    int i;
    
    g_print("=== Affichage de %d résultats ===\n", count);
    

    store = gtk_list_store_new(10,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING);
    

    for (i = 0; i < count; i++) {
        equipement e = results[i];
        
        char date_str[20], comp[50], quant_str[40], res_str[10];
        
        sprintf(date_str, "%d/%d/%d", e.date_aqui.jour, e.date_aqui.mois, e.date_aqui.annee);
        
        if (type_equipement == 1) {
            strcpy(comp, "Compound");
        } else if (type_equipement == 2) {
            strcpy(comp, "Simple");
        }
        
        sprintf(quant_str, "%d", e.quantite_dspo);
        strcpy(res_str, e.reservable == 1 ? "oui" : "non");
        
        gtk_list_store_append(store, &iter);

        gtk_list_store_set(store, &iter,
                           0, e.ref,
                           1, e.nom,
                           2, e.type,             
                           3, e.centre,
                           4, e.salle,
                           5, date_str,
                           6, comp,
                           7, quant_str,
                           8, e.etat,              
                           9, res_str,
                           -1);
    }
    
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
}


void on_button_recherche_clicked(GtkButton *button, gpointer user_data)
{

    GtkWidget *window_gestion;
    GtkWidget *treeview;
    GtkWidget *entry_search;
    GtkWidget *filter_type;
    GtkWidget *combo_etat;
    GtkWidget *checkbutton_reservable;
    
    char search_prefix[100] = "";
    char type_filter[100] = "";
    char etat_filter[100] = "";
    int reservable_only = 0;
    
    equipement results[100];
    int result_count = 0;
    
    g_print("=== Début Recherche ===\n");
    

    window_gestion = gtk_widget_get_toplevel(GTK_WIDGET(button));
    

    treeview = lookup_widget(window_gestion, "equipements");
    entry_search = lookup_widget(window_gestion, "entry1");
    filter_type = lookup_widget(window_gestion, "filter_type");
    combo_etat = lookup_widget(window_gestion, "combo_etat");
    checkbutton_reservable = lookup_widget(window_gestion, "checkbutton_");
    
    if (treeview == NULL) {
        g_print("ERREUR: TreeView introuvable\n");
        return;
    }
    

    g_print("--- Collecte des paramètres de recherche ---\n");
    

    const char *search_text = gtk_entry_get_text(GTK_ENTRY(entry_search));
    if (search_text != NULL && strlen(search_text) > 0) {
        strcpy(search_prefix, search_text);
        g_print("✓ Recherche par nom: '%s'\n", search_prefix);
    }
    

    int type_active = gtk_combo_box_get_active(GTK_COMBO_BOX(filter_type));
    if (type_active > 0) {  // 0 is "Type" placeholder
        char *type_text = gtk_combo_box_get_active_text(GTK_COMBO_BOX(filter_type));
        if (type_text != NULL) {
            strcpy(type_filter, type_text);
            g_print("✓ Filtre Type: '%s'\n", type_filter);
            g_free(type_text);
        }
    }
    

    int etat_active = gtk_combo_box_get_active(GTK_COMBO_BOX(combo_etat));
    if (etat_active > 0) {  // 0 is "Etat" placeholder
        char *etat_text = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_etat));
        if (etat_text != NULL) {
            strcpy(etat_filter, etat_text);
            g_print("✓ Filtre Etat: '%s'\n", etat_filter);
            g_free(etat_text);
        }
    }
    

    reservable_only = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(checkbutton_reservable));

    

    
    char *etat_ptr = (strlen(etat_filter) > 0) ? etat_filter : NULL;
    char *type_ptr = (strlen(type_filter) > 0) ? type_filter : NULL;
    char *prefix_ptr = (strlen(search_prefix) > 0) ? search_prefix : NULL;
     

    result_count = recherche("equipements.txt", etat_ptr, type_ptr, prefix_ptr, 
                             reservable_only, results);
    
    g_print("\n✓ Résultats recherche: %d équipements trouvés\n", result_count);
    

    if (result_count > 0) {
        afficher_resultats_recherche(treeview, results, result_count);
        g_print("✓ %d résultats affichés dans le TreeView\n\n", result_count);
    } else {
        GtkWidget *dialog = gtk_message_dialog_new(
            GTK_WINDOW(window_gestion),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Aucun équipement ne correspond à vos critères!");
        
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
    
    g_print("=== Fin Recherche ===\n\n");
}





void on_button_refresh_clicked              (GtkButton       *button,
                                        gpointer         user_data)

{
    GtkWidget *window_gestion;
    GtkWidget *treeview;
    
    g_print("=== Rafraîchissement TreeView ===\n");
    
    window_gestion = gtk_widget_get_toplevel(GTK_WIDGET(button));
    treeview = lookup_widget(window_gestion, "equipements");
    
    if (treeview != NULL) {
        rafraichir_treeview(treeview);
        g_print("✓ TreeView rafraîchi avec succès\n");
    } else {
        g_print("ERREUR: TreeView introuvable\n");
    }
    
    g_print("=== Fin Rafraîchissement ===\n\n");
}



void
on_button_annuler_recherche_clicked    (GtkButton       *button,
                                        gpointer         user_data)
{
	 GtkWidget *window_gestion;
    GtkWidget *treeview;
    GtkWidget *entry_search;
    GtkWidget *filter_type;
    GtkWidget *combo_etat;
    GtkWidget *checkbutton_reservable;
    
    g_print("=== Réinitialisation Recherche ===\n");
    

    window_gestion = gtk_widget_get_toplevel(GTK_WIDGET(button));
    

    treeview = lookup_widget(window_gestion, "equipements");
    entry_search = lookup_widget(window_gestion, "entry1");
    filter_type = lookup_widget(window_gestion, "filter_type");
    combo_etat = lookup_widget(window_gestion, "combo_etat");
    checkbutton_reservable = lookup_widget(window_gestion, "checkbutton_");
    
    if (treeview == NULL) {
        g_print("ERREUR: TreeView introuvable\n");
        return;
    }
    

    gtk_entry_set_text(GTK_ENTRY(entry_search), "");
    g_print("✓ Champ de recherche effacé\n");
    

    gtk_combo_box_set_active(GTK_COMBO_BOX(filter_type), 0);      
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_etat), 0);       
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(checkbutton_reservable), FALSE);
    
    g_print("✓ Tous les filtres réinitialisés\n");
    

    rafraichir_treeview(treeview);
    
    g_print("✓ Affichage de tous les équipements\n");
    g_print("=== Fin Réinitialisation ===\n\n");
}


void
on_button_reservation_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
	GtkWidget *window_reservation;
	window_reservation = gtk_widget_get_toplevel(button);
	g_print("going to window reservation");
    window_reservation = create_reservation_();
    gtk_widget_show(window_reservation);
    g_object_set_data(G_OBJECT(window_reservation), "window_reservation", window_reservation);
    gtk_widget_show(window_reservation);

}





void
on_reservation__show                   (GtkWidget       *widget,
                                        gpointer         user_data)
{
	GtkWidget *treeview;
	
	GtkCellRenderer *renderer;
	GtkTreeViewColumn *column;
	g_print("showing the available equipements now");
	treeview = lookup_widget(widget, "treeview_res");
	if(treeview == NULL){
		g_print("No treeview found");
	}else{
	g_print("Treeview is here :)))");	
	}
	if (gtk_tree_view_get_column(GTK_TREE_VIEW(treeview), 0) == NULL) {
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Référence", 
                                                          renderer, "text", 0, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Nom", 
                                                          renderer, "text", 1, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("etat", 
                                                          renderer, "text", 2, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Centre", 
                                                          renderer, "text", 3, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Salle", 
                                                          renderer, "text", 4, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Date Acquisition", 
                                                          renderer, "text", 5, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Compound 1", 
                                                          renderer, "text", 6, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Quantité", 
                                                          renderer, "text", 7, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("type", 
                                                          renderer, "text", 8, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
        
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Réservable", 
                                                          renderer, "text", 9, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
    }
    
    equipement results[100];
    int count;
    count = recherche("equipements.txt", NULL, NULL, NULL,1, results);
    g_print("I ll display the reservable equipements now\n\n");
    if (count > 0) {
        afficher_resultats_recherche(treeview, results, count);
        g_print(" %d résultats affichés dans le TreeView\n\n", count);
    }else{
    g_print("problem in loop around 1137");
    }
}


void on_button_res_sauvegarder_clicked(GtkButton *button, gpointer user_data)
{

}



void
on_button_res_annuler_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
	    GtkWidget *entry_res_cours;
    GtkWidget *entry_res_centre;
    GtkWidget *entry_res_salle;
    GtkWidget *entry_res_ref;

    GtkWidget *entry_confirmer_ref;      
    GtkWidget *spinbutton_confirmer_quant;
    GtkWidget *spinbutton_res_jour;
    GtkWidget *spinbutton_res_mois;
    GtkWidget *spinbutton_res_ans;
    GtkWidget *affiche;
    GtkWidget *combobox_res_duree;
    

    GtkWidget *window_reservation = gtk_widget_get_toplevel(GTK_WIDGET(button));
    

    
    g_print("Finding widgets...\n");
    

    affiche = lookup_widget(GTK_WIDGET(button), "affiche");
    entry_res_cours = lookup_widget(GTK_WIDGET(button), "entry_res_cours");

    entry_res_ref = lookup_widget(GTK_WIDGET(button), "entry_res_ref");
    entry_res_centre = lookup_widget(GTK_WIDGET(button), "entry_res_centre");
    entry_res_salle = lookup_widget(GTK_WIDGET(button), "entry_res_salle");
    entry_confirmer_ref = lookup_widget(GTK_WIDGET(button), "confirmer_ref");  
    spinbutton_confirmer_quant = lookup_widget(GTK_WIDGET(button),"confirmer_quant");  
    spinbutton_res_jour = lookup_widget(GTK_WIDGET(button), "spinbutton_res_jour");
    spinbutton_res_mois = lookup_widget(GTK_WIDGET(button), "spinbutton_res_mois");
    spinbutton_res_ans = lookup_widget(GTK_WIDGET(button), "spinbutton_res_ans");
    combobox_res_duree = lookup_widget(GTK_WIDGET(button), "combobox_res_duree");
	
	    gtk_entry_set_text(GTK_ENTRY(entry_res_cours), "");    
    gtk_entry_set_text(GTK_ENTRY(entry_res_ref), "");
    gtk_entry_set_text(GTK_ENTRY(entry_res_centre), "");
    gtk_entry_set_text(GTK_ENTRY(entry_res_centre), "");
    gtk_entry_set_text(GTK_ENTRY(entry_res_salle), "");
    gtk_entry_set_text(GTK_ENTRY(entry_confirmer_ref), "");	
    
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_confirmer_quant), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_res_jour), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_res_mois), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton_res_ans), 1);

	    
	gtk_combo_box_set_active(GTK_COMBO_BOX(combobox_res_duree), 0);
	gtk_label_set_text(GTK_LABEL(affiche), "contenue renitialise");
	g_print("reset done seccussfully");
	GtkWidget *dialog = gtk_message_dialog_new(
    GTK_WINDOW(window_reservation),
     GTK_DIALOG_MODAL,
     GTK_MESSAGE_INFO,
     GTK_BUTTONS_OK,
     "page reinitialise!");
				        
	 gtk_dialog_run(GTK_DIALOG(dialog));
	 gtk_widget_destroy(dialog);
			
	
}


void
on_button_res_comf_ref_clicked         (GtkButton       *button,
                                        gpointer         user_data)
{

	    // Declare widgets
    GtkWidget *entry_res_cours;
    GtkWidget *entry_res_centre;
    GtkWidget *entry_res_salle;
    GtkWidget *entry_res_ref;

    GtkWidget *entry_confirmer_ref;      
    GtkWidget *spinbutton_confirmer_quant; 
    GtkWidget *spinbutton_res_jour;
    GtkWidget *spinbutton_res_mois;
    GtkWidget *spinbutton_res_ans;
    GtkWidget *affiche;
    GtkWidget *combobox_res_duree;
    

    GtkWidget *window_reservation = gtk_widget_get_toplevel(GTK_WIDGET(button));
    GtkWidget *window_gestion = gtk_widget_get_toplevel(GTK_WIDGET(button));
    

    char cours[60] = "";
    char centre[60] = "";
    char salle[60] = "";
    char nom[60] = "";
    char ref[60] = "";
    char ref_confirm[60] = "";
    char duree[20] = "";
    int jour, mois, ans, quant;
    reservation r;
    equipement result;
    int count, n;
    
    g_print("Finding widgets...\n");
    

    affiche = lookup_widget(GTK_WIDGET(button), "affiche");
    entry_res_cours = lookup_widget(GTK_WIDGET(button), "entry_res_cours");

    entry_res_ref = lookup_widget(GTK_WIDGET(button), "entry_res_ref");
    entry_res_centre = lookup_widget(GTK_WIDGET(button), "entry_res_centre");
    entry_res_salle = lookup_widget(GTK_WIDGET(button), "entry_res_salle");
    entry_confirmer_ref = lookup_widget(GTK_WIDGET(button), "confirmer_ref"); 
    spinbutton_confirmer_quant = lookup_widget(GTK_WIDGET(button), "confirmer_quant");  
    spinbutton_res_jour = lookup_widget(GTK_WIDGET(button), "spinbutton_res_jour");
    spinbutton_res_mois = lookup_widget(GTK_WIDGET(button), "spinbutton_res_mois");
    spinbutton_res_ans = lookup_widget(GTK_WIDGET(button), "spinbutton_res_ans");
    combobox_res_duree = lookup_widget(GTK_WIDGET(button), "combobox_res_duree");
    

    strcpy(ref, gtk_entry_get_text(GTK_ENTRY(entry_res_ref)));

    strcpy(cours, gtk_entry_get_text(GTK_ENTRY(entry_res_cours)));
    strcpy(centre, gtk_entry_get_text(GTK_ENTRY(entry_res_centre)));
    strcpy(salle, gtk_entry_get_text(GTK_ENTRY(entry_res_salle)));
    strcpy(ref_confirm, gtk_entry_get_text(GTK_ENTRY(entry_confirmer_ref)));  
    

    quant = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_confirmer_quant));
    jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_res_jour));
    mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_res_mois));
    ans = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_res_ans));
    

    char *duree_temp = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combobox_res_duree));
    if (duree_temp != NULL) {
        strcpy(duree, duree_temp);
        g_free(duree_temp);
    }
    
    g_print("Validation de l'équipement ref='%s'...\n", ref_confirm);
    

    count = valide("equipements.txt", &result, ref_confirm);
    g_print("%d",count);
    
    if (count == 1) {
        g_print("✓ Équipement trouvé\n");
        
        if (quant <= result.quantite_dspo) {

            strcpy(r.confirmer_ref, ref_confirm);
            r.quantite_reservee = quant;
            strcpy(r.cours, cours);

            strcpy(r.ref, ref);
            strcpy(r.salle, salle);
            strcpy(r.centre, centre);
            strcpy(r.duree_reservation, duree);
            r.date_reservation.jour = jour;
            r.date_reservation.mois = mois;
            r.date_reservation.annee = ans;
            

            n = reservee("res.txt", r, &result.quantite_dspo);
            
            if (n == 1) {
                gtk_label_set_text(GTK_LABEL(affiche), " Réservation confirmée");
                result.quantite_dspo -= quant;
                g_print("la quantite rester est '%d'", result.quantite_dspo);
                
                GtkWidget *dialog = gtk_message_dialog_new(
                    GTK_WINDOW(window_reservation),
                    GTK_DIALOG_MODAL,
                    GTK_MESSAGE_INFO,
                    GTK_BUTTONS_OK,
                    "Réservation validée!");
                
                gtk_dialog_run(GTK_DIALOG(dialog));
                gtk_widget_destroy(dialog);
                
                GtkWidget *treeview = lookup_widget(window_gestion, "reservation");
                if (treeview != NULL) {
                    rafraichir_treeview1(treeview);
                    
                }
            }
        } else {
            gtk_label_set_text(GTK_LABEL(affiche), "Quantité indisponible");
        }
    } else {
        gtk_label_set_text(GTK_LABEL(affiche), "Équipement non trouvé");
    }
    
    g_print("=== RESERVATION COMPLETE ===\n");
	
}


void
on_refresh_clicked                     (GtkButton       *button,
                                        gpointer         user_data)
{
	GtkWidget *window_gestion;
    GtkWidget *treeview;
    
    g_print("=== Rafraîchissement TreeView ===\n");
    
    window_gestion = gtk_widget_get_toplevel(GTK_WIDGET(button));
    treeview = lookup_widget(window_gestion, "reservation");
    
    if (treeview != NULL) {
        rafraichir_treeview1(treeview);
        g_print("✓ TreeView rafraîchi avec succès\n");
    } else {
        g_print("ERREUR: TreeView introuvable\n");
    }
    
    g_print("=== Fin Rafraîchissement ===\n\n");
}











void on_gest_clicked(GtkButton *button, gpointer user_data)
{
    GtkWidget *window_ajout;
    window_ajout = gtk_widget_get_toplevel(GTK_WIDGET(button));
    gtk_widget_destroy(window_ajout);

}



void
on_gest_mod_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *window_modif;
    window_modif = gtk_widget_get_toplevel(GTK_WIDGET(button));
    gtk_widget_destroy(window_modif);
}


void
on_gest_res_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *window_reservation;


    window_reservation = gtk_widget_get_toplevel(GTK_WIDGET(button));
    gtk_widget_destroy(window_reservation);
}

