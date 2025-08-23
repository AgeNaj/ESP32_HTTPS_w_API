/**
   Example for the WT32_ETH01 HTTP(S) Webserver

   IMPORTANT NOTE:
   To run this script, your need to
    1) Make sure to have certificate data available. You will find a
       shell script (create_cert.sh) and instructions to do so in the library folder
       under extras/

   This script will install an HTTP Server on port 80 and an HTTPS server
   on port 443 of your WT32_ETH01 with the following functionalities:
    - Show simple page on web server root
    - 404 for everything else

   The comments in this script focus on making both protocols available,
   for setting up the server itself, see Static-Page.
*/

// Include certificate data (see note above)
#include "cert.h"
#include "private_key.h"

// For WT32_ETH01
#define DEBUG_ETHERNET_WEBSERVER_PORT       Serial
// Debug Level from 0 to 4
#define _ETHERNET_WEBSERVER_LOGLEVEL_       3

// Important to be defined BEFORE including ETH.h for ETH.begin() to work.
#ifndef ETH_PHY_TYPE
#define ETH_PHY_TYPE  ETH_PHY_LAN8720
#define ETH_PHY_ADDR  0
#define ETH_PHY_MDC   23
#define ETH_PHY_MDIO  18
#define ETH_PHY_POWER -1
#define ETH_TYPE      ETH_PHY_LAN8720
#define ETH_CLK_MODE  ETH_CLOCK_GPIO0_IN
#endif

#include <ETH.h>
#include <WebServer_WT32_ETH01.h>
#include <Adafruit_NeoPixel.h>

// Select the IP address according to your local network
IPAddress myIP(172, 16, 0, 25); // Set your Static IP address 
IPAddress myGW(172, 16, 0, 1); // Set your Gateway IP address
IPAddress mySN(255, 255, 255, 0); // Set the default gateway
IPAddress myDNS(192, 168, 0, 123); //Set the DNS server

//Declare variables
char crit1ON[64];
char crit1OFF[64];
bool ledstate1 = 0;

char crit2ON[64];
char crit2OFF[64];
bool ledstate2 = 0;

char crit3ON[64];
char crit3OFF[64];
bool ledstate3 = 0;

//Pump
char pumpON[64];
char pumpOFF[64];
bool pumpstate = 0;

//Define LED Strips
#define PIN_WS2812B_33 33  // The ESP32 pin GPIO33 connected to WS2812B
#define PIN_WS2812B_32 32  // The ESP32 pin GPIO32 connected to WS2812B
#define PIN_WS2812B_4 4  // The ESP32 pin GPIO4 connected to WS2812B
#define NUM_PIXELS 30
Adafruit_NeoPixel ws2812b_33(NUM_PIXELS, PIN_WS2812B_33, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel ws2812b_32(NUM_PIXELS, PIN_WS2812B_32, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel ws2812b_4(NUM_PIXELS, PIN_WS2812B_4, NEO_GRB + NEO_KHZ800);

// ==========================================
// API keys
// ==========================================
const char crit1Key[64] = "e2024259-a6bb-4d59-ac80-54d29b431403"; // For LED 1
const char crit2Key[64] = "5509fce5-c4be-4d67-bbbf-008c6c1601e5"; // For LED 2
const char crit3Key[64] = "93532ab4-bb8c-421b-bfed-edd92c52d052"; // For LED 3
const char pumpKey[64] = "7721fdf4-1d03-4469-9109-61a9c193d53e"; // For Pump

// Define HTTP-Header names to store user name after authentication
#define HEADER_USERNAME "X-USERNAME"

//Set username and password
const char* username = "admin";
const char* password = "K!nd0fS3keRP@z$wurD";

//Initialize
// Includes for the server; provides both HTTPServer and HTTPSServer
#include <HTTPS_Server_Generic.h>

// The HTTPS Server comes in a separate namespace. For easier use, include it here.
using namespace httpsserver;

// Declare SSL certificates; files should be in the same dir as the .ino. Ensure the filenames are accurate
SSLCert cert = SSLCert(
                 pubkey_der, pubkey_der_len,
                 __prikey_der, __prikey_der_len
               );

// Create the HTTPSServer with the declared certificate
HTTPSServer secureServer = HTTPSServer(&cert);

// Create an HTTPServer for unencrypted traffic
//HTTPServer insecureServer = HTTPServer();

// Function to toggle LED 1 (for API calls and web interface)
void function1(bool state) {
  if (state) {
    digitalWrite(32, HIGH); // HIGH turns the LED ON
    ledstate1 = 1;
  } else {
    digitalWrite(32, LOW); // LOW turns the LED OFF
    ledstate1 = 0;
  }
  //Serial.print("LED 1 State: ");
  //Serial.println(state ? "ON" : "OFF");
}

void function2(bool state) {
  if (state) {
    digitalWrite(33, HIGH); // HIGH turns the LED ON
    ledstate2 = 1;
  } else {
    digitalWrite(33, LOW); // LOW turns the LED OFF
    ledstate2 = 0;
  }
  //Serial.print("LED 2 State: ");
  //Serial.println(state ? "ON" : "OFF");
}

void function3(bool state) {
  if (state) {
    // LED ON
    digitalWrite(4, HIGH); // HIGH turns the LED ON
    ledstate3 = 1;
  } else {
    digitalWrite(4, LOW); // LOW turns the LED OFF
    ledstate3 = 0;
  }
  //Serial.print("LED 3 State: ");
  //Serial.println(state ? "ON" : "OFF");
}

// Function to toggle pump
void pumpfunction(bool state) {
  if (state) {
    digitalWrite(14, HIGH); // HIGH turns the PUMP ON
    pumpstate = 1;
  } else {
    digitalWrite(14, LOW); // LOW turns the PUMP OFF
    pumpstate = 0;
  }
  //Serial.print("LED 3 State: ");
  //Serial.print("Pump State: ");
  //Serial.println(state ? "ON" : "OFF");
}

//LED Tasks
void ledontask_32(void* parameters){
  //Control the LEDs
  while (true) {
     if (ledstate1 == 1) {
      ws2812b_32.clear();  // set all pixel colors to 'off'. It only takes effect if pixels.show() is called
      ws2812b_32.setBrightness(75); // a value from 0 to 255
      // turn pixels on one-by-one with delay between each pixel
        for (int pixel = 0; pixel < NUM_PIXELS; pixel++) {         // for each pixel
          ws2812b_32.setPixelColor(pixel, ws2812b_32.Color(255, 0, 0));  // it only takes effect if pixels.show() is called 
          ws2812b_32.show();                                          // update to the WS2812B Led Strip
          delay(50);  // 50ms pause between each pixel
          }
      }
    else {
      // turn off all pixels for one seconds
      ws2812b_32.clear();
      ws2812b_32.show();  // update to the WS2812B Led Strip
    } 

   // Yield to allow other tasks to run (important for web server to function)
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

void ledontask_33(void* parameters){
  //Control the LEDs
  while (true) {
    if (ledstate2 == 1) {
      ws2812b_33.clear();  // set all pixel colors to 'off'. It only takes effect if pixels.show() is called
      ws2812b_33.setBrightness(75); // a value from 0 to 255
      // turn pixels on one-by-one with delay between each pixel
        for (int pixel = 0; pixel < NUM_PIXELS; pixel++) {         // for each pixel
          ws2812b_33.setPixelColor(pixel, ws2812b_33.Color(0, 255, 0));  // it only takes effect if pixels.show() is called 
          ws2812b_33.show();                                          // update to the WS2812B Led Strip
          delay(50);  // 50ms pause between each pixel
          }
      }
    else {
      // turn off all pixels for one seconds
      ws2812b_33.clear();
      ws2812b_33.show();  // update to the WS2812B Led Strip
    }
   // Yield to allow other tasks to run (important for web server to function)
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

void ledontask_4(void* parameters){
  //Control the LEDs
  while (true) {
     if (ledstate3 == 1) {
      ws2812b_4.clear();  // set all pixel colors to 'off'. It only takes effect if pixels.show() is called
      ws2812b_4.setBrightness(75); // a value from 0 to 255
      // turn pixels on one-by-one with delay between each pixel
        for (int pixel = 0; pixel < NUM_PIXELS; pixel++) {         // for each pixel
          ws2812b_4.setPixelColor(pixel, ws2812b_4.Color(0, 0, 255));  // it only takes effect if pixels.show() is called 
          ws2812b_4.show();                                          // update to the WS2812B Led Strip
          delay(50);  // 50ms pause between each pixel
          }
      }
    else {
      // turn off all pixels for one seconds
      ws2812b_4.clear();
      ws2812b_4.show();  // update to the WS2812B Led Strip
    } 

   // Yield to allow other tasks to run (important for web server to function)
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

//void apiofftask(void){
  //Control the LEDs
//    ws2812b.clear();
//    ws2812b.show();  // update to the WS2812B Led Strip
//}

// Define your route handlers with authentication
void handleRootWithAuth(HTTPRequest * req, HTTPResponse * res) {
  middlewareAuthentication(req, res, [&]() {
    // If authentication passes, call the original root handler
    handleRoot(req, res);
  });
}

void handleSubmitWithAuth(HTTPRequest * req, HTTPResponse * res) {
  middlewareAuthentication(req, res, [&]() {
    // If authentication passes, call the original submit handler
    handleSubmit(req, res);
  });
}

void handleUpdateWithAuth(HTTPRequest * req, HTTPResponse * res) {
  middlewareAuthentication(req, res, [&]() {
    // If authentication passes, call the original update handler
    handleUpdate(req, res);
  });
}

void serverTask(void *params)
{
  // In the separate task we first do everything that we would have done in the
  // setup() function, if we would run the server synchronously.
  // Note: The second task has its own stack, so you need to think about where
  // you create the server's resources and how to make sure that the server
  // can access everything it needs to access. Also make sure that concurrent
  // access is no problem in your sketch or implement countermeasures like locks
  // or mutexes.

  // Create nodes
  //Serves the web page
  ResourceNode * nodeRoot    = new ResourceNode("/", "GET", &handleRootWithAuth);
  //ResourceNode * nodeRoot    = new ResourceNode("/", "GET", &handleRoot);
  ResourceNode * nodeSubmit = new ResourceNode("/submit", "POST", &handleSubmitWithAuth);
  //ResourceNode * nodeSubmit = new ResourceNode("/submit", "POST", &handleSubmit); // POST method for form submissions
  //Handles web page updates
  ResourceNode * nodeUpdate = new ResourceNode("/update", "GET", &handleUpdateWithAuth);
  //ResourceNode * nodeUpdate = new ResourceNode("/update", "GET", &handleUpdate);
  //Handles API Calls
  ResourceNode * nodeApi = new ResourceNode("/api/*", "GET", &handleApiRequest); 
  //Handles page not found
  ResourceNode * node404     = new ResourceNode("", "GET", &handle404);
  ResourceNode * nodeGetState = new ResourceNode("/getState", "GET", &handleGetState);

  // Add nodes to the server
  secureServer.registerNode(nodeRoot);
  secureServer.registerNode(nodeSubmit);
  secureServer.registerNode(nodeApi);
  secureServer.registerNode(nodeGetState);
  secureServer.setDefaultNode(node404);
  secureServer.registerNode(nodeUpdate);

  Serial.println("Starting server...");
  secureServer.start();

  if (secureServer.isRunning())
  {
    Serial.println("Server ready.");

    // "loop()" function of the separate task
    while (true)
    {
      // This call will let the server do its work
      secureServer.loop();

      // Other code would go here...
      //delay(1);
      yield();
    }
  }
}

void handleRoot(HTTPRequest * req, HTTPResponse * res)
{
  res->setHeader("Content-Type", "text/html");
  res->setHeader("Access-Control-Allow-Origin", "*");
  res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  res->setHeader("Access-Control-Allow-Headers", "Content-Type");

  String page = "<!DOCTYPE html>";
  page += "<html>";
  page += "<head>";
  page += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0 maximum-scale=2.5, user-scalable=1\">";
  page += "<title>PCDC Infrastructure Controller</title>";
  page += "<body style='background-color:white;' onload='myFunction()'>";
  page += "<style>";
  page += "table, th, td, tr {border: 1px solid black;}";
  page += ".switch {position: relative; display: inline-block; width: 120px; height: 68px}";
  page += ".switch input {display: none}";
  page += ".slider {position: absolute; top: 0; left: 0; right: 0; bottom: 0; background-color: green; border-radius: 34px}";
  page += ".slider:before {position: absolute; content: ''; height: 52px; width: 52px; left: 8px; bottom: 8px; background-color: #fff; -webkit-transition: .4s; transition: .4s; border-radius: 34px}";
  page += "input:checked+.slider {background-color: #b30000}";
  page += "input:checked+.slider:before {-webkit-transform: translateX(52px); -ms-transform: translateX(52px); transform: translateX(52px)}";
  page += "</style>";
  page += "</head>";
  page += "<body>";
  page += "<h1 style='color:black'>Palmetto Crossing Department of Commerce Critical Utility Controls</h1>";
  page += "%IOBUTTONS%";

  // Process the I/O buttons and replace %IOBUTTONS%
  String buttons = processor("IOBUTTONS");
  //Serial.println(buttons);  // Debugging: Print the generated buttons to the serial monitor
  page.replace("%IOBUTTONS%", buttons);

  page += "<script>function toggleCheckbox(element) {";
  page += "var xhr = new XMLHttpRequest();";
  page += "if(element.checked){ xhr.open('GET', '/update?output=' + element.id + '&state=0', true); }";
  page += "else { xhr.open('GET', '/update?output=' + element.id + '&state=1', true); }";
  page += "xhr.send();";
  page += "}";
  // page += "setTimeout(function(){ location.reload(); }, 3000);";
  page += "</script>";

  //pump toggle code
  page += "<script>function pumptoggleCheckbox(element) {";
  page += "var xhr = new XMLHttpRequest();";
  page += "if(element.checked){ xhr.open('GET', '/update?output=' + element.id + '&state=0', true); }";
  page += "else { xhr.open('GET', '/update?output=' + element.id + '&state=1', true); }";
  page += "xhr.send();";
  page += "}";
  page += "</script>";

  page += "<p>The server has been running for ";
  page += (int)(millis() / 1000);
  page += " seconds.</p>";
  page += "</body>";
  page += "</html>";

 // Serial.println(page);

  // Send the final page to the client
  res->println(page);
}

 String processor(const String& var){
  //Serial.println(var);
  if(var == "IOBUTTONS"){
    String buttons = "";
    buttons += "<h4>Potable Water System</h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"14\" " + highoutputState(14) + "><span class=\"slider\"></span></label>";
    buttons += "<h4>Power Grid 1</h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"32\" " + LED32outputState(32) + "><span class=\"slider\"></span></label>";
    buttons += "<h4>Power Grid 2</h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"33\" " + LED33outputState(33) + "><span class=\"slider\"></span></label>";
    buttons += "<h4>Power Grid 3</h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"4\" " + LED4outputState(4) + "><span class=\"slider\"></span></label>";
    return buttons;
  }
  if(var == "pumpapi"){
    String pumpstat = "";
    int state = 0;
    state = digitalRead(14);
    if(state == HIGH){  
      pumpstat += "<p>On</p>";
      return pumpstat; //IO Off
      }
    else {
      pumpstat += "<p>Off</p>";
      return pumpstat; //IO Off
      }
    //Serial.print("Pump state: ");
    //Serial.println(state);
    }
  if(var == "crit1api"){
    String crit1stat = "";
    if (ledstate1 == 1){
      crit1stat += "<p>On</p>";
      return crit1stat; //IO Off
      }
    else {
      crit1stat += "<p>Off</p>";
      return crit1stat; //IO Off
      }
    }
  if(var == "crit2api"){
    String crit2stat = "";
    if (ledstate2 == 1){
      crit2stat += "<p>On</p>";
      return crit2stat; //IO Off
      }
    else {
      crit2stat += "<p>Off</p>";
      return crit2stat; //IO Off
      }
    }
   if(var == "crit3api"){
    String crit3stat = "";
    if (ledstate3 == 1){
      crit3stat += "<p>On</p>";
      return crit3stat; //IO Off
      }
    else {
      crit3stat += "<p>Off</p>";
      return crit3stat; //IO Off
      }
    }   
  return String();
}

String lowoutputState(int output){
    if(digitalRead(output)){
      //Serial.print("Output is set to checked; IO should be off");
      return "checked"; //IO Off
      }
    else {
      //Serial.print("Output is set to NOT checked; IO should be on");
      return ""; //IO On
      }
  }

String highoutputState(int output){
    if(digitalRead(output)){
      return ""; //IO Off
      }
    else {
      return "checked"; //IO On
      }
  }

String LED32outputState(int output){
    Serial.println("LED 1 State: " + String(ledstate1)); // Debugging
    if(ledstate1 == 1){
      return ""; //IO Off
      }
    else {
      return "checked";
      }
  }
 
String LED33outputState(int output){
    Serial.println("LED 2 State: " + String(ledstate2)); // Debugging
    if(ledstate2 == 1){
      return ""; //IO Off
      }
    else {
      return "checked";
      }
  }

String LED4outputState(int output){
    Serial.println("LED 3 State: " + String(ledstate3)); // Debugging
    if(ledstate3 == 1){
      return ""; //IO Off
      }
    else {
      return "checked";
      }
  }

//String LEDoutputState(int output){
//    if(output == 4){
//      Serial.println("LED 3 State: " + String(ledstate3)); // Debugging
//      if(ledstate3 == 1){
//        return ""; //IO Off
//      }
//      }
//    else if(output == 32){
//     Serial.println("LED 1 State: " + String(ledstate1)); // Debugging
//      if(ledstate1 == 1){
//        return "checked"; //IO Off
//        }
//      }
//     else if(output == 33){
//      Serial.println("LED 2 State: " + String(ledstate2)); // Debugging
//      if(ledstate2 == 1){
//      return ""; //IO Off
//        }
//      }   
//    else {
//      //Serial.print("Output is set to NOT checked; IO should be on");
//      //return "checked"; //IO On
//      return "";
//      }
//  }


// ==========================================
// Web Page Functions
// ==========================================
void handleUpdate(HTTPRequest * req, HTTPResponse * res)
{
  //Log function start time
  unsigned long startTime = millis(); // Record start time
  
  //Set variables
  std::string output = "";
  std::string state = "";

 httpsserver::ResourceParameters* params = req->getParams();
 if (params) {
    // Check if the 'output' query parameter is set
    if (params->isQueryParameterSet("output")) {
      // Retrieve the value of the 'apiKey' query parameter
      params->getQueryParameter("output", output);
    }
// Check if the 'state' query parameter is set
    if (params->isQueryParameterSet("state")) {
      // Retrieve the value of the 'apiKey' query parameter
      params->getQueryParameter("state", state);
    }
  }

  //Serial.print("Output pin: ");
  //Serial.println(output.c_str());

  //Serial.print("Output state: ");
  //Serial.println(state.c_str());

  if (output == "32") {
    function1(state == "1" ? true : false);
  } else if (output == "33") {
    function2(state == "1" ? true : false);
  } else if (output == "4") {
    function3(state == "1" ? true : false);  
  } else if (output == "14") {
    pumpfunction(state == "1" ? true : false);
  }

  else {
    res->setStatusCode(400);  // Bad Request if invalid output pin
    res->setHeader("Content-Type", "text/plain");
    res->setHeader("Access-Control-Allow-Origin", "*");
    res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    res->setHeader("Access-Control-Allow-Headers", "Content-Type");
    res->println("Invalid 'output' parameter.");
    return;
  }
  // Send a simple response back
  res->setHeader("Content-Type", "text/plain");
  res->setHeader("Access-Control-Allow-Origin", "*");
  res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  res->setHeader("Access-Control-Allow-Headers", "Content-Type");
  res->println("LED toggled");

// Record end time and print processing time
  unsigned long endTime = millis();
  unsigned long processingTime = endTime - startTime;
  Serial.print("Request processed in: ");
  Serial.print(processingTime);
  Serial.println(" ms");

}

void handleGetState(HTTPRequest *req, HTTPResponse *res) {
  res->setStatusCode(200);
  res->setHeader("Content-Type", "application/json");
  res->println("{");
  res->println("\"crit1\": " + String(ledstate1 ? "true" : "false") + ",");
  res->println("\"crit2\": " + String(ledstate2 ? "true" : "false") + ",");
  res->println("\"crit3\": " + String(ledstate3 ? "true" : "false") + ",");
  res->println("\"pump\": " + String(pumpstate ? "true" : "false"));
  res->println("}");
}

// ==========================================
// Page not Found Function
// ==========================================
void handle404(HTTPRequest * req, HTTPResponse * res)
{
  req->discardRequestBody();
  res->setStatusCode(404);
  res->setStatusText("Not Found");
  res->setHeader("Content-Type", "text/html");
  res->setHeader("Access-Control-Allow-Origin", "*");
  res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  res->setHeader("Access-Control-Allow-Headers", "Content-Type");
  res->println("<!DOCTYPE html>");
  res->println("<html>");
  res->println("<head><title>Not Found</title></head>");
  res->println("<body><h1>404 Not Found</h1><p>The requested resource was not found on this server.</p></body>");
  res->println("</html>");
}

void handleSubmit(HTTPRequest *req, HTTPResponse *res)
{
  // Get the request data as a std::string
  std::string requestDataStd = req->getRequestString();

  // Convert the std::string to an Arduino String
  String requestData = String(requestDataStd.c_str());

  //Serial.print("Data requested: ");
  //Serial.println(requestData);  

  // Check for parameters in the query string (e.g., "crit1On" or "crit1Off")
  if (requestData.indexOf("crit1ON") >= 0) {
    function1(true); // Turn LED 1 on
  }
  else if (requestData.indexOf("crit1OFF") >= 0) {
    function1(false); // Turn LED 1 off
  }
  else if (requestData.indexOf("crit2ON") >= 0) {
    function2(true); // Turn LED 2 on
  }
  else if (requestData.indexOf("crit2OFF") >= 0) {
    function2(false); // Turn LED 2 off
  }
  else if (requestData.indexOf("crit3ON") >= 0) {
    function3(true); // Turn LED 3 on
  }
  else if (requestData.indexOf("crit3OFF") >= 0) {
    function3(false); // Turn LED 3 off
  }
  //else if (requestData.indexOf("button3ON") >= 0) {
  else if (requestData.indexOf("pumpON") >= 0) {
    pumpfunction(true); // Turn Pump (pump) on
  }
  //else if (requestData.indexOf("button3OFF") >= 0) {
  else if (requestData.indexOf("pumpOFF") >= 0) {  
    pumpfunction(false); // Turn Pump (pump) off
  }

  // Send a response page
  //res->setStatusCode(200);
  //res->setHeader("Content-Type", "text/html");
  //res->println("<!DOCTYPE html>");
  //res->println("<html>");
  //res->println("<head><title>Button Pressed</title></head>");
  //res->println("<body><h1>Button Pressed</h1></body>");
  //res->println("</html>");
}

// ==========================================
// API Functions
// ==========================================
void sendInvalidAPIKeyResponse(HTTPRequest *req, HTTPResponse *res) {
  res->setStatusCode(403);
  res->setStatusText("Forbidden");
  res->setHeader("Content-Type", "text/html");
  res->setHeader("Access-Control-Allow-Origin", "*");
  res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  res->setHeader("Access-Control-Allow-Headers", "Content-Type");
  res->println("<!DOCTYPE html>");
  res->println("<html>");
  res->println("<head><title>Invalid API Key</title></head>");
  res->println("<body><h1>Invalid API key.</h1></body>");
  res->println("</html>");
}

void handleApiRequest(HTTPRequest *req, HTTPResponse *res) {
  // Get the requested full URL or path
  std::string requestUrl = req->getRequestString();
  
  //Store URL path as a string
  String path = String(requestUrl.c_str()); // Convert std::string to Arduino String if needed
  
  //Parse the path string before the '?';  this isolates the api call from the key
  int queryIndex = path.indexOf('?');
  // If a '?' is found, take only the part before it
  if (queryIndex != -1) {
    path = path.substring(0, queryIndex);
  }

  // Print the requested path for debugging
  //Serial.print("Path requested: ");
  //Serial.println(path);  

  std::string apiKeyReceived = "";

  // Access the query parameters from ResourceParameters
  httpsserver::ResourceParameters* params = req->getParams();

if (path == "/api/pumpSTATUS") {  
      //res->setStatusCode(200);
      //res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      String pumppage = "<!DOCTYPE html>";
      pumppage += "<html>";
      pumppage += "<head><title>Pump Status</title></head>";
      pumppage += "<body>";
      pumppage += "%pumpapi%";
      String pumpstat = processor("pumpapi");
      pumppage.replace("%pumpapi%", pumpstat);
      pumppage += "</body>";
      pumppage += "</html>";
      //Serial.println(pumppage);
      res->println(pumppage);
      return;
  }

if (path == "/api/crit1STATUS") {  
      //res->setStatusCode(200);
      //res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      String crit1page = "<!DOCTYPE html>";
      crit1page += "<html>";
      crit1page += "<head><title>Critical Power Circuit 1 Status</title></head>";
      crit1page += "<body>";
      crit1page += "%crit1api%";
      String crit1stat = processor("crit1api");
      crit1page.replace("%crit1api%", crit1stat);
      crit1page += "</body>";
      crit1page += "</html>";
      //Serial.println(crit1page);
      res->println(crit1page);
      return;
  }

if (path == "/api/crit2STATUS") {  
      //res->setStatusCode(200);
      //res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      String crit2page = "<!DOCTYPE html>";
      crit2page += "<html>";
      crit2page += "<head><title>Critical Power Circuit 2 Status</title></head>";
      crit2page += "<body>";
      crit2page += "%crit2api%";
      String crit2stat = processor("crit2api");
      crit2page.replace("%crit2api%", crit2stat);
      crit2page += "</body>";
      crit2page += "</html>";
      //Serial.println(crit2page);
      res->println(crit2page);
      return;
  }

if (path == "/api/crit3STATUS") {  
      //res->setStatusCode(200);
      //res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      String crit3page = "<!DOCTYPE html>";
      crit3page += "<html>";
      crit3page += "<head><title>Critical Power Circuit 3 Status</title></head>";
      crit3page += "<body>";
      crit3page += "%crit3api%";
      String crit3stat = processor("crit3api");
      crit3page.replace("%crit3api%", crit3stat);
      crit3page += "</body>";
      crit3page += "</html>";
      //Serial.println(crit3page);
      res->println(crit3page);
      return;
  }

  if (params) {
    // Check if the 'apiKey' query parameter is set
    if (params->isQueryParameterSet("apiKey")) {
      // Retrieve the value of the 'apiKey' query parameter
      params->getQueryParameter("apiKey", apiKeyReceived);
      
      // Print the received API key for debugging
      //Serial.print("Received API Key: ");
      //Serial.println(apiKeyReceived.c_str());
    } else {
      // If API key is not found, send a Forbidden response
      res->setStatusCode(403);
      res->setStatusText("Forbidden");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>API key not presented</title></head>");
      res->println("<body><h1>Forbidden: API key not presented.</h1></body>");
      res->println("</html>");
      return;
    }
  }
  else {
    res->setStatusCode(403);
    res->setStatusText("Not Found");
    res->setHeader("Content-Type", "text/html");
    res->setHeader("Access-Control-Allow-Origin", "*");
    res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    res->setHeader("Access-Control-Allow-Headers", "Content-Type");
    res->println("<!DOCTYPE html>");
    res->println("<html>");
    res->println("<head><title>API key not presented</title></head>");
    res->println("<body><h1>Forbidden: API key not presented.</h1></body>");
    res->println("</html>");
    return;
  }
// Crit 1 API functions
  if (path == "/api/crit1ON") {
    if (apiKeyReceived != crit1Key) {
      sendInvalidAPIKeyResponse(req, res);
      return;
    } else {
      function1(true);  // Turn on LED 1
      res->setStatusCode(200);
      res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>Success</title></head>");
      res->println("<body><h1>Critical Power Circuit 1 ON triggered by API.</h1></body>");
      res->println("</html>");
      return;
    }
  }

  if (path == "/api/crit1OFF") {
    if (apiKeyReceived != crit1Key) {
      sendInvalidAPIKeyResponse(req, res);
      return;
    } else {
      function1(false);  // Turn off LED 1
      res->setStatusCode(200);
      res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>Success</title></head>");
      res->println("<body><h1>Critical Power Circuit 1 OFF triggered by API.</h1></body>");
      res->println("</html>");
      return;
    }
  }

  // Crit 2 API functions
  if (path == "/api/crit2ON") {
    if (apiKeyReceived != crit2Key) {
      sendInvalidAPIKeyResponse(req, res);
      return;
    } else {
      function2(true);  // Turn on LED 2
      res->setStatusCode(200);
      res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>Success</title></head>");
      res->println("<body><h1>Critical Power Circuit 2 ON triggered by API.</h1></body>");
      res->println("</html>");
      return;
    }
  }

  if (path == "/api/crit2OFF") {
    if (apiKeyReceived != crit2Key) {
      sendInvalidAPIKeyResponse(req, res);
      return;
    } else {
      function2(false);  // Turn off LED 2
      res->setStatusCode(200);
      res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>Success</title></head>");
      res->println("<body><h1>Critical Power Circuit 2 OFF triggered by API.</h1></body>");
      res->println("</html>");
      return;
    }
  }

  // Crit 3 API functions
  if (path == "/api/crit3ON") {
    if (apiKeyReceived != crit3Key) {
      sendInvalidAPIKeyResponse(req, res);
      return;
    } else {
      function3(true);  // Turn on LED 2
      res->setStatusCode(200);
      res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>Success</title></head>");
      res->println("<body><h1>Critical Power Circuit 3 ON triggered by API.</h1></body>");
      res->println("</html>");
      return;
    }
  }

  if (path == "/api/crit3OFF") {
    if (apiKeyReceived != crit3Key) {
      sendInvalidAPIKeyResponse(req, res);
      return;
    } else {
      function2(false);  // Turn off LED 3
      res->setStatusCode(200);
      res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>Success</title></head>");
      res->println("<body><h1>Critical Power Circuit 3 OFF triggered by API.</h1></body>");
      res->println("</html>");
      return;
    }
  }

  // Pump API functions
  if (path == "/api/pumpON") {  
    if (apiKeyReceived != pumpKey) {
      sendInvalidAPIKeyResponse(req, res);
      return;
    } else {
      pumpfunction(true);  // Turn on LED 3
      res->setStatusCode(200);
      res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>Success</title></head>");
      res->println("<body><h1>Water Pump ON triggered by API.</h1></body>");
      res->println("</html>");
      return;
    }
  }

  if (path == "/api/pumpOFF") {  
    if (apiKeyReceived != pumpKey) {
      sendInvalidAPIKeyResponse(req, res);
      return;
    } else {
      pumpfunction(false);  // Turn off LED 3
      res->setStatusCode(200);
      res->setStatusText("OK");
      res->setHeader("Content-Type", "text/html");
      res->setHeader("Access-Control-Allow-Origin", "*");
      res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
      res->setHeader("Access-Control-Allow-Headers", "Content-Type");
      res->println("<!DOCTYPE html>");
      res->println("<html>");
      res->println("<head><title>Success</title></head>");
      res->println("<body><h1>Water Pump OFF triggered by API.</h1></body>");
      res->println("</html>");
      return;
    }
  }

  // If no valid API call matches, send a 403 Forbidden response
  res->setStatusCode(403);
  res->setStatusText("Forbidden");
  res->setHeader("Content-Type", "text/html");
  res->setHeader("Access-Control-Allow-Origin", "*");
  res->setHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  res->setHeader("Access-Control-Allow-Headers", "Content-Type");
  res->println("<!DOCTYPE html>");
  res->println("<html>");
  res->println("<head><title>Invalid API Call</title></head>");
  res->println("<body><h1>Invalid API call.</h1></body>");
  res->println("</html>");
}

// Authentication middleware
void middlewareAuthentication(HTTPRequest * req, HTTPResponse * res, std::function<void()> next) {
  // Get login information from the Basic Auth header
  std::string reqUsername = req->getBasicAuthUser();
  std::string reqPassword = req->getBasicAuthPassword();

  // Check if user has provided login credentials
  if (reqUsername.empty() || reqPassword.empty()) {
    // If credentials are missing, return 401 Unauthorized and request credentials
    res->setStatusCode(401);
    res->setStatusText("Unauthorized");
    res->setHeader("Content-Type", "text/plain");
    res->setHeader("WWW-Authenticate", "Basic realm=\"ESP32 privileged area\"");
    res->println("401 Unauthorized. Please enter valid credentials.");
    return;  // Don't allow access without credentials
  }

  // Check if the provided credentials are valid
  if (reqUsername == username && reqPassword == password) {
    next();  // Credentials are valid, continue to the requested page
  } else {
    // If credentials are invalid, return 401 Unauthorized
    res->setStatusCode(401);
    res->setStatusText("Unauthorized");
    res->setHeader("Content-Type", "text/plain");
    res->setHeader("WWW-Authenticate", "Basic realm=\"ESP32 privileged area\"");
    res->println("401 Unauthorized. Invalid credentials.");
  }
}

void setup()
{
  // For logging
  Serial.begin(115200);
  while (!Serial && millis() < 5000);

  ///////////////////////////////////
  Serial.print("\nStarting HTTPS-and-HTTP on " + String(ARDUINO_BOARD));
  Serial.println(" with " + String(SHIELD_TYPE));
  Serial.println(WEBSERVER_WT32_ETH01_VERSION);
  Serial.println(HTTPS_SERVER_GENERIC_VERSION);
  ///////////////////////////////////

  // Print the certificate data lengths
  //Serial.print("Public key length: ");
  //Serial.println(pubkey_der_len);

  //Serial.print("Private key length: ");
  //Serial.println(__prikey_der_len);

//Serial.println("Certificate Content: ");
//for (int i = 0; i < pubkey_der_len; i++) {
    //Serial.print(pubkey_der[i], HEX);
//}
//Serial.println();

//Serial.println("Private Key Content: ");
//for (int i = 0; i < __prikey_der_len; i++) {
    //Serial.print(__prikey_der[i], HEX);
//}
//Serial.println();
//Serial.print("Free heap: ");
//Serial.println(ESP.getFreeHeap());

  // To be called before ETH.begin()
  WT32_ETH01_onEvent();

  ETH.begin();

  ETH.config(myIP, myGW, mySN, myDNS);

 // initialize WS2812B strips object (REQUIRED)
  ws2812b_33.begin();
  ws2812b_32.begin();
  ws2812b_4.begin();
  //WT32_ETH01_waitForConnect();
  while (!ETH.linkSpeed()) 
    {
      delay(500);
      Serial.print("No network connection.");
    }

  //Set pins
  pinMode(14, OUTPUT);
  digitalWrite(14,LOW);

  pinMode(32, OUTPUT);
  digitalWrite(32,HIGH);

  pinMode(33, OUTPUT);
  digitalWrite(33,HIGH);

  pinMode(4, OUTPUT);
  digitalWrite(4,HIGH);
  ///////////////////////////////////

  Serial.print(F("HTTPS EthernetWebServer is @ IP : "));
  Serial.println(ETH.localIP());

  Serial.print(F("To access, use https://"));
  Serial.println(ETH.localIP());

  ///////////////////////////////////////////////
  // Setup the server as a separate task.
  Serial.println("Creating server task... ");
  // We pass:
  // serverTask - the function that should be run as separate task
  // "https443" - a name for the task (mainly used for logging)
  // 6144       - stack size in byte. If you want up to four clients, you should
  //              not go below 6kB. If your stack is too small, you will encounter
  //              Panic and stack canary exceptions, usually during the call to
  //              SSL_accept.
  xTaskCreatePinnedToCore(serverTask, "https443", 6144, NULL, 1, NULL, ARDUINO_RUNNING_CORE);
  xTaskCreatePinnedToCore(ledontask_33, "ledontask_33", 2048, NULL, 0, NULL, 0);
  xTaskCreatePinnedToCore(ledontask_32, "ledontask_32", 2048, NULL, 0, NULL, 0);
  xTaskCreatePinnedToCore(ledontask_4, "ledontask_4", 2048, NULL, 0, NULL, 0);
}

void loop()
{
  Serial.println("loop()");
  Serial.println();
  Serial.print("Free heap: ");
  Serial.println(ESP.getFreeHeap());
  delay(500);
}
