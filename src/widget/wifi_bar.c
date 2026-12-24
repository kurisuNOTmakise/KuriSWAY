#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define NUM_LIST 20
#define BUFF 1000

typedef struct{
	GtkApplication *wifi_panel;
	GtkWidget *wifi_widget;
}wifi_part;

void airplane_button(GtkButton *airplane_button);

//this function is just for trial xD 
void activate_wifi(GtkButton *wifi_connected,gpointer user_data){
	(void)wifi_connected;
	const char *id=(const char *)user_data;
	g_print("Connect clicked for :%s\n",id ?id : "(unknown)");

	GError *error=NULL;
	char *argv[] = { "kitty", NULL };
        if (!g_spawn_async(NULL, argv, NULL, G_SPAWN_SEARCH_PATH, NULL, NULL, NULL, &error)) {
                g_printerr("g_spawn_async failed: %s\n", error->message);
                g_error_free(error);
        }
}		

static void destroy_wifi_part(GtkApplication *App,gpointer user_data){
	(void)App;
	wifi_part *wifi_info=(wifi_part *)user_data;
	wifi_info->wifi_widget=NULL;
}
	
static gboolean _test_switch(GObject *object ,GParamSpec *pspec,gpointer user_data){
	GtkSwitch *switch_button=GTK_SWITCH(object);
	wifi_part *wifi_info=(wifi_part *)user_data;
	gboolean is_active = gtk_switch_get_active(switch_button);

	if(is_active){
		if(wifi_info->wifi_widget==NULL){
			wifi_info->wifi_widget=gtk_application_window_new(wifi_info->wifi_panel);
			gtk_window_set_default_size(GTK_WINDOW(wifi_info->wifi_widget),350,250);
				
			//the main box that contains every option		
	
			GtkWidget *rows_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,6);

			char line[BUFF];
			int count=0;
			
			FILE *fd_list=fopen("/usr/share/kurisway/wifi_list","r");
			
			if(fd_list==NULL){
				perror("opening wifi_list");
				exit(-1);
			}
			while(count <NUM_LIST && fgets(line,sizeof(line),fd_list)!=NULL){	
				line[strcspn(line,"\r\n")]='\0';
				if(line[0]=='\0') continue;
				//using g_strdup to copy strings to line from a char *
				char *id=g_strdup(line);

				GtkWidget *row=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,12);
				GtkWidget *label=gtk_label_new(id);
				GtkWidget *btn=gtk_button_new_with_label("connect");

				gtk_widget_set_hexpand(label,TRUE);
				gtk_label_set_xalign(GTK_LABEL(label),0.0f);
				
				g_signal_connect(btn,"clicked",G_CALLBACK(activate_wifi),id);
				g_object_set_data_full(G_OBJECT(btn),"id",id,g_free);

				gtk_box_append(GTK_BOX(row),label);
				gtk_box_append(GTK_BOX(row),btn);
				gtk_box_append(GTK_BOX(rows_box),row);
					
				count++;
				
			}
				
	
			fclose(fd_list);
	
			g_signal_connect(wifi_info->wifi_widget,"destroy",G_CALLBACK(destroy_wifi_part),wifi_info);
			gtk_window_set_child(GTK_WINDOW(wifi_info->wifi_widget), rows_box);
        		gtk_window_present(GTK_WINDOW(wifi_info->wifi_widget));
		}
	}

	else{
		if(wifi_info->wifi_widget!=NULL){
			gtk_window_destroy(GTK_WINDOW(wifi_info->wifi_widget));
			wifi_info->wifi_widget=NULL;
		}
	}
	return FALSE;
}

void activate_panel(GtkApplication *wifi_panel,gpointer user_data){
	wifi_part *wifi_info=(wifi_part *)user_data;
	wifi_info->wifi_panel=wifi_panel;

	GtkWidget *wifi_widget=gtk_application_window_new(wifi_panel);

	gtk_window_set_default_size(GTK_WINDOW(wifi_widget),100,80);	
	GtkWindow *wifi_window=GTK_WINDOW(wifi_widget);
	
	//Creating essential layer for the panel

	gtk_layer_init_for_window(wifi_window);
	gtk_layer_set_layer(wifi_window,GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_auto_exclusive_zone_enable(wifi_window);
	
	//Creating anchor on top right cuz the panel will be there
	gtk_layer_set_anchor(wifi_window,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
	gtk_layer_set_anchor(wifi_window,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
	//gtk_layer_set_anchor(wifi_window,GTK_LAYER_SHELL_EDGE_LEFT,TRUE);	
	
	//text label
	GtkWidget *text_label=gtk_label_new("WIFI");
	
	//Switch button 
	GtkWidget *sw=gtk_switch_new();
	gtk_widget_set_halign(sw,GTK_ALIGN_CENTER);
	gtk_widget_set_valign(sw,GTK_ALIGN_CENTER);

	gtk_switch_set_active(GTK_SWITCH(sw),TRUE);
	
	//g_signal is used to call function to gtk
	g_signal_connect(sw,"state-set",G_CALLBACK(_test_switch),wifi_info);
	
	//creating the box
	GtkWidget *box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,8);
	gtk_box_set_homogeneous(GTK_BOX(box),TRUE);

	//appending a the text label and the switch button to the panel

	gtk_box_append(GTK_BOX(box),text_label);
	gtk_box_append(GTK_BOX(box),sw);
	
	gtk_window_set_child(GTK_WINDOW(wifi_widget),box);	
	gtk_window_present(GTK_WINDOW(wifi_widget));
}

int main(int narg , char *carg[]){
	wifi_part wifi_info={NULL,NULL};

	GtkApplication *widget;	
	widget=gtk_application_new("KuriSWAY.c",G_APPLICATION_DEFAULT_FLAGS);

	g_signal_connect(widget,"activate",G_CALLBACK(activate_panel),&wifi_info);

	int status=g_application_run(G_APPLICATION(widget),narg,carg);
	g_object_unref(widget);
	return status;
}
