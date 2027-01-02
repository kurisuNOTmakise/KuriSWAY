#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFF 512
#define NUMLIST 100

typedef struct{
	char *button_name;
	GtkApplication *action_panel;
	GtkWidget *Widget_frame;
}init_action;

typedef struct{
	char *ssid;
	GtkWidget *passwd_entry;
	GtkWidget *popup;
}wifi_data_connect;

typedef struct{
	GtkApplication *main_panel;
	GtkWidget *widget;
	guint timeout_id;
}next_window;



//init action
static void shut_log(GtkButton *init_btn,gpointer user_data){
	(void)init_btn;
	init_action *data=(init_action*)user_data;
	GError *err=NULL;
	const char *cmd=strdup(data->button_name);
	
	if(strcmp(cmd,"shutdown")==0){
		const char *carg[]={cmd,"-h","now",NULL};	
        	GSubprocess *proc=g_subprocess_newv(carg,G_SUBPROCESS_FLAGS_NONE,&err);

		if(!proc){
               		g_printerr("nmcli failed : %s \n",err->message);
               		g_error_free(err);
               		return;
       		}
		g_object_unref(proc);
	}
	else if(strcmp(cmd,"logout")==0){
		const char *user=getenv("USER");
		if(user==NULL){
			perror("getenv-user");
			return;
		}
		const char *carg[]={"pkill","-KILL","-u","user",NULL};	
        	GSubprocess *proc=g_subprocess_newv(carg,G_SUBPROCESS_FLAGS_NONE,&err);

		if(!proc){
               		g_printerr("nmcli failed : %s \n",err->message);
               		g_error_free(err);
               		return;
       		}
		g_object_unref(proc);
	}	
}

//Shutdown , log out , restart 
static void user_init(GtkButton *leave,gpointer user_data){
	(void)leave;
	init_action *data=(init_action *)user_data; 
	GError *err=NULL;
	
	//const char *button_name=(const char *)user_data;
	char cmd_name[]="shutdown";
	/*I use fork so that i can run a one minute cooldown to the shutdown option
	i mean to create a child process to handle that option */
	
	pid_t pid=fork();
	
	if(pid<0){
		perror("Fork");
		return;
	}
	else if(pid==0){
		if(strcmp(cmd_name,"shutdown")==0){
			const char *carg[]={cmd_name ,"-h","1",NULL};
		
        		GSubprocess *proc=g_subprocess_newv(carg,G_SUBPROCESS_FLAGS_NONE,&err);

        		if(!proc){
                		g_printerr("nmcli failed : %s \n",err->message);
                		g_error_free(err);
                		return;
        		}
			g_object_unref(proc);
		}
	}
	else{
		if(strcmp(cmd_name,"shutdown")){
			if(data->Widget_frame!=NULL){
				gtk_window_destroy(GTK_WINDOW(data->Widget_frame));
				return;
			}	
			
			GtkWidget *win=gtk_application_window_new(data->action_panel);
			data->Widget_frame=win;
			GtkWindow *frame=(GTK_WINDOW(data->Widget_frame));
			gtk_window_fullscreen(frame);
			
			//creatin' a shell layer
			gtk_layer_init_for_window(frame);
			gtk_layer_set_layer(frame,GTK_LAYER_SHELL_LAYER_OVERLAY);
			gtk_layer_set_keyboard_mode(frame,GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);

			//anchor for the window presentation
			gtk_layer_set_anchor(frame,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
			gtk_layer_set_anchor(frame,GTK_LAYER_SHELL_EDGE_LEFT,TRUE);
			gtk_layer_set_anchor(frame,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
			gtk_layer_set_anchor(frame,GTK_LAYER_SHELL_EDGE_BOTTOM,TRUE);

			//button for the action taken by the user
			GtkWidget *shut_down=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,8);
			GtkWidget *btn=gtk_button_new_with_label(cmd_name);	
			GtkWidget *can_btn=gtk_button_new_with_label("Cancel");
	
			gtk_box_append(GTK_BOX(shut_down),btn);
			gtk_box_append(GTK_BOX(shut_down),can_btn);

			gtk_window_set_child(frame,shut_down);
			gtk_window_present(frame);
		}
		else if(strcmp(cmd_name,"log out")==0){
			
			if(data->Widget_frame!=NULL){
				gtk_window_destroy(GTK_WINDOW(data->Widget_frame));
				return;
			}

			GtkWidget *win=gtk_application_window_new(data->action_panel);
			data->Widget_frame=win;
			GtkWindow *frame=(GTK_WINDOW(data->Widget_frame));
			gtk_window_fullscreen(frame);
			
			gtk_layer_init_for_window(frame);
			gtk_layer_set_layer(frame,GTK_LAYER_SHELL_LAYER_OVERLAY);
			gtk_layer_set_keyboard_mode(frame,GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);

			gtk_layer_set_anchor(frame,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
			gtk_layer_set_anchor(frame,GTK_LAYER_SHELL_EDGE_LEFT,TRUE);
			gtk_layer_set_anchor(frame,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
			gtk_layer_set_anchor(frame,GTK_LAYER_SHELL_EDGE_BOTTOM,TRUE);
		
			GtkWidget *logout=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,8);
			GtkWidget *btn=gtk_button_new_with_label(cmd_name);
			GtkWidget *can_btn=gtk_button_new_with_label("Cancel");

			gtk_box_append(GTK_BOX(logout),btn);
			gtk_box_append(GTK_BOX(logout),can_btn);

			gtk_window_set_child(frame,logout);
			gtk_window_present(frame);	
		}
	
		else{
			const char *carg[]={cmd_name,NULL};
        		GSubprocess *proc=g_subprocess_newv(carg,G_SUBPROCESS_FLAGS_NONE,&err);
        		if(!proc){
                		g_printerr("nmcli failed : %s \n",err->message);
	        		g_error_free(err);
                		return;
        		}
			g_object_unref(proc);
		}	
	}
}

static void free_wifi_data(gpointer user_data){
	wifi_data_connect *wifi=(wifi_data_connect*)user_data;
	if(wifi){
		g_free(wifi->ssid);
		g_free(wifi);
	}
}

static void return_connexion(GObject *source_object,GAsyncResult *res,gpointer user_data){
	GSubprocess *proc=G_SUBPROCESS(source_object);
	wifi_data_connect *wifi=(wifi_data_connect *)user_data;
	GError *err=NULL;
	
	if(g_subprocess_wait_check_finish(proc,res,&err)){
		if(wifi->popup){
			gtk_window_destroy(GTK_WINDOW(wifi->popup));
		}
	}
	else{
		g_printerr("connection failed :%s\n",err->message);
		g_error_free(err);
		gtk_widget_set_sensitive(wifi->passwd_entry,TRUE);
	}
	g_object_unref(proc);
}

static void connected(GtkButton *click,gpointer user_data){
	(void)click;
	wifi_data_connect *wifi=(wifi_data_connect *)user_data;
	GError *err=NULL;
	
	const char *passwd=gtk_editable_get_text(GTK_EDITABLE(wifi->passwd_entry));
	
	//char *connect_cmd=g_strdup_printf("nmcli dev wifi connect %s password %s",wifi_name,passwd);
	
	const char *carg[]={"nmcli","dev","wifi","connect",wifi->ssid,"password",passwd,NULL};
	
	GSubprocess *proc=g_subprocess_newv(carg,G_SUBPROCESS_FLAGS_NONE,&err);
	
	if(!proc){
		g_printerr("nmcli failed : %s \n",err->message);
		g_error_free(err);
		return;
	}
	gtk_widget_set_sensitive(wifi->passwd_entry,FALSE);
	g_subprocess_wait_check_async(proc,NULL,return_connexion,wifi);	
}

static void disconnected(GtkButton *click,gpointer user_data){
	(void)click;
	const char *ssid=(const char *)user_data;
	GError *err=NULL;

	const char *carg[]={"nmcli","connection","down",ssid,NULL};
	GSubprocess *proc=g_subprocess_newv(carg,G_SUBPROCESS_FLAGS_NONE,&err);

	
        if(!proc){
                g_printerr("nmcli failed to disconnect: %s \n",err->message);
                g_error_free(err);
                return;
        }
	g_object_unref(proc);
}
//the popup after clicking the connect button 
static void password_win(GtkButton *btn,gpointer user_data){
	const char *ssid=(const char *)user_data;
	GtkRoot *root=gtk_widget_get_root(GTK_WIDGET(btn));
	GtkApplication *app=gtk_window_get_application(GTK_WINDOW(root));

	GtkWidget *popup=gtk_application_window_new(app);
	gtk_window_set_default_size(GTK_WINDOW(popup),300,230);
	
	gtk_layer_init_for_window(GTK_WINDOW(popup));
	gtk_layer_set_layer(GTK_WINDOW(popup),GTK_LAYER_SHELL_LAYER_OVERLAY);
	gtk_layer_set_keyboard_mode(GTK_WINDOW(popup),GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);

	GtkWidget *box=gtk_box_new(GTK_ORIENTATION_VERTICAL,12);
	gtk_widget_set_margin_top(box,12);
	gtk_widget_set_margin_bottom(box,12);
	gtk_widget_set_margin_start(box,12);
	gtk_widget_set_margin_end(box,12);

	char *title=g_strdup_printf("%s's password",ssid);
	GtkWidget *label=gtk_label_new(title);
	g_free(title);

	GtkWidget *entry=gtk_password_entry_new();
	gtk_password_entry_set_show_peek_icon(GTK_PASSWORD_ENTRY(entry),TRUE);

	GtkWidget *done_btn=gtk_button_new_with_label("Done");

	wifi_data_connect *data=g_new0(wifi_data_connect,1);
	data->ssid=g_strdup(ssid);
	data->passwd_entry=entry;
	data->popup=popup;
	
	g_signal_connect(done_btn,"clicked",G_CALLBACK(connected),data);
	g_signal_connect_swapped(popup,"destroy",G_CALLBACK(free_wifi_data),data);
	
	gtk_box_append(GTK_BOX(box),label);
	gtk_box_append(GTK_BOX(box),entry);
	gtk_box_append(GTK_BOX(box),done_btn);

	gtk_window_set_child(GTK_WINDOW(popup),box);
	gtk_window_present(GTK_WINDOW(popup));
}
		
static  gboolean wifi_update(gpointer user_data){
	GtkBox *wifi_name=GTK_BOX(user_data);
	
	//wifi name
	GtkWidget *win_child=gtk_widget_get_first_child(GTK_WIDGET(wifi_name));

	while(win_child!=NULL){
		GtkWidget *next=gtk_widget_get_next_sibling(win_child);
		gtk_box_remove(wifi_name,win_child);
		win_child=next;
	}
	
	FILE *fd_connected=fopen("/usr/share/kurisway/wifi_connected","r");
	
	if(fd_connected==NULL){
		perror("fopen");
		return FALSE;
	}

	char wifi_connected[BUFF]={0};
	
	if(fgets(wifi_connected,sizeof(wifi_connected),fd_connected)==NULL){
		wifi_connected[strcspn(wifi_connected,"\r\n")]='\0';
		fclose(fd_connected);
		return FALSE;
	}

	/*setting up all box needed*/
	if(strlen(wifi_connected) > 0){
		GtkWidget *dis_btn=gtk_button_new_with_label("Disconnected");
		GtkWidget *conn_label=gtk_label_new(wifi_connected);
		
		char *conn_ssid_copy=g_strdup(wifi_connected);
		g_signal_connect_data(dis_btn,"clicked",G_CALLBACK(disconnected),conn_ssid_copy,(GClosureNotify)g_free,0);	
		GtkWidget *connected_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,20);
		gtk_box_append(GTK_BOX(connected_box),conn_label);
		gtk_box_append(GTK_BOX(connected_box),dis_btn);

		gtk_box_append(wifi_name,connected_box);
	}
	
	GtkWidget *available_list=gtk_box_new(GTK_ORIENTATION_VERTICAL,20);
		
	GtkWidget *name=gtk_label_new(wifi_connected);
	
	size_t line=0;

	char available_wifi[NUMLIST][BUFF];
	FILE *fd_available=fopen("/usr/share/kurisway/wifi_list","r");
	
	if(fd_available==NULL){
		perror("fopen");
		return G_SOURCE_CONTINUE;
	}	

	while(fgets(available_wifi[line],sizeof(available_wifi[line]),fd_available)!=NULL){
		available_wifi[line][strcspn(available_wifi[line],"\r\n")]='\0';
		if(strlen(available_wifi[line])>0){
			line++;
		}
	}	
	fclose(fd_available);
	//Creating one by one the wifi list available	
	for(size_t i=0;i<line;i++){
		if(strcmp(wifi_connected,available_wifi[i])!=0){
			GtkWidget *available_wifi_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,9);
			GtkWidget *available_wifi_name=gtk_label_new(available_wifi[i]);
			GtkWidget *available_wifi_button=gtk_button_new_with_label("Connect");

			char *ssid_copy=g_strdup(available_wifi[i]);
			g_signal_connect_data(available_wifi_button,"clicked",G_CALLBACK(password_win),ssid_copy,(GClosureNotify)g_free,0);
			gtk_box_append(GTK_BOX(available_wifi_box),available_wifi_name);
			gtk_box_append(GTK_BOX(available_wifi_box),available_wifi_button);
			gtk_box_append(wifi_name,available_wifi_box);
		}
		else{
			continue;
		}
					
	}	
	
	fclose(fd_connected);

	return G_SOURCE_CONTINUE;
}

static void closing_wifi_menu(GtkWidget *menu,gpointer user_data){
	(void)menu;
	next_window *wifi_win=(next_window*)user_data;
	if(wifi_win->timeout_id>0){
		g_source_remove(wifi_win->timeout_id);
		wifi_win->timeout_id=0;
	}
	wifi_win->widget=NULL;
}
static void closing_window_panel(GtkWidget *menu,gpointer user_data){
        (void)menu;
        next_window *panel_menu=(next_window *)user_data;
        panel_menu->widget=NULL;
}
	
static void wifi_menu(GtkButton *wifi_button,gpointer user_data){
	(void)wifi_button;
	next_window *wifi_win=(next_window *)user_data;
	
	if(wifi_win->widget!=NULL){
		gtk_window_destroy(GTK_WINDOW(wifi_win->widget));
		return;
	}
	
	GtkWidget *win=gtk_application_window_new(wifi_win->main_panel);	
	wifi_win->widget=win;
	gtk_window_set_default_size(GTK_WINDOW(wifi_win->widget),350,150);

	gtk_layer_init_for_window(GTK_WINDOW(win));
	gtk_layer_set_layer(GTK_WINDOW(win),GTK_LAYER_SHELL_LAYER_OVERLAY);
	gtk_layer_set_anchor(GTK_WINDOW(win),GTK_LAYER_SHELL_EDGE_TOP,TRUE);
	gtk_layer_set_anchor(GTK_WINDOW(win),GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);

	g_signal_connect(win,"destroy",G_CALLBACK(closing_wifi_menu),wifi_win);	

	//main box
	GtkWidget *main_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,20);
//	GtkWidget *wifi_airplane_button=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,20);
	GtkWidget *wifi_name_box=gtk_box_new(GTK_ORIENTATION_VERTICAL,20);
	
	gtk_box_append(GTK_BOX(main_box),wifi_name_box);
	gtk_window_set_child(GTK_WINDOW(win),main_box);
	
	wifi_update(wifi_name_box);
	wifi_win->timeout_id=g_timeout_add_seconds(1,wifi_update,wifi_name_box);
	
	gtk_window_present(GTK_WINDOW(win));
	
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
	
	g_signal_connect(second,"destroy",G_CALLBACK(closing_window_panel),panel_window);	

	GtkWindow *second_win=GTK_WINDOW(panel_window->widget);

	gtk_layer_init_for_window(second_win);
	gtk_layer_set_layer(second_win,GTK_LAYER_SHELL_LAYER_OVERLAY);

	gtk_layer_set_anchor(second_win,GTK_LAYER_SHELL_EDGE_TOP,TRUE);
        gtk_layer_set_anchor(second_win,GTK_LAYER_SHELL_EDGE_RIGHT,TRUE);
	
	GtkWidget *main_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,12);
	char shut_down[]="shutdown";
	init_action *data=NULL;
	
	data->button_name=strdup(shut_down);

	GtkWidget *sdown_btn=gtk_button_new_with_label(shut_down);
	g_signal_connect_data(sdown_btn,"clicked",G_CALLBACK(user_init),data,(GClosureNotify)g_free,0);
	gtk_box_append(GTK_BOX(main_box),sdown_btn);
	gtk_window_set_child(second_win,main_box);
	gtk_window_present(second_win);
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
	
	//Main Box
	GtkWidget *main_box=gtk_box_new(GTK_ORIENTATION_HORIZONTAL,24);
	
	//Wifi 
	GtkWidget *wifi_button=gtk_button_new();
	
	gtk_widget_set_size_request(wifi_button,2,1);
	
	GtkWidget *wifi_icon=gtk_image_new_from_file("../icon/wifi.png");
	gtk_image_set_pixel_size(GTK_IMAGE(wifi_icon),24);

        gtk_button_set_child(GTK_BUTTON(wifi_button),wifi_icon);
	g_signal_connect(wifi_button,"clicked",G_CALLBACK(wifi_menu),second_win);
	gtk_box_append(GTK_BOX(main_box),wifi_button);
	
	//Bluetooth
	GtkWidget *bluetooth_button=gtk_button_new();

        gtk_widget_set_size_request(bluetooth_button,2,1);

        GtkWidget *bluetooth_icon=gtk_image_new_from_file("../icon/bluetooth.png");
        gtk_image_set_pixel_size(GTK_IMAGE(bluetooth_icon),24);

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
	panel=gtk_application_new("kurisway_panel.ord",G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(panel,"activate",G_CALLBACK(panel_activate),&pan);
	int stat=g_application_run(G_APPLICATION(panel),narg,carg);
	g_object_unref(panel);
	return stat;
}
