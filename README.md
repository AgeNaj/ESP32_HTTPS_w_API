<div align="left">

ESP32, specifically WT32_ETH01, code to run a https server w/ API calls to turn on LED strings and 12v water pumps. The code can be modified to use Wifi if desired. <br>
The certs are self signed certs I generated on a VM, there are many ways to create certs, the below code will convert them to the proper format: <br>


### Create header files
echo "#ifndef CERT_H_" > ./cert.h <br>
echo "#define CERT_H_" >> ./cert.h <br>
xxd -i pub.der >> ./cert.h <br>
echo "#endif" >> ./cert.h <br>

echo "#ifndef PRIVATE_KEY_H_" > ./private_key.h <br>
echo "#define PRIVATE_KEY_H_" >> ./private_key.h <br>
xxd -i priv.der >> ./private_key.h <br>
echo "#endif" >> ./private_key.h <br>

### Board Libraries:
esp32 (by Espressif Systems) 3.0.5 <br>
esp32 (by Espressif Systems) 3.3.0 works if you modify WebServer_WT32_ETH01.h: <br>
change: <br>
<code>#if ESP32 <br>
  #warning Using ESP32 architecture for WebServer_WT32_ETH01 <br>
  #define BOARD_NAME      "WT32-ETH01" <br>
#else <br>
  #error This code is designed to run on ESP32 platform! Please check your Tools->Board setting. <br>
#endif </code> <br>
to: <br>
<code>#if defined(ESP32) <br>
  #warning Using ESP32 architecture for WebServer_WT32_ETH01 <br>
  #define BOARD_NAME      "WT32-ETH01" <br>
#else   <br>
  #error This code is designed to run on ESP32 platform! Please check your Tools->Board setting. <br>
#endif</code><br>


### Library packages
Adafruit BusIO 1.17.2<br>
Adafruit GFX Library 1.12.1<br>
Adafruit NeoPixel 1.15.1<br>
Adafruit SSD1306 2.5.15<br>
Adafruit Unified Sensor 1.1.15<br>
WebServer_WT32_ETH01 (by Khoi Hoang) 1.5.1<br>
Functional-Vlpp (by Khoi Hoang) 1.0.2<br>
HTTPS_Server_Generic --> I modified Khoi Hoang's code to align with current ardurino libraries. I forked his repo and added my changes.

### Partition Scheme
In the IDE, select Tools --> Partition Scheme --> No OTA (2MB ADD / 2MB SPIFFS)

### Based initially on: 
https://github.com/khoih-prog/WebServer_WT32_ETH01/tree/main <br>
### Helpful sites used to create this (the ones I remember anyway):
https://randomnerdtutorials.com/esp32-web-server-arduino-ide/ <br>
https://www.hackerspace-ffm.de/wiki/index.php?title=WT32-ETH01_ESP32_Modul_mit_LAN&mobileaction=toggle_view_desktop <br>
https://github.com/fhessel/esp32_https_server <br>
</div>
