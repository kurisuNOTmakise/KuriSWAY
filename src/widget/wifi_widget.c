#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>

void airplane_button(GtkButton *airplane_button);
void wifi_list_name(GtkWidget *list);

static gboolean _test_switch(GtkSwitch *widget,gboolean state,gpointer user_data){

	if(state){
		g_print("ON\n");
	}
	else{
		g_print("OFF\n");
	}
	return FALSE;

}

void activate_panel(GtkApplication *wifi_panel,gpointer *user_data){

	GtkWidget *wifi_widget=gtk_application_window_new(wifi_panel);
	gtk_window_set_title(GTK_WINDOW(wifi_widget),"Wifi Panel");
	
	GtkWindow *wifi_window=GTK_WINDOW(wifi_widget);
	
	//Creating essential layer for the panel	

	gtk_layer_init_for_window(wifi_window);
	gtk_layer_set_layer(wifi_window,GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_auto_exclusive_zone_enable(wifi_window);
	
	//Creating anchor on top right cuz the panel will be there
	gtk_layer_set_anchor(wifi_window,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
	gtk_layer_set_anchor(wifi_window,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);

	GtkWidget *toogle_switch=gtk_switch_new();
	gtk_widget_set_halign(toogle_switch,GTK_ALIGN_CENTER);
	gtk_widget_set_valign(toogle_switch,GTK_ALIGN_CENTER);

	gtk_switch_set_active(GTK_SWITCH(toogle_switch),TRUE);

	g_signal_connect(toogle_switch,"state-set",G_CALLBACK(_test_switch),NULL);

	gtk_window_set_child(GTK_WINDOW(wifi_widget),toogle_switch);
	gtk_window_present(GTK_WINDOW(wifi_widget));
}

int main(int narg , char *carg[]){
	GtkApplication *widget;
	
	widget=gtk_application_new("KuriSWAY.c",G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(widget,"activate",G_CALLBACK(activate_panel),NULL);
	int status=g_application_run(G_APPLICATION(widget),narg,carg);
	g_object_unref(widget);
	return status;
}
