#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>

void wifi_panel(GtkButton *wifi);
void windows_management(GtkButton *app_launcher);

void panel_activate(GtkApplication *panel,gpointer user_data){
	GtkWidget *panel_application=gtk_application_window_new(panel);
	GtkWindow *panel_win=GTK_WINDOW(panel_application);
	
	//creating the layer shell	
	gtk_layer_init_for_window(panel_win);
	gtk_layer_set_layer(panel_win,GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_auto_exclusive_zone_enable(panel_win);
	gtk_layer_set_anchor(panel_win,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
	gtk_layer_set_anchor(panel_win,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
	//gtk_layer_set_anchor(panel_win,GTK_LAYER_SHELL_EDGE_LEFT,TRUE);
	
	//Main Box
	GtkWidget *main_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,10);
	
	//Wifi Button
	GtkWidget *wifi_button=gtk_button_new();
	
	gtk_widget_set_size_request(wifi_button,8,3);
	
	GtkWidget *icon=gtk_image_new_from_file("../icon/wifi.png");
	gtk_image_set_pixel_size(GTK_IMAGE(icon),18);

        gtk_button_set_child(GTK_BUTTON(wifi_button),icon);
	gtk_box_append(GTK_BOX(main_box),wifi_button);
	gtk_window_set_child(panel_win,main_box);

	gtk_window_present(panel_win);

}

int main (int narg , char *carg[]){
	GtkApplication *panel;
	
	panel=gtk_application_new("KurisSWAY.c",G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(panel,"activate",G_CALLBACK(panel_activate),NULL);
	int stat=g_application_run(G_APPLICATION(panel),narg,carg);
	g_object_unref(panel);
	return stat;
}
