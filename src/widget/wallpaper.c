#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <dirent.h>
#include <string.h>


#define BUFF 100
#define NUMLIST 20
typedef struct dirent dirent;
typedef struct{
	GtkApplication *main_window;
	GtkWidget *wallpaper;
}wallpaper_data;

void wallpaper_activate(GtkApplication *wallpaper_panel,gpointer user_data){
	GtkWidget *wallpaper_frame=gtk_application_window_new(wallpaper_panel);
	
	GtkWindow *change_wallpaper=GTK_WINDOW(wallpaper_frame);
	gtk_window_set_default_size(GTK_WINDOW(wallpaper_frame),1280,720);

	//getting all pictures into an array of strings
	char wallpaper[NUMLIST][BUFF];
	char pictures_dir[]="/usr/share/kurisway/wallpaper/";
	DIR *wallpaper_dir=opendir(pictures_dir);
	
	if(wallpaper_dir==NULL){
		perror("opendir");
		return;
	}

	size_t i=0;
	dirent *wallpaper_name;

	while((wallpaper_name=readdir(wallpaper_dir))!=NULL){
		if(strcmp(wallpaper_name->d_name,".")!=0 && strcmp(wallpaper_name->d_name,"..")!=0){
			sprintf(wallpaper[i],"%s%s",pictures_dir,wallpaper_name->d_name);
			i++;
		}
	}
	closedir(wallpaper_dir);

	size_t  n=i;
	
	GtkWidget *main_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,1000);
	GtkWidget *left_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,2*n);
	GtkWidget *right_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,2*n);

	GtkWidget *switch_wallpaper_button[NUMLIST];
	
	for(i=0;i<n;i++){
		switch_wallpaper_button[i]=gtk_button_new();
		gtk_widget_set_size_request(switch_wallpaper_button[i],100,75);
		GtkWidget *wallpaper_image=gtk_picture_new_for_filename(wallpaper[i]);
		gtk_button_set_child(GTK_BUTTON(switch_wallpaper_button[i]),wallpaper_image);
		if(i<10){
			gtk_box_append(GTK_BOX(left_box),switch_wallpaper_button[i]);
		}
		else{
			gtk_box_append(GTK_BOX(right_box),switch_wallpaper_button[i]);
		}
	}
	gtk_box_append(GTK_BOX(main_box),NULL);
	gtk_box_append(GTK_BOX(main_box),left_box);
	gtk_box_append(GTK_BOX(main_box),right_box);

	gtk_window_set_child(GTK_WINDOW(change_wallpaper),main_box);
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
		
