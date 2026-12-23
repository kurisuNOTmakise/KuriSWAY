#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <stdio.h>
#include <stdlib.h>


#define BATTERY 20
#define BUFF 100

void activate_panel(GtkApplication *battery_percentage,gpointer user_data){
	
	GtkWidget *battery_menu=gtk_application_window_new(battery_percentage);
	
	gtk_window_set_default_size(GTK_WINDOW(battery_menu),350,250);
	
	GtkWindow *battery_window=GTK_WINDOW(battery_menu);

	gtk_layer_init_for_window(battery_window);
	gtk_layer_set_layer(battery_window,GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_auto_exclusive_zone_enable(battery_window);

	FILE *fd=fopen("/sys/class/power_supply/BAT0/capacity","r");
		
	if(fd==NULL) return;
	
	char percentage[BATTERY];
	
	if(fgets(percentage,sizeof(percentage),fd)==NULL){
		fprintf(stderr,"can't access the file data");
		fclose(fd);
	}

	fclose(fd);
	char label_text[100];
	
	sprintf(label_text,"Battery = %s %%",percentage);

	GtkWidget *label=gtk_label_new(label_text);
	
	gtk_window_set_child(GTK_WINDOW(battery_window),label);
	gtk_window_present(GTK_WINDOW(battery_window));
}

int main (int narg,char *carg[]){
	GtkApplication *menu;
	menu=gtk_application_new("kurisway.c",G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(menu,"activate",G_CALLBACK(activate_panel),NULL);
	int status=g_application_run(G_APPLICATION(menu),narg,carg);
	g_object_unref(menu);
	return status;
}
