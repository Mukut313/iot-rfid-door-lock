
#include <SoftwareSerial.h>
SoftwareSerial RFID(5, 4); // RX and TX

String text;
String CardNumber = "XXXXXXXXXX"; // Card number for User 1
String CardNumber2  = "YYYYYYYYYY"; // card number 2
const int relayPin = 18; // Digital pin to control the relay

#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "RFID Door Lock Access Control System"
#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char auth[] = "YOUR_BLYNK_AUTH_TOKEN"; // Replace with your Blynk authentication token
char ssid[] = "YOUR_WIFI_SSID";         // Replace with your WiFi SSID
char pass[] = "YOUR_WIFI_PASSWORD";     // Replace with your WiFi password
WidgetLCD lcd(V0);

BLYNK_WRITE(V1) {
  bool value1 = param.asInt();
  // Check these values and turn the relay1 ON and OFF
  if (value1 == 1) {
    digitalWrite(relayPin, LOW);
  } else {
    digitalWrite(relayPin, HIGH);
  }
}
BlynkTimer timer;

void setup()
{
  Serial.begin(115200);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);
  RFID.begin(9600);
  pinMode(relayPin, OUTPUT); // Set the relay pin as an output
  digitalWrite(relayPin, HIGH); // Initialize relay as OFF

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Blynk.begin(auth, ssid, pass);

  lcd.clear();
  lcd.print(0, 0, "RFID Door Lock");
  lcd.print(0, 1, "Bring card closer");

  Serial.println("RFID Door Lock is active.");
}

char c;

void loop()
{
  Blynk.run();
  timer.run();

  while (RFID.available() > 0)
  {
    delay(5);
    c = RFID.read();
    text += c;
  }

  if (text.length() > 20)
    check();

  text = "";
}

void check()
{
  text = text.substring(1, 11);
  Serial.println("Card ID: " + text);
  Serial.println("Access ID: " + CardNumber);

  bool accessGranted = (CardNumber.indexOf(text) >= 0 ||CardNumber2.indexOf(text) >= 0 );

  if (accessGranted)
  {
    lcd.clear();
    lcd.print(0, 0, "Access granted");
    lcd.print(0, 1, "Unlocking door");
    
    digitalWrite(relayPin, LOW); // Turn on the relay to unlock the door
    delay(5000); // Keep the relay on for 5 seconds
    digitalWrite(relayPin, HIGH); // Turn off the relay
    
    lcd.clear();
    lcd.print(0, 0, "RFID Door Lock");
    lcd.print(0, 1, "Bring card closer");
  }
  else
  {
    lcd.clear();
    lcd.print(0, 0, "Access denied");
    lcd.print(0, 1, "Try again");
    delay(2000);
    lcd.clear();
    lcd.print(0, 0, "RFID Door Lock");
    lcd.print(0, 1, "Bring card closer");
  }

  delay(1000); // Delay to prevent rapid card detection
}
