#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <unistd.h>

typedef struct{
	GtkApplication *wifi_panel;
	GtkWidget *wifi_widget;
}wifi_part;

void airplane_button(GtkButton *airplane_button);

static void destroy_wifi_part(GtkApplication *App,gpointer user_data){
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
			gtk_window_set_default_size(GTK_WINDOW(wifi_info->wifi_widget),200,150);

			GtkWidget *label=gtk_label_new("Test");
			
			g_signal_connect(wifi_info->wifi_widget,"destroy",G_CALLBACK(destroy_wifi_part),wifi_info);
			gtk_window_set_child(GTK_WINDOW(wifi_info->wifi_widget),label);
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

	gtk_window_set_title(GTK_WINDOW(wifi_widget),"Wifi Panel");
	//gtk_window_set_default_size(GTK_WINDOW(wifi_widget),350,280);	
	GtkWindow *wifi_window=GTK_WINDOW(wifi_widget);
	
	//Creating essential layer for the panel

	gtk_layer_init_for_window(wifi_window);
	gtk_layer_set_layer(wifi_window,GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_auto_exclusive_zone_enable(wifi_window);
	
	//Creating anchor on top right cuz the panel will be there
	gtk_layer_set_anchor(wifi_window,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
/*	gtk_layer_set_anchor(wifi_window,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
	gtk_layer_set_anchor(wifi_window,GTK_LAYER_SHELL_EDGE_LEFT,TRUE);*/
		
	//box
	GtkWidget *box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,2);	
	gtk_box_set_homogeneous(GTK_BOX(box),TRUE);
	
	//text label
	GtkWidget *text_label=gtk_label_new("WIFI");
	
	GtkWidget *sw=gtk_switch_new();
	gtk_widget_set_halign(sw,GTK_ALIGN_CENTER);
	gtk_widget_set_valign(sw,GTK_ALIGN_CENTER);

	gtk_switch_set_active(GTK_SWITCH(sw),TRUE);
	
	//g_signal is used to call function to gtk

	g_signal_connect(sw,"state-set",G_CALLBACK(_test_switch),wifi_info);
		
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
