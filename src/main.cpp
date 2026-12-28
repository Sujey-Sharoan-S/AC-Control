#include <Arduino.h>
#include<time.h>
#include<WiFi.h>

// Relay pin definitions
#define Relay_1 27
#define Relay_2 32
#define Relay_3 33
#define Relay_4 5
#define Relay_5 12
#define Relay_6 15
// led pin definitions
#define LED_1 4
#define LED_2 16
#define LED_3 17
#define LED_4 21
#define LED_5 22
#define LED_6 26
//push button pin definitions
#define Button_1 13
#define Button_2 14
#define Button_3 18
#define Button_4 19
#define Button_5 23
#define Button_6 25

bool relay1_state = false;
bool relay2_state = false;
bool relay3_state = false;
bool relay4_state = false;
bool relay5_state = false;
bool relay6_state = false;

const long turn_off_time = 7200000; // 2 hours in milliseconds
const char* ssid = "MaestroSF";
const char* password = "MwbscAP@2027";
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;
const int daylightOffset_sec = 0;
unsigned long previousMillis1 = 0;
unsigned long previousMillis2 = 0;
unsigned long previousMillis3 = 0;
unsigned long previousMillis4 = 0;
unsigned long previousMillis5 = 0;
unsigned long previousMillis6 = 0;

unsigned long lastTimeCheck = 0;
int lastShutoffMinute = -1;

void turnoff();
void time_check();
void wifi_check();

void setup() 

{
  // Initialize pins
  pinMode(Relay_1, OUTPUT);
  pinMode(Relay_2, OUTPUT);
  pinMode(Relay_3, OUTPUT);
  pinMode(Relay_4, OUTPUT);
  pinMode(Relay_5, OUTPUT);
  pinMode(Relay_6, OUTPUT);

  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  pinMode(LED_3, OUTPUT);
  pinMode(LED_4, OUTPUT);
  pinMode(LED_5, OUTPUT);
  pinMode(LED_6, OUTPUT);

  pinMode(Button_1, INPUT_PULLDOWN);
  pinMode(Button_2, INPUT_PULLDOWN);
  pinMode(Button_3, INPUT_PULLDOWN);
  pinMode(Button_4, INPUT_PULLDOWN);
  pinMode(Button_5, INPUT_PULLDOWN);
  pinMode(Button_6, INPUT_PULLDOWN);

  digitalWrite(Relay_1, LOW);
  digitalWrite(Relay_2, LOW);
  digitalWrite(Relay_3, LOW);
  digitalWrite(Relay_4, LOW);
  digitalWrite(Relay_5, LOW);
  digitalWrite(Relay_6, LOW);

  digitalWrite(LED_1, LOW);
  digitalWrite(LED_2, LOW);
  digitalWrite(LED_3, LOW);
  digitalWrite(LED_4, LOW);
  digitalWrite(LED_5, LOW);
  digitalWrite(LED_6, LOW);

  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print("WiFi connecting...");
  }
  Serial.println("Connected to WiFi");
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  time_check();
}

void loop() 
{
  unsigned long currentMillis = millis();
  if (digitalRead(Button_1) == HIGH && relay1_state == false) 
  {
    
    relay1_state = !relay1_state;
    digitalWrite(Relay_1,HIGH);
    digitalWrite(LED_1,HIGH);
    previousMillis1 = currentMillis;
  }

  if (relay1_state == true && currentMillis - previousMillis1 >= turn_off_time) 
  {
      relay1_state = !relay1_state;
      digitalWrite(Relay_1,LOW);
      digitalWrite(LED_1,LOW);
  }

  if (digitalRead(Button_2) == HIGH && relay2_state == false) 
  {
    relay2_state = !relay2_state;
    digitalWrite(Relay_2,HIGH);
    digitalWrite(LED_2,HIGH);
    previousMillis2 = currentMillis;
  }
    if (relay2_state == true && currentMillis - previousMillis2 >= turn_off_time) 
    {
      relay2_state = !relay2_state;
      digitalWrite(Relay_2,LOW);
      digitalWrite(LED_2,LOW);
    }
  
  if (digitalRead(Button_3) == HIGH && relay3_state == false) 
  {
    relay3_state = !relay3_state;
    digitalWrite(Relay_3,HIGH);
    digitalWrite(LED_3,HIGH);
    previousMillis3 = currentMillis;
  }
    if (relay3_state == true && currentMillis - previousMillis3 >= turn_off_time) 
    {
      relay3_state = !relay3_state;
      digitalWrite(Relay_3,LOW);
      digitalWrite(LED_3,LOW);
    }
  
  if (digitalRead(Button_4) == HIGH && relay4_state == false) 
  {
    relay4_state = !relay4_state;
    digitalWrite(Relay_4,HIGH);
    digitalWrite(LED_4,HIGH);
    previousMillis4 = currentMillis;
  }
    if (relay4_state == true && currentMillis - previousMillis4 >= turn_off_time) 
    {
      relay4_state = !relay4_state;
      digitalWrite(Relay_4,LOW);
      digitalWrite(LED_4,LOW);
    }
  
  if (digitalRead(Button_5) == HIGH && relay5_state == false) 
  {
    relay5_state = !relay5_state;
    digitalWrite(Relay_5,HIGH);
    digitalWrite(LED_5,HIGH);
    previousMillis5 = currentMillis;
  }
    if (relay5_state == true && currentMillis - previousMillis5 >= turn_off_time) 
    {
      relay5_state = !relay5_state;
      digitalWrite(Relay_5,LOW);
      digitalWrite(LED_5,LOW);
    }
  
  if (digitalRead(Button_6) == HIGH && relay6_state == false) 
  {
    relay6_state = !relay6_state;
    digitalWrite(Relay_6,HIGH);
    digitalWrite(LED_6,HIGH);
    previousMillis6 = currentMillis;
  }
    if (relay6_state == true && currentMillis - previousMillis6 >= turn_off_time) 
    {
      relay6_state = !relay6_state;
      digitalWrite(Relay_6,LOW);
      digitalWrite(LED_6,LOW);
    }
if (currentMillis - lastTimeCheck >= 30000) 
{
  lastTimeCheck = currentMillis;
  turnoff();
}
}

void time_check() 
{
  
  struct tm timeinfo;

    if (!getLocalTime(&timeinfo))
    {
        Serial.println("Failed to obtain time");
        return;
    }

    Serial.println("Time synchronized successfully!");
}

void turnoff()
{
  struct tm timeinfo;

if (getLocalTime(&timeinfo))
{
  if(timeinfo.tm_hour == 9 && timeinfo.tm_min == 0)
  {
    wifi_check();
  }
    bool isShutoffTime = (timeinfo.tm_hour == 11 && timeinfo.tm_min == 0) ||
                         (timeinfo.tm_hour == 13 && timeinfo.tm_min == 0) ||
                         (timeinfo.tm_hour == 16 && timeinfo.tm_min == 0) ||
                         (timeinfo.tm_hour == 18 && timeinfo.tm_min == 30);

    if (isShutoffTime && timeinfo.tm_min != lastShutoffMinute)
    {
      lastShutoffMinute = timeinfo.tm_min;
        relay1_state = false;
        relay2_state = false;
        relay3_state = false;
        relay4_state = false;
        relay5_state = false;
        relay6_state = false;

        digitalWrite(Relay_1, LOW);
        digitalWrite(Relay_2, LOW);
        digitalWrite(Relay_3, LOW);
        digitalWrite(Relay_4, LOW);
        digitalWrite(Relay_5, LOW);
        digitalWrite(Relay_6, LOW);
        digitalWrite(LED_1, LOW);
        digitalWrite(LED_2, LOW);
        digitalWrite(LED_3, LOW);
        digitalWrite(LED_4, LOW);
        digitalWrite(LED_5, LOW);
        digitalWrite(LED_6, LOW);

        Serial.println("Sry....Non Working Hours So Relay OFF, LED OFF");
    }
    else if (!isShutoffTime)
    {
      lastShutoffMinute = -1;
    }
}
}
void wifi_check()
{
  if (WiFi.status() != WL_CONNECTED)
  {
    relay1_state = false;
    relay2_state = false;
    relay3_state = false;
    relay4_state = false;
    relay5_state = false;
    relay6_state = false;

    digitalWrite(Relay_1, LOW);
    digitalWrite(Relay_2, LOW);
    digitalWrite(Relay_3, LOW);
    digitalWrite(Relay_4, LOW);
    digitalWrite(Relay_5, LOW);
    digitalWrite(Relay_6, LOW);

    digitalWrite(LED_1, LOW);
    digitalWrite(LED_2, LOW);
    digitalWrite(LED_3, LOW);
    digitalWrite(LED_4, LOW);
    digitalWrite(LED_5, LOW);
    digitalWrite(LED_6, LOW);
  }
  else
  {
    Serial.println("Daily WiFi check: Connected.");
  }
}
