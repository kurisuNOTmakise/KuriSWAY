#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


#define BATTERY 20
#define BUFF 100

static gboolean battery_update(gpointer user_data){
	GtkLabel *battery_label=GTK_LABEL(user_data);

	//battery level
	FILE *fd_battery=fopen("/sys/class/power_supply/BAT0/capacity","r");
	
	if(fd_battery==NULL){
		perror("fopen(fd_battery)");
		return FALSE;
	}
		
	//using malloc so that the programm can free space and open another instance	
	char *percentage=(char *)malloc(BATTERY*sizeof(percentage));
	if(percentage==NULL){
		perror("malloc(percentage)");
		return FALSE;
	}
        
        if(fgets(percentage,sizeof(percentage),fd_battery)==NULL){
                fprintf(stderr,"can't access the file data");
                fclose(fd_battery);
        }

        fclose(fd_battery);

        char *label_text=(char *)malloc(BUFF*sizeof(label_text));
        if(label_text==NULL){
                perror("malloc(percentage)");
                return FALSE;
        }
        
        snprintf(label_text,sizeof(label_text),"Battery = %s %%",percentage);
	
	gtk_label_set_text(battery_label,label_text);
	
	free(percentage);
	free(label_text);
	
	return G_SOURCE_CONTINUE;
}
			
			
void activate_panel(GtkApplication *battery_percentage,gpointer user_data){
		
	GtkWidget *battery_menu=gtk_application_window_new(battery_percentage);
	
	//gtk_window_set_default_size(GTK_WINDOW(battery_menu),350,250);
	
	GtkWindow *battery_window=GTK_WINDOW(battery_menu);

	gtk_layer_init_for_window(battery_window);
	gtk_layer_set_layer(battery_window,GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_auto_exclusive_zone_enable(battery_window);
	gtk_layer_set_anchor(battery_window,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
	gtk_layer_set_anchor(battery_window,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);	
	
	GtkWidget *battery_label=gtk_label_new("");
        gtk_widget_add_css_class(battery_label,"battery label");

        battery_update(battery_label);

        g_timeout_add_seconds(1,battery_update,battery_label);	

	gtk_window_set_child(GTK_WINDOW(battery_window),battery_label);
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
