/*This Project turns out to be my first one in my profiles
 *You're welcome to join me and help me */

#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <unistd.h>
#include <sys/wait.h>

#define MENU_BAR 6

static void __open__(GtkButton *btn){
	pid_t pid=fork();
	if(pid<0){
		exit(1);
	}
	else if(pid==0){
  		execl("/usr/bin/kitty",NULL);
	}
}

static void app_activate(GApplication *app , gpointer *user_data){

  	GtkWidget *win=gtk_application_window_new(GTK_APPLICATION(app));
  	GtkWidget *box;
	GtkWidget *icon[MENU_BAR];

  
  	gtk_layer_init_for_window(GTK_WINDOW(win));
	gtk_layer_set_layer(GTK_WINDOW(win),GTK_LAYER_SHELL_LAYER_TOP);
    	gtk_layer_set_anchor(GTK_WINDOW(win),GTK_LAYER_SHELL_EDGE_TOP,TRUE);
	gtk_layer_set_anchor(GTK_WINDOW(win),GTK_LAYER_SHELL_EDGE_LEFT,TRUE);
	gtk_layer_set_anchor(GTK_WINDOW(win),GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
	
	gtk_layer_auto_exclusive_zone_enable(GTK_WINDOW(win));
 
  	box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,MENU_BAR);
	gtk_box_set_homogeneous(GTK_BOX(box),TRUE);
	gtk_window_set_child(GTK_WINDOW(win),box);

	for(int i=0;i<MENU_BAR;i++){
		icon[i]=gtk_button_new_with_label("hi");  	
		g_signal_connect(icon[i],"clicked",G_CALLBACK(__open__),NULL);
	}
	
	for(int i=0;i<MENU_BAR;i++){
		gtk_box_append(GTK_BOX(box),icon[i]);
	}

	gtk_window_present(GTK_WINDOW(win));

}

int main(int narg , char *carg[]){
  	GtkApplication *app;
 	int stat ;

  	app=gtk_application_new("KuriSWAY.c",G_APPLICATION_DEFAULT_FLAGS);
  	g_signal_connect(app,"activate",G_CALLBACK(app_activate),NULL);
  	stat=g_application_run(G_APPLICATION(app),narg,carg);
  	g_object_unref(app);
  	return stat; 
}
