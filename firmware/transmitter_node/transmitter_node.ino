// **************   LCD   ***************  
#include <LiquidCrystal_I2C.h> 
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// ************** DS18B20 *************** 
#include <OneWire.h> 
#define _INIT_CONV 0x44 
#define _LEC_DS18B20 0xBE 
OneWire DS18B20(4); 
long TEMPERATURE; 
byte ADDRESS_DS18B20[8]; 
float TEMP_DS18B20; 

float READ_DS18B20() { 
  DS18B20.search(ADDRESS_DS18B20); 
  DS18B20.reset(); 
  DS18B20.select(ADDRESS_DS18B20); 
  DS18B20.write(_INIT_CONV, 1); 
  delayMicroseconds(120); 
  DS18B20.reset(); 
  DS18B20.select(ADDRESS_DS18B20); 
  DS18B20.write(_LEC_DS18B20); 
  TEMPERATURE = DS18B20.read(); 
  TEMPERATURE = (DS18B20.read() << 8) + TEMPERATURE; 
  TEMP_DS18B20 = (float)TEMPERATURE / 16.0; 
  return TEMP_DS18B20; 
} 

long HUMIDITY = 0; 

// ************** RF433Mhz ***************  
#include <RCSwitch.h> 
RCSwitch RF433Mhz = RCSwitch(); 
int transmission_interval = 180; 

// Node Number
long NODE = 2; 

// **************  SETUP  *************** 
void setup() { 
  Serial.begin(9600); 
  pinMode(LED_BUILTIN, OUTPUT); 
  pinMode(0, OUTPUT); 
  RF433Mhz.setProtocol(0); 
  RF433Mhz.setRepeatTransmit(6); 
  RF433Mhz.setPulseLength(200); 
  RF433Mhz.enableTransmit(2); 
  lcd.begin(16, 2); 
  lcd.init(); 
  lcd.clear(); 
  lcd.backlight(); 
} 

// **************  LOOP  ***************
void loop() { 
  digitalWrite(LED_BUILTIN, HIGH); 
  delay(200); 
  double l; 
  l = 1 / (double)transmission_interval; 
  double k = (ran_expo(l) * 10); 
  READ_DS18B20(); 
  Serial.print("TEMPERATURE: "); 
  Serial.println(TEMP_DS18B20); 
  lcd.setCursor(0, 0); lcd.print("TEMPERATURE: "); 
  lcd.setCursor(0, 1); lcd.print(TEMP_DS18B20); lcd.print(" "); lcd.print((char)223); lcd.print("C"); 
  unsigned long DATA = 0; 
  DATA = TEMPERATURE + HUMIDITY * 1024 + NODE * 131072; 
  String BINARY_DATA; 
  BINARY_DATA = LONG2BIN(DATA); 
  char BINARY_ARRAY[BINARY_DATA.length() + 1]; 
  BINARY_DATA.toCharArray(BINARY_ARRAY, BINARY_DATA.length() + 1); 
  Serial.println(BINARY_ARRAY); 
  RF433Mhz.send(BINARY_ARRAY); 
  digitalWrite(LED_BUILTIN, LOW); 
  delay(k); 
}

double ran_expo(double lambda) { 
  double u; 
  u = rand() / (RAND_MAX + 1.0); 
  return -log(1 - u) / lambda; 
} 

String LONG2BIN (unsigned long nb) { 
  int i = 18; 
  String bin = ""; 
  while (i >= 0) { 
    if ((nb >> i) & 1) bin = bin + "1"; 
    else bin = bin + "0"; --i; 
  } 
return bin; 
} 