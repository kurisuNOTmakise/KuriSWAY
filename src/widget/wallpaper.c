#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <dirrenth>
#include <string.h>


#define BUFF 100
#define NUMLIST 20;

typedef struct{
	GtkApplication *main_window;
	GtkWidget *wallpaper;
}wallpaper_data;

void wallpaper_selection(GtkApplication *wallpaper_list,gpointer user_data){
	(void)*wallpaper_list;

	wallpaper_data *pics_list=(wallpaper_data *)user_data;
	
	pics_list->wallpaper=gtk_application_window_new(pics_list->main_window);
	gtk_window_set_default_size(GTK_WINDOW(pics_list->wallpaper),1650,1080);

	gtk_widget_add_css_class(pics_list->wallpaper,"screen_wallpaper");

	GtkWidget *



void wallpaper_activate(GtkApplication *wallpaper_panel,gpointer user_data){
	GtkWidget *wallpaper_frame=gtk_application_window_new(wallpaper_panel);
	
	GtkWindow *change_wallpaper=GTK_WINDOW(wallpaper_frame_change);
	gtk_window_set_default_size(GTK_WINDOW(wallpaper_frame_change),1280,720);

	//getting all pictures into an array of strings
	char wallpaper[NUMLIST][BUFF];
	char pictures_dir="/usr/share/kurisway/wallpaper/";
	DIR *wallpaper_dir=opendir(pictures_dir);
	if(wallpaper_dir==NULL){
		perror("opendir");
		return;
	}
	int i=0;
	dirent *wallpaper_name;

	while((wallpaper_name=readdir(src_dir))!=NULL){
		if(strcmp(wallpaper_name->d_name,"."!=0 && strcmp(wallpaper_name->d_name,"..")!=0){
			sprintf(wallpaper[i],"%s%s",pictures_dir,wallpaper_name->d_name);
			i++;
		}
	}
	size_t n=i;
	
	GtkWidget *main_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,10);
	GtkWidget *left_box=gkt_box_new(GTK_ORIENTATION_VETICATL,2n)
	GtkWidget *right_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,2n);	
	
}
int main (int narg,char *carg[]){
        GtkApplication *menu;

        menu=gtk_application_new("kurisway.c",G_APPLICATION_DEFAULT_FLAGS);
        g_signal_connect(menu,"activate",G_CALLBACK(wallpaper_activate),NULL);
        int status=g_application_run(G_APPLICATION(menu),narg,carg);
        g_object_unref(menu);
        return status;
}
		
