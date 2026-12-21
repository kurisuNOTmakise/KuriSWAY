#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>

void activate_wifi_button(GtkButton *wifi_activation);
void airplane_button(GtkButton *airplane_button);
void wifi_list_name(GtkWidget *list);


void activate_panel(GtkApplication *wifi_panel,gpointer *user_data){
	GtkWidget *wifi_widget=gtk_application_window_new(GTK_APPLICATION(wifi_panel));
}

int main(int narg , char *carg[]){
	GtkApplication *widget;
	
	widget=gtk_application_new("KuriSWAY.c",G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(widget,"activate",G_CALLBACK(activate_panel),NULL);
	int status=g_application_run(G_APPLICATION(widget),narg,carg);
	g_object_unref(widget);
	return stat;
}
