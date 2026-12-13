// ************** LCD I2C *************** 
#include <LiquidCrystal_I2C.h> 
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// ************** VARIABLES *************** 
int TEMP_DS18B20; 
int NODE; 
float TEMP_DS18B20_1, TEMP_DS18B20_2; 
long DATA_1; 
long DATA_2; 
long DATA_3; 

// ************** RF433 MHz *************** 
 
#include <RCSwitch.h> 
RCSwitch RF433Mhz = RCSwitch(); 
int BITS(unsigned long num, int x, int y) { 
  return (((1 << x) - 1) & (num >> (y - 1))); 
} 

// ************** WIFI *************** 
#include <ESP8266WiFi.h> 
#include <ESP8266WebServer.h> 
#include <Wire.h> 
int W_DS18B20_1, W_DS18B20_2; 
const char* ssid = "WIFI"; 
const char* password = "WIFI_PASSWORD"; 
ESP8266WebServer server(80);

void handler_root() { 
  String Doc1 = "<!DOCTYPE HTML><html><head><style>input[type=submit]{background-color: #4CAF50;border: none;color: white;text-align: center"; 
  Doc1 = Doc1 + "padding: 16px 32px;text-decoration: none;margin: 4px 2px;cursor: pointer;}</style></head><body>"; 
  Doc1 = Doc1 + "<h2 style=\"background-color:Black;color: white;text-align: center\"><b>Temperature monitor IoT</b></h2>"; 
  Doc1 = Doc1 + "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\"/><link rel=\"stylesheet\" href=\"https://www.w3schools.com/lib/w3.css\"/>"; 
  Doc1 = Doc1 + "<form action=\"TEMP1\" style=\"color:DodgerBlue;border: dotted;text-align: center;\"><h2>NODE 1: " + W_DS18B20_1 + "C°</h2></br>"; 
  Doc1 = Doc1 + "<input type=\"submit\" value=\"Refresh Temp\"></br></form></br>"; 
  Doc1 = Doc1 + "<form action=\"TEMP2\" style=\"color:DodgerBlue;border: dotted;text-align: center;\"><h2>NODE 2: " + W_DS18B20_2 + "C°</h2></br>"; 
  Doc1 = Doc1 + "<input type=\"submit\" value=\"Refresh Temp\"></br></form></br>"; 
  Doc1 = Doc1 + "</body></html>"; 
  server.send(200, "text/html", Doc1); 
}

void WIFI_TEMP_1() { 
  W_DS18B20_1 = TEMP_DS18B20_1; 
  handler_root(); 
} 

void WIFI_TEMP_2() { 
  W_DS18B20_2 = TEMP_DS18B20_2; 
  handler_root(); 
} 

// ************** WIFI CONFIG *************** 
void WIFICONFIG() { 
  Serial.begin(9600); 
  delay(50); 
  WiFi.begin(ssid, password); 
  Serial.println("Connecting..."); 
  while (WiFi.status() != WL_CONNECTED) { 
    delay(100); 
  } 
  Serial.print("Successfully connected to WiFi "); 
  Serial.println(ssid);
  Serial.print("IP: "); 
  Serial.println(WiFi.localIP()); 
  server.on("/", handler_root); 
  server.on("/TEMP1", WIFI_TEMP_1); 
  server.on("/TEMP2", WIFI_TEMP_2); 
  server.begin(); 
  Serial.println("Server started"); 
}

// ************** SETUP *************** 
void setup(void) { 
  WIFICONFIG(); 
  RF433Mhz.enableReceive(D4); 
  lcd.begin(16, 2); 
  lcd.init(); 
  lcd.clear(); 
  lcd.backlight(); 
}

void loop(void) { 
  if (RF433Mhz.available()) { 
    unsigned long DATA = RF433Mhz.getReceivedValue(); 
    NODE = BITS(DATA, 2, 18); 
    Serial.println(NODE); 
    switch (NODE) { 
      case 1: 
        DATA_1 = DATA; 
        TEMP_DS18B20 = BITS(DATA_1, 10, 1); 
        if (TEMP_DS18B20 == 0) { 
          Serial.println("No Signal"); 
        } else { 
          TEMP_DS18B20_1 = (float)TEMP_DS18B20 / 16.0; 
          Serial.println(TEMP_DS18B20_1); 
          lcd.setCursor(0, 0); lcd.print("NODE 1: "); lcd.print(TEMP_DS18B20_1); 
        } 
        break; 
      case 2: 
        DATA_2 = DATA; 
        TEMP_DS18B20 = BITS(DATA_2, 10, 1); 
        if (TEMP_DS18B20 == 0) { 
          Serial.println("No Signal"); 
        } else { 
          TEMP_DS18B20_2 = (float)TEMP_DS18B20 / 16.0; 
          Serial.println(TEMP_DS18B20_2); 
          lcd.setCursor(0, 1); lcd.print("NODE 2: "); 
          lcd.print(TEMP_DS18B20_2); 
        } 
        break; 
    } 
    RF433Mhz.resetAvailable(); 
  } 
  server.handleClient(); 
}