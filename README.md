<div align="left">

ESP32, specifically WT32_ETH01, code to run a https server w/ API calls to turn on LED strings and 12v water pumps. The code can be modified to use Wifi if desired.

### Board Libraries:
esp32 (by Espressif Systems) 3.0.5

### Library packages
Adafruit BusIO 1.16.3<br>
Adafruit GFX Library 1.11.11<br>
Adafruit NeoPixel 1.12.4<br>
Adafruit SSD1306 2.5.13<br>
Adafruit Unified Sensor 1.1.14<br>
WebServer_WT32_ETH01 (by Khoi Hoang) 1.5.1<br>
Functional-Vlpp (by Khoi Hoang) 1.0.2<br>
HTTPS_Server_Generic --> I modified Khoi Hoang's code to align with current ardurino libraries. I forked his repo and added my changes.

### Partition Scheme
In the IDE, select Tools --> Partition Scheme --> No OTA (2MB ADD / 2MB SPIFFS)

### I used a few examples/helpful sites to create this, these are the ones I remember:
https://randomnerdtutorials.com/esp32-web-server-arduino-ide/ <br>
https://www.hackerspace-ffm.de/wiki/index.php?title=WT32-ETH01_ESP32_Modul_mit_LAN&mobileaction=toggle_view_desktop <br>
https://github.com/khoih-prog/WebServer_WT32_ETH01/tree/main <br>
https://github.com/fhessel/esp32_https_server <br>
</div>
