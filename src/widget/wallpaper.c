#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>

void wallpaper_activate(GtkApplication *wallpaper_panel,gpointer user_data){
	GtkWidget *wallpaper_frame_change=gtk_application_window_new(wallpaper_panel);
	
	GtkWidget *overlay=gtk_overlay_new();
	GtkWindow *change_wallpaper=GTK_WINDOW(wallpaper_frame_change);
	gtk_window_set_default_size(GTK_WINDOW(wallpaper_frame_change),1280,720);
	
	//This funtion is used to load a pictures 
	GtkWidget *pictures=gtk_picture_new_for_filename("/home/kurisu/Downloads/8k-car.jpg");
	gtk_picture_set_content_fit(GTK_PICTURE(pictures),GTK_CONTENT_FIT_COVER);
	gtk_widget_set_hexpand(pictures,TRUE);
	gtk_widget_set_vexpand(pictures,TRUE);
	
	gtk_overlay_set_child(GTK_OVERLAY(overlay),pictures);
	gtk_widget_add_css_class(pictures,"wallpaper");
	
	GtkWidget *ui_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,10);
	GtkWidget *button=gtk_button_new_with_label("Click Me");
	gtk_box_append(GTK_BOX(ui_box),button);
	gtk_overlay_add_overlay(GTK_OVERLAY(overlay),ui_box);
	gtk_window_set_child(GTK_WINDOW(change_wallpaper),pictures);
	gtk_window_present(GTK_WINDOW(change_wallpaper));
}

int main (int narg,char *carg[]){
        GtkApplication *menu;

        menu=gtk_application_new("kurisway.c",G_APPLICATION_DEFAULT_FLAGS);
        g_signal_connect(menu,"activate",G_CALLBACK(wallpaper_activate),NULL);
        int status=g_application_run(G_APPLICATION(menu),narg,carg);
        g_object_unref(menu);
        return status;
}
		
