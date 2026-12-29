#include <gtk/gtk.h>
#include <dirent.h>
#include <string.h>
#include <gtk4-layer-shell.h>
#include <stdlib.h>

#define BUFF 512
#define NUMLIST 100
typedef struct dirent dirent;

typedef struct{
	GtkApplication *main_window;
	GtkWidget *wallpaper;
}wallpaper_data;

static void load_css(void){
	GtkCssProvider *provider=gtk_css_provider_new();
	

	const char *HOME=getenv("HOME");	
	if(HOME==NULL){
		return;
	}
	char css_path[BUFF];
	snprintf(css_path,BUFF,"%s/.config/sway/kurisway.css",HOME);
	gtk_css_provider_load_from_path(provider,css_path);
/*	const char *css =
		"window, window.background, window.wallpaper_window, scrolledwindow, viewport {"
		"  background-color: transparent;"
		"  background-image: none;"
		"}"
		".wallpapers_box {"
		"  background-color: rgba(255, 0, 128, 0.45);"
		"  border-radius: 16px;"
		"  padding: 24px;"
		"}"
		".wallpapers_box > .wallpapers_box {"
		"  background-color: transparent;"
		"  padding: 0;"
		"}";

	gtk_css_provider_load_from_string(provider, css);*/
	gtk_style_context_add_provider_for_display(gdk_display_get_default(),GTK_STYLE_PROVIDER(provider),GTK_STYLE_PROVIDER_PRIORITY_USER);
	g_object_unref(provider);
}

static void wallpaper_selected(GtkButton *clicked,gpointer user_data){
	
	const char *image=(const char* )user_data;
	GError *err=NULL;
	char *cmd=g_strdup_printf("swaymsg output \"*\" bg \"%s\" fill",image);

	g_print("Running : %s\n",cmd);
	
	if (!g_spawn_command_line_async(cmd, &err)) {
        	g_printerr("Failed to spawn: %s\n", err->message);
        	g_error_free(err);
    	}
	g_free(cmd);

	//getting the home directory
	const char *HOME=getenv("HOME");
	if(HOME==NULL){
		g_print("error retrieving HOME");
		exit(1);
	}
	
	char last_wallpaper[BUFF];
	sprintf(last_wallpaper,"%s/.last_wallpaper",HOME);
	
	last_wallpaper[strcspn(last_wallpaper,"\n")]='\0';

	// I dunno if this technique is reliable but i think that 's the only i can think to truncate a file xD
//	remove(last_wallpaper); //deleting the file

	FILE *fd_last_wallpaper=fopen(last_wallpaper,"w"); //opening and creating a new one xD
	
	if(fd_last_wallpaper==NULL){
		perror("fopen");
		exit(-1);
	}
	
	fprintf(fd_last_wallpaper,"%s",image);
	
	fclose(fd_last_wallpaper);
}	

void wallpaper_activate(GtkApplication *wallpaper_panel,gpointer user_data){
	load_css();

	GtkWidget *wallpaper_frame=gtk_application_window_new(wallpaper_panel);

	GtkWindow *change_wallpaper=GTK_WINDOW(wallpaper_frame);

	gtk_window_fullscreen(GTK_WINDOW(wallpaper_frame));

	gtk_layer_init_for_window(change_wallpaper);
	gtk_layer_set_layer(change_wallpaper,GTK_LAYER_SHELL_LAYER_OVERLAY);
	gtk_layer_set_namespace(change_wallpaper,"kurisway-wallpaper");
	gtk_layer_set_keyboard_mode(change_wallpaper,GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);
	
	gtk_layer_set_anchor(change_wallpaper,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
	gtk_layer_set_anchor(change_wallpaper,GTK_LAYER_SHELL_EDGE_BOTTOM,TRUE);
	gtk_layer_set_anchor(change_wallpaper,GTK_LAYER_SHELL_EDGE_LEFT,TRUE);
	gtk_layer_set_anchor(change_wallpaper,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
	
	gtk_widget_add_css_class(wallpaper_frame,"wallpaper_window");	
	
	//window scroll bar creation
	GtkWidget *scroll_bar=gtk_scrolled_window_new();
	gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_bar),GTK_POLICY_NEVER,GTK_POLICY_AUTOMATIC);
	gtk_widget_set_hexpand(scroll_bar,TRUE);
	gtk_widget_set_vexpand(scroll_bar,TRUE);	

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
			wallpaper[i][strcspn(wallpaper[i],"\n")]='\0';
			i++;
		}
	}

	closedir(wallpaper_dir);

	size_t  n=i;
	
	GtkWidget *main_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,500);
	GtkWidget *left_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,2*n);
	GtkWidget *right_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,2*n);
	
	gtk_widget_set_halign(main_box,GTK_ALIGN_CENTER);
	gtk_widget_set_valign(main_box,GTK_ALIGN_CENTER);
	
	//creating the same css style for the 3 box 
	gtk_widget_add_css_class(main_box,"wallpapers_box");
	gtk_widget_add_css_class(left_box,"wallpapers_box");
	gtk_widget_add_css_class(right_box,"wallpapers_box");

	GtkWidget *switch_wallpaper_button[NUMLIST];
	
	for(i=0;i<n;i++){
		switch_wallpaper_button[i]=gtk_button_new();

		gtk_widget_add_css_class(switch_wallpaper_button[i],"button_wallpapers");
		gtk_widget_set_size_request(switch_wallpaper_button[i],250,120);
		
		GtkWidget *wallpaper_image=gtk_picture_new_for_filename(wallpaper[i]);
		gtk_picture_set_can_shrink(GTK_PICTURE(wallpaper_image),TRUE);
		gtk_picture_set_content_fit(GTK_PICTURE(wallpaper_image),GTK_CONTENT_FIT_COVER);

		gtk_button_set_child(GTK_BUTTON(switch_wallpaper_button[i]),wallpaper_image);
		g_signal_connect_data(switch_wallpaper_button[i],"clicked",G_CALLBACK(wallpaper_selected),g_strdup(wallpaper[i]),(GClosureNotify)g_free,0);	
		if(i<10){
			gtk_box_append(GTK_BOX(left_box),switch_wallpaper_button[i]);
		}
		else{
			gtk_box_append(GTK_BOX(right_box),switch_wallpaper_button[i]);
		}
	}
	gtk_box_append(GTK_BOX(main_box),left_box);
	gtk_box_append(GTK_BOX(main_box),right_box);
	gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll_bar),main_box);

	gtk_window_set_child(GTK_WINDOW(change_wallpaper),scroll_bar);
	gtk_window_present(GTK_WINDOW(change_wallpaper));						
}
int main (int narg,char *carg[]){
        GtkApplication *menu;

        menu=gtk_application_new("kurisway_wallpaper.org",G_APPLICATION_DEFAULT_FLAGS);
        g_signal_connect(menu,"activate",G_CALLBACK(wallpaper_activate),NULL);
        int status=g_application_run(G_APPLICATION(menu),narg,carg);
        g_object_unref(menu);
        return status;
}
		
