#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>

void wifi_panel(GtkButton *wifi);
void windows_management(GtkButton *app_launcher);
void panel_activate(GtkApplication *panel,gpointer *user_data);



int main (int narg , char *carg[]){
	GtkApplication *panel;
	
	panel=gtk_application_new("KurisSWAY.c",G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(panel,"activate",G_CALLBACK(panel_acivate),NULL);
	int stat=g_application(G_APPLICATION(panel),narg,carg);
	g_object_unref(panel);
	return stat;
}
