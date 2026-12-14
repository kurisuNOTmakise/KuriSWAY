#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <unistd.h>
#include <sys/wait.h>

static void click_button(GtkButton *btn){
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
  	GtkWidget *btn;
  
  	gtk_layer_init_for_window(GTK_WINDOW(win));
	gtk_layer_set_layer(GTK_WINDOW(win),GTK_LAYER_SHELL_LAYER_TOP);
    	gtk_layer_set_anchor(GTK_WINDOW(win),GTK_LAYER_SHELL_EDGE_TOP,TRUE);
	gtk_layer_set_anchor(GTK_WINDOW(win),GTK_LAYER_SHELL_EDGE_LEFT,TRUE);
	gtk_layer_set_anchor(GTK_WINDOW(win),GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
  	gtk_window_present(GTK_WINDOW(win));

  	btn=gtk_button_new_with_label("Click");
  	gtk_window_set_child(GTK_WINDOW(win),btn);
  	g_signal_connect(btn,"clicked",G_CALLBACK(click_button),NULL);
  
 	gtk_window_present(GTK_WINDOW(win));
}

int main(int narg , char *carg[]){
  	GtkApplication *app;
 	int stat ;

  	app=gtk_application_new("com.github.ToshioCP.pr1",G_APPLICATION_DEFAULT_FLAGS);
  	g_signal_connect(app,"activate",G_CALLBACK(app_activate),NULL);
  	stat=g_application_run(G_APPLICATION(app),narg,carg);
  	g_object_unref(app);
  	return stat; 
}
