#!/bin/sh

###Writing wifi list into a file####

	nmcli -t -f SSID dev wifi |grep -v "^$"  > wifi_list


	
