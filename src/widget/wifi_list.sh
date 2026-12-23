#!/bin/sh

###Writing wifi list into a file####

CMD_CHECK= nmcli -t -f SSID dev wifi |grep -v "^$"
PATH_WIFI_LIST=/usr/share/kurisway/wifi_list

	${CMD_CHECL} > ${PATH_WIFI_LIST}


	
