#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>

typedef struct{
	GtkApplication *main_panel;
	GtkWidget *widget;
}next_window;

static void wifi_menu(GtkButton *wifi_activation,gpointer user_data);

static void closing_panel_menu(GtkWidget *menu,gpointer user_data){
	(void)menu;
	next_window *panel_menu=(next_window *)user_data;
	panel_menu->widget=NULL;
}

static void Panel_menu(GtkButton *click,gpointer user_data){
	(void)click;
	next_window *panel_window=(next_window *)user_data;
	
	if(panel_window->widget != NULL){
		gtk_window_destroy(GTK_WINDOW(panel_window->widget));
		return;
	}

	GtkWidget *second=gtk_application_window_new(panel_window->main_panel);
	panel_window->widget=second;
	gtk_window_set_default_size(GTK_WINDOW(panel_window->widget),350,250);
	
	g_signal_connect(second,"destroy",G_CALLBACK(closing_panel_menu),panel_window);	

	GtkWindow *second_win=GTK_WINDOW(panel_window->widget);

	gtk_layer_init_for_window(second_win);
	gtk_layer_set_layer(second_win,GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_auto_exclusive_zone_enable(second_win);
	gtk_layer_set_anchor(second_win,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
        gtk_layer_set_anchor(second_win,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
	
	GtkWidget *main_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,10);
	GtkWidget *left_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,20);
	GtkWidget *right_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,20);

	//left box menu

	//WIFI

	/*I will not add the connect button*/

	GtkWidget *wifi_box_menu=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,10);
	GtkWidget *wifi_button=gtk_button_new();
	gtk_widget_set_size_request(wifi_button,2,1);
	GtkWidget *wifi_icon=gtk_image_new_from_file("../icon/wifi.png");
	gtk_image_set_pixel_size(GTK_IMAGE(wifi_icon),18);
	
	gtk_button_set_child(GTK_BUTTON(wifi_button),wifi_icon);
	gtk_box_append(GTK_BOX(left_box),wifi_button);
	
	gtk_box_append(GTK_BOX(main_box),left_box);
	gtk_box_append(GTK_BOX(main_box),right_box);

	gtk_window_set_child(GTK_WINDOW(panel_window->widget),main_box);
	gtk_window_present(GTK_WINDOW(panel_window->widget));

}	
	
		
void panel_activate(GtkApplication *panel,gpointer user_data){

	next_window *second_win=(next_window *)user_data;
	second_win->main_panel=panel;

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
	
	//Wifi 
	GtkWidget *wifi_button=gtk_button_new();
	
	gtk_widget_set_size_request(wifi_button,2,1);
	
	GtkWidget *wifi_icon=gtk_image_new_from_file("../icon/wifi.png");
	gtk_image_set_pixel_size(GTK_IMAGE(wifi_icon),10);

        gtk_button_set_child(GTK_BUTTON(wifi_button),wifi_icon);
	gtk_box_append(GTK_BOX(main_box),wifi_button);
	
	//Bluetooth
	GtkWidget *bluetooth_button=gtk_button_new();

        gtk_widget_set_size_request(bluetooth_button,2,1);

        GtkWidget *bluetooth_icon=gtk_image_new_from_file("../icon/bluetooth.png");
        gtk_image_set_pixel_size(GTK_IMAGE(bluetooth_icon),10);

        gtk_button_set_child(GTK_BUTTON(bluetooth_button),bluetooth_icon);
        gtk_box_append(GTK_BOX(main_box),bluetooth_button);

	//Power
        GtkWidget *power_button=gtk_button_new();

        gtk_widget_set_size_request(power_button,2,1);

        GtkWidget *power_icon=gtk_image_new_from_file("../icon/power-button.png");
        gtk_image_set_pixel_size(GTK_IMAGE(power_icon),5);
	
        gtk_button_set_child(GTK_BUTTON(power_button),power_icon);
	g_signal_connect(power_button,"clicked",G_CALLBACK(Panel_menu),second_win);
        gtk_box_append(GTK_BOX(main_box),power_button);
	
	
	gtk_window_set_child(panel_win,main_box);

	gtk_window_present(panel_win);

}

int main (int narg , char *carg[]){
	GtkApplication *panel;
	next_window pan={NULL,NULL};
	panel=gtk_application_new("KurisSWAY.c",G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(panel,"activate",G_CALLBACK(panel_activate),&pan);
	int stat=g_application_run(G_APPLICATION(panel),narg,carg);
	g_object_unref(panel);
	return stat;
}
