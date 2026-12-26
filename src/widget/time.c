#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <unistd.h>
#include <time.h>

#define BUFF 64
static gboolean time_update(gpointer user_data){
	GtkLabel *time_label=GTK_LABEL(user_data);

	//getting the current locale 
	GDateTime *now=g_date_time_new_now_local();
	gchar *time_string=g_date_time_format(now,"%a %H:%M:%S");

	gtk_label_set_text(time_label,time_string);
	
	g_free(time_string);
	g_date_time_unref(now);
	
	return G_SOURCE_CONTINUE;
}

void time_panel(GtkApplication *time_panel,gpointer user_data){
	GtkWidget *time_widget=gtk_application_window_new(time_panel);
	GtkWindow *time_window=GTK_WINDOW(time_widget);

	//Another Layer	for this panel

	gtk_layer_init_for_window(time_window);
	gtk_layer_set_layer(time_window,GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_auto_exclusive_zone_enable(time_window);

	gtk_layer_set_anchor(time_window,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
    //    gtk_layer_set_anchor(time_window,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
  //      gtk_layer_set_anchor(time_window,GTK_LAYER_SHELL_EDGE_LEFT,TRUE);
	GtkWidget *time_label=gtk_label_new("");
	gtk_widget_add_css_class(time_label,"panel_clock");

	time_update(time_label);

	g_timeout_add_seconds(1,time_update,time_label);

	gtk_window_set_child(GTK_WINDOW(time_widget),time_label);
        gtk_window_present(GTK_WINDOW(time_widget));
}

int main(int narg , char *carg[]){

        GtkApplication *widget;
        widget=gtk_application_new("KuriSWAY.c",G_APPLICATION_DEFAULT_FLAGS);

        g_signal_connect(widget,"activate",G_CALLBACK(time_panel),NULL);

        int status=g_application_run(G_APPLICATION(widget),narg,carg);
        g_object_unref(widget);
        return status;
}
	
