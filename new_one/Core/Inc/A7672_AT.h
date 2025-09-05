/*
 * A7672_AT.h
 *
 *  Created on: Mar 30, 2022
 *      Author: Atm
 */

#ifndef INC_A7672_AT_H_
#define INC_A7672_AT_H_


#define SIM_AT_CHECK "AT\r"
#define SIM_INIT_READY "OK"
#define SIM_PWR_OFF "AT+CPOF\r"
#define SIM_CREG_CHK "AT+CREG?\r"

#define SIM_GNSS_PWR_CHK "AT+CGNSSPWR?\r"
#define SIM_GNSS_PWR_ON "AT+CGNSSPWR=1\r"
#define SIM_CMEE "AT+CMEE=2\r"
#define SIM_GSN_IMEI "AT+GSN\r"
#define SIM_CPIN "AT+CPIN?\r"
#define SIM_CREG_EN "AT+CREG=1\r"
#define SIM_CREG_DIS "AT+CREG=0\r"
#define SIM_CGATT "AT+CGATT=1\r"
#define SIM_CSQ "AT+CSQ\r"



#define SIM_LOC_TIME_CHECK "AT+CTZU?\r"
#define SIM_SET_LOCAL_TIME "AT+CTZU=1;&W\r"
#define SIM_CGACT "AT+CGACT=1,1\r"
#define SIM_CGDCONT "AT+CGDCONT=1,\"IP\",\"INTERNET\"\r"

#define SIM_HTTP_INIT "AT+HTTPINIT\r"
//#define SIM_HTTP_URL "AT+HTTPPARA=\"URL\",\"http://evu22nuc.free.beeceptor.com/evujson\"\r"
#define SIM_HTTP_URL "AT+HTTPPARA=\"URL\",\"https://app.evurjaa.com/can/candata\"\r"
//#define SIM_HTTP_URL "AT+HTTPPARA=\"URL\",\"https://app-qa.evurjaa.com/can/candata\"\r"

#define SIM_SMS_STO "AT+CPMS?\r"
#define SIM_HTTP_CONTENT "AT+HTTPPARA=\"CONTENT\",\"application/json\"\r"
#define SIM_HTTP_DATA "AT+HTTPDATA=200,100000\r"

#define SIM_SSL_CONFI "AT+CSSLCFG=?"
#define SIM_SSL_VSION "AT+CSSLCFG=\"sslversion\",0,4\r"
#define SIM_SSL_AUTH "AT+CSSLCFG=\"authmode\",0,3\r"""
#define SIM_SSL_IGTIME "AT+CSSLCFG=\"ignorelocaltime\",0,1\r"
#define SIM_SSL_CA "AT+CSSLCFG=\"cacert\",0,\"cert.pem\"\r"
#define SIM_SSL_CCERT "AT+CSSLCFG=\"clientcert\",0,\"chain.pem\"\r"
#define SIM_SSL_CKEY "AT+CSSLCFG=\"clientkey\",0,\"privkey.pem\"\r"
#define SIM_SSL_SNI "AT+CSSLCFG=\"enableSNI\",0,1\r"


#define SIM_HTTP_POST "AT+HTTPACTION=1\r"
#define SIM_HTTP_READ "AT+HTTPREAD=0,200\r"
#define SIM_HTTP_TERMINATE "AT+HTTPTERM\r"

#define SIM_GNSS_FIX "AT+CGPSSTATUS?\r"
#define SIM_GNSS_GET "AT+CGNSSINFO\r"
#define SIM_GPS_GET "AT+CGPSINFO\r"
#define SIM_GPS_SPEED "AT+CGPSINF=0\r"

#define SIM_GET_TIME "AT+CCLK?\r"
#define REQUEST_LOC "request location"
#define REQUEST_HELP "help"

#define HELP_MENU "1. Request Location\n2. Request Battery\n3. Register Number"
#define NO_FIX_RESP "GPS satellite fix not available"
//SSL_Configre AT Commands
#define SSL_CONF_CONTEXT  		"AT+CSSLCFG?\r"
#define SSL_DOW_MODULE 			"AT+CCERTSOWN?\r"
#define SSL_LIST_CERTIFICATE 	"AT+CCRTLIST?\r"
#define SSL_DELETE_CERTIFICATE 	"AT+CCRTDELETE?\r"
#define SSL_SENDING_RECEIVING 	"AT+CCHSET?\r"
#define SSL_MODE_SERVICE 		"AT+CCHMODE?\r"
#define SSL_START_SERVICE 		"AT+CCHSTART?\r"
#define SSL_STOP_SERVICE 	    "AT+CCHSTOP?\r"
#define SSL_IPV4_ADD 			"AT+CCHADDR?\r"
#define SSL_SET_CONTEXT 		"AT+CCHSSLCFG?\r"
#define SSL_CLEINT_CONTEXT	 	"AT+CCHCFG?\r"
#define SSL_CONNECT_SERVER	 	"AT+CCHOPEN?\r"
#define SSL_DISCONNECT_SERVER 	"AT+CCHCLOSE?\r"
#define SSL_SEND_DATA_SERVER 	"AT+CCHSEND?\r"
#define SSL_CATCHED_RECEIVERD_SERVER  	"AT+CCHRECV?\r"

#define SPEED_POS 7
#endif /* INC_A7672_AT_H_ */
