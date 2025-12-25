///--program strart----qrGoogle sheet2 ok program testsheet1may 18 ok message disp+qr code

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP32QRCodeReader.h>
//-----------
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <string.h>
#include <stdio.h>
// DECLARAMOS LAS VARIABLES QUE INDICAN LOS PINES QUE VAMOS A UTILIZAR
String frase;                  // Para la frase que queremos mostrar en el lcd
int linea ;                    // Para la linea donde vamos a escribir
int columna ;                  // Para la columna de la linea donde vamos a escribir
int total_lineas = 4;          // Para indicar cuantas lineas tiene nuestro lcd
int total_columnas = 20;       // Para indicar cuantas columnas tiene nuestro lcd
int pin_SDA = 14;              // Para indicar el pin del SDA
int pin_SCL = 15;              // Para indicar el pin del SCL
LiquidCrystal_I2C lcd_i2c(0x27, total_columnas, total_lineas); // indicamos dirección I2c del módulo, cuantos caracteres y lineas tiene nuestro lcd
// char part1[25],part2[25];//,massage[60];
//-------
//----------------------------------------SSID and Password of your WiFi router.
const char* ssid = "PROJECT"; //--> Your wifi name or SSID.
const char* password = "qwertyuiop"; //--> Your wifi password.
char send_time;
  int h = 51;
  int hum=57;
  float t = 67;
  unsigned char q;
  String storesms;
  String  massage="seat_conform"; /// string function
  String string_humidity;
  #define DOOR_RELAY_PIN 12
//----------------------------------------
// Define RX and TX pins for Serial1 (used for GSM)
#define MODEM_RX 3  // Connect to TX of SIM900A
#define MODEM_TX 1  // Connect to RX of SIM900A

HardwareSerial sim900(1); // Use UART1

//-
char d;
unsigned long lastDebounceTime = 0;  // the last time the output pin was toggled
unsigned long debounceDelay = 1000;    // the debounce time; increase if the output flickers

//key button ////////
const int buttonPin1 = 12; // You can change this pin as per your wiring
const int buttonPin2 = 13;
const int buttonPin3 = 2;

// Define pin for flash LED
const int ledPin = 4; // Flashlight LED on ESP32-CAM
int buttonState1,buttonState2,buttonState3;
bool key1_ready,key2_ready,key3_ready,delay_disp_bit,store_msgbit,help_bit,scan_bit,seat_conf_bit;
char  key2_stap;
//----------------------------------------Host & httpsPort
const char* host = "script.google.com";
const int httpsPort = 443;
//----------------------------------------

WiFiClientSecure client; //--> Create a WiFiClientSecure object.

String GAS_ID = "AKfycbxo1GG7HLvzfGGz7VHBowuMQJrtaScxVqXOEzL-Ut4vOOlXYsFVlFQKRxTZii8461CtXA"; //--> spreadsheet script ID
//AKfycbw3mnuaYAouRFQof17TdRxDszOcB_uqWxeD2jA7zs5HZWZh6cMtdlS0fYKztQX_r5r9RQ
//AKfycbxo1GG7HLvzfGGz7VHBowuMQJrtaScxVqXOEzL-Ut4vOOlXYsFVlFQKRxTZii8461CtXA // storetext
//--------------
/*
#define WIFI_SSID "PROJECT"
#define WIFI_PASSWORD "qwertyuiop"
#define WEBHOOK_URL "https//your-url:8080/endpoint"
#define DOOR_RELAY_PIN 12
*/
ESP32QRCodeReader reader(CAMERA_MODEL_AI_THINKER);
struct QRCodeData qrCodeData;
bool isConnected = false;
String lastqrdata,qrdata;
void openDoor()
{
  digitalWrite(DOOR_RELAY_PIN, LOW);
}

void closeDoor()
{
  digitalWrite(DOOR_RELAY_PIN, HIGH);
}

void setup()
{
//gsm  used
 Serial.begin(115200);             // Serial monitor
  sim900.begin(9600, SERIAL_8N1, MODEM_RX, MODEM_TX); // GSM Serial

  delay(1000);
  Serial.println("Initializing GSM...");
  //-------LCDSETUP-
 Wire.begin(pin_SDA, pin_SCL);
 lcd_i2c.begin(16,2);
  lcd_i2c.backlight();

  

  linea = 1; columna = 0;
  frase = "Wifi conect process...";
  lcd_i2c.setCursor(columna, linea);
  lcd_i2c.print(frase.c_str());

  //-------
  Serial.begin(115200);
  Serial.println();
 WiFi.begin(ssid, password); //--> Connect to your WiFi router
  Serial.println("");
     //----------------------------------------Wait for connection
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    //----------
  }
      //----------------------------------------If successfully connected to the wifi router, the IP Address that will be visited is displayed in the serial monitor
  Serial.println("");
  Serial.print("Successfully connected to : ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println();

  //---
 client.setInsecure();
  
  pinMode(DOOR_RELAY_PIN, OUTPUT);
  closeDoor();

  reader.setup();
 // reader.setDebug(true);
  Serial.println("Setup QRCode Reader");
//------------
linea = 1; columna = 0;
  frase = "Setup QRCode Reader";
  lcd_i2c.setCursor(columna, linea);
  lcd_i2c.print(frase.c_str());
//--------
  reader.begin();
  Serial.println("Begin QR Code reader");
  //-----------------
  linea = 0; columna = 0;
  frase = "Show QR Code ";
  lcd_i2c.setCursor(columna, linea);
  lcd_i2c.print(frase.c_str());
 // sendData(t,h);

 //----key////
   pinMode(buttonPin1, INPUT_PULLUP); // Use internal pull-up resistor
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); // Make sure LED is off initially
  //----------
   pinMode(buttonPin2, INPUT_PULLUP); // Use internal pull-up resistor
   pinMode(buttonPin3, INPUT_PULLUP); // Use internal pull-up resistor
  delay(1000);
}

void loop()
{
  if(!scan_bit)
  {
    QR_scanner();
  }
  if(delay_disp_bit)
  { 
    disp_delay();
  }
  if(seat_conf_bit)
  {
  button_scan();
  }
 // delay(300);
}

///-------------------------

void QR_scanner()
      {
        if (reader.receiveQrCode(&qrCodeData, 100))
  { 
   // String qrdata=reader.receiveQrCode(&qrCodeData, 100);
  //if (qrdata != lastqrdata)
  {
                      Serial.println("Found QRCode   ");
                      //----------------
                      lcd_i2c.clear();
                       linea =0; columna = 0;
                    frase = "QR code scaning....   ";
                    lcd_i2c.setCursor(columna, linea);
                    lcd_i2c.print(frase.c_str());
                    //------------------
                      if (qrCodeData.valid)
                       {
                        Serial.print("Payload: ");
                       // q* =qrCodeData.payload;
                        
                     
                        storemsg();
                         scan_bit=1;
                         delay(1000);
                         
                        Serial.println((const char *)qrCodeData.payload);
                         //sendData(t,h);
                      //  callWebhook(String((const char *)qrCodeData.payload));
                    //  qrCodeData.valid=0;
                    delay_disp_bit=1;
                    lastDebounceTime = millis();
                      }
                      else
                      {
                        Serial.print("Invalid: ");
                        Serial.println((const char *)qrCodeData.payload);
                        linea =0; columna = 0;
                    frase = "QR code scaner...";
                    lcd_i2c.setCursor(columna, linea);
                    lcd_i2c.print(frase.c_str());
                      }
                     lastqrdata=qrdata;
  }
      // reader.begin();
  }
        
      }//- qr scanner ende subroutine 


//-----------
void button_scan()
{
buttonState1= digitalRead(buttonPin1);

  if (buttonState1 == LOW) { // Button pressed (active low)
                if(!key1_ready)
              {  //d=0;
                digitalWrite(ledPin, HIGH); // Turn on flash LED
                Serial.println("Button Pressed1");
                key_process1();
                key1_ready=1;
              //  lcd_i2c.setCursor(20,01);
              //    lcd_i2c.print("                  ");
              }
  } else {
    digitalWrite(ledPin, LOW); // Turn off flash LED
     key1_ready=0;
  }

  delay(100); // Small debounce delay
  //-------------
    buttonState2= digitalRead(buttonPin2);
if (buttonState2 == LOW) { // Button pressed (active low)
              if(!key2_ready)
              {
              digitalWrite(ledPin, HIGH); // Turn on flash LED
              Serial.println("Button Pressed2");
                key_process2();
                d=0;
                  lcd_i2c.setCursor(25,01);
                  lcd_i2c.print("                  ");
               key2_ready=1;
              }
  } else {
    digitalWrite(ledPin, LOW); // Turn off flash LED
     key2_ready=0;
  }

  delay(100); // Small debounce delay

  //-----------
    buttonState3= digitalRead(buttonPin3);
if (buttonState3 == LOW) { // Button pressed (active low)
   if(!key3_ready)
              { d=0;
    digitalWrite(ledPin, HIGH); // Turn on flash LED
    Serial.println("Button Pressed3");
      key_process3();
     key3_ready=1;
       lcd_i2c.setCursor(25,01);
       lcd_i2c.print("                  ");
              }
  } else {
    digitalWrite(ledPin, LOW); // Turn off flash LED
     key3_ready=0;
  }

  delay(100); // Small debounce delay
  
  //-
}
//-------------
void   key_process1()
{
  linea = 1; columna = 20;
  frase ="Help" ; 
  lcd_i2c.setCursor(columna, linea);
  lcd_i2c.print(frase.c_str());
  delay_disp_bit=1;
  help_bit=1;
  
  lastDebounceTime = millis();
}
  
void disp_delay()
{  if ((millis() - lastDebounceTime) > debounceDelay) 
   {
          lastDebounceTime = millis();
        
         //  delay(1000);
           
                      /* lcd_i2c.setCursor(25,0);
                      lcd_i2c.print("*");*/
                if(d<10)
                {
                       lcd_i2c.setCursor(25+d,01);
                      lcd_i2c.print("*");
                      if(d>=9)
                      {
                        d=0;
                        delay_disp_bit=0;
                        lcd_i2c.setCursor(25,01);
                       lcd_i2c.print("                  ");
                      home_message();
                      }
                      d++;
                             }
      }//
}
//--------
void home_message()
{ lcd_i2c.clear();
  linea = 1; columna = 0;
   // reader.setup();
 // reader.setDebug(true);
  Serial.println("Setup QRCode Reader");
  frase = "Setup QRCode Reader";
  lcd_i2c.setCursor(columna, linea);
  lcd_i2c.print(frase.c_str());
  store_msgbit=0;
   delay_disp_bit=0;
  help_bit=0;
    scan_bit=0;
    key2_stap=0;
    seat_conf_bit=0;
     //reader.setup();
 // String  massage="seat_conform";
 
}
//-
void   key_process2()
{   lastDebounceTime = millis();
          switch(key2_stap)
          { 
            case 0:
                      linea = 1; columna = 25;
            lcd_i2c.setCursor(25,0);
            lcd_i2c.print("              ");    
             lcd_i2c.setCursor(25,0);
            lcd_i2c.print("Pantry");
            key2_stap=1;

                  break;
            case 1:
                     // linea = 1; columna = 25;
         // frase ="Medical" ; 
         lcd_i2c.setCursor(25,0);
            lcd_i2c.print("              ");    
              lcd_i2c.setCursor(25,0);
            lcd_i2c.print("Medical");
          key2_stap=2;
                  break; 
            case 2:
       // linea = 1; columna = 25;
       //   frase ="Policed" ; 
           lcd_i2c.setCursor(25,0);
            lcd_i2c.print("              ");    
             lcd_i2c.setCursor(25,0);
            lcd_i2c.print("Police");
          key2_stap=3;
                  break; 
           case 3:
        //linea = 1; columna = 25;
        //  frase ="Customer Care" ; 
        lcd_i2c.setCursor(25,0);
            lcd_i2c.print("              ");    
           lcd_i2c.setCursor(25,0);
            lcd_i2c.print("Customer Care");
          key2_stap=0;
                  break;
            default :
                    key2_stap=0;
                  break; 
            
            
          }
}
//----
void   key_process3()
{  lastDebounceTime = millis();
   lcd_i2c.setCursor(20,1);
  lcd_i2c.print("sending request....");
  if(key2_stap==0)
  {
     key2_stap=3;
  }
  else
  {
  key2_stap=key2_stap-1;
  }
  switch(key2_stap)
      {
        case 0:
                      linea = 1; columna = 25;
            lcd_i2c.setCursor(20,0);
            lcd_i2c.print("                 ");    
             lcd_i2c.setCursor(20,0);
            lcd_i2c.print("Pantry sms send");
           
            //key2_stap=0;
            //  write_google_sheet( "value1="+String(massage)+"&value2="+String(storesms));
             storemsg();
              send_sms("Pantry sms send");
             delay(1000);
             home_message();
           //   String string_humidity = "Pantry Help"; //String(Pantry Help,char); 
                  break;
            case 1:
                     // linea = 1; columna = 25;
         // frase ="Medical" ; 
         lcd_i2c.setCursor(20,0);
            lcd_i2c.print("                 ");    
              lcd_i2c.setCursor(20,0);
            lcd_i2c.print("Medical  sms send");
            storemsg();
             send_sms("Medical  sms send");
            home_message();
         // key2_stap=2;
                  break; 
            case 2:
       // linea = 1; columna = 25;
       //   frase ="Policed" ; 
           lcd_i2c.setCursor(20,0);
            lcd_i2c.print("                ");    
             lcd_i2c.setCursor(20,0);
            lcd_i2c.print("Police  sms send");
            storemsg();
             send_sms("Police  sms send");
            home_message();
         // key2_stap=3;
                  break; 
           case 3:
        //linea = 1; columna = 25;
        //  frase ="Customer Care" ; 
        lcd_i2c.setCursor(20,0);
            lcd_i2c.print("                 ");    
           lcd_i2c.setCursor(20,0);
            lcd_i2c.print("Customer Care  sms send");
            storemsg();
             send_sms("Customer Care  sms send");
            home_message();
            
         // key2_stap=0;
                  break;
             default :
                    key2_stap=0;
                  break; 
      }
  
}

//---------

void storemsg()
{ 

 storesms= String((const char *)qrCodeData.payload);
          int j=storesms.length();
        //  storesms=storesms.substring(0,10);
        storesms.trim();
        for (int i=0 ; i<400 ; i++)
        {
        if(storesms.startsWith(String(' '),i))
           storesms.setCharAt(i, '.');
        }
        
      // String string_humidity="xyz12";
       // String  massage ="Pantry_help";
    //    String string_humidity =  String(hum, DEC); 
if(!scan_bit)
{
massage ="Seat_conform";
 lcd_i2c.setCursor(20,0);
            lcd_i2c.print("                ");    
             lcd_i2c.setCursor(20,0);
            lcd_i2c.print("Seat Conform");
            seat_conf_bit=1;
            
}else
 {
             if( key2_stap== 0)
            {
              massage ="Pantry_help";
            }
              if(  key2_stap== 1)
            {
             massage ="medical_help";
            }
              if(  key2_stap== 2)
            {
              massage ="Police_help";
            }
              if(  key2_stap== 3)
            {
              massage ="Customer_care_help";
            }
 }          
  //string_humidity= massage ;*/
        Serial.println(storesms);
        //---------------- split massage---------
      //  massage[]=String((const char *)qrCodeData.payload);
     // strcpy(massage,(const char *)qrCodeData.payload);
   /*   
     fgets(message, sizeof(message),stdin);

    // Remove newline character from fgets input
    size_t ln = strlen(message) - 1;
    if (message[ln] == '\n') {
        message[ln] = '\0';
    }

    splitMessage(message, part1, part2);

    printf("Part 1: %s\n", part1);
    printf("Part 2: %s\n", part2);
*/
  //if (Serial.available()) {
//    message = Serial.readStringUntil('\n');
 //   lcd.clear();

    if (storesms.length() <= 19) {
      //lcd.setCursor(0, 0);
       frase =storesms;
     // lcd.print(message);
      lcd_i2c.setCursor(0,0);
  lcd_i2c.print(frase.c_str());
  
    } else {
      frase =storesms;
       lcd_i2c.setCursor(0, 0);
      lcd_i2c.print(frase.substring(0, 19)); // First 16 chars on line 1
        lcd_i2c.setCursor(0, 1);
     lcd_i2c.print(frase.substring(19,40)); // Next 16 chars on line 2
    }
  //}


        //-----------
          Serial.println(F("*****"));
              write_google_sheet( "value1="+String(massage)+"&value2="+String(storesms));
           //write_google_sheet( "&value1="+String(storesms));
           delay(500);
}
//-------------------

// Subroutine for sending data to Google Sheets
void write_google_sheet(String params) {
  Serial.println("==========");
  Serial.print("connecting to ");
  Serial.println(host);
  
  //----------------------------------------Connect to Google host
  if (!client.connect(host, httpsPort)) {
    Serial.println("connection failed");
    return;
  }
  //----------------------------------------

  //----------------------------------------Processing data and sending data
// String string_temperature =  String((const char *)qrCodeData.payload);
 // String string_temperature =  String(q,char);
 //  String string_temperature =  String(tem, DEC); 
// String string_humidity =  String(massage, char); 
  //String string_humidity =  String(hum, DEC);
//    String string_humidity =  String(massage,char); 
//---------
/*
 if( key2_stap== 0)
    {
      massage ="Pantry help";
    }
      if(  key2_stap== 1)
    {
     massage ="medical help";
    }
      if(  key2_stap== 3)
    {
      massage ="Police help";
    }
      if(  key2_stap== 4)
    {
      massage ="Customer care help";
    }
*/
 // String string_humidity =  String("Customer care help",char); 
//--------------
  String url = "/macros/s/" + GAS_ID + "/exec?"+params;
 //  String url = "/macros/s/" + GAS_ID + "/exec?"+massage;
  Serial.print("requesting URL: ");
  Serial.println(url);

  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
         "Host: " + host + "\r\n" +
         "User-Agent: BuildFailureDetectorESP8266\r\n" +
         "Connection: keep-alive\r\n\r\n");
//http.end();
  Serial.println("request sent");
  //----------------------------------------

  //----------------------------------------Checking whether the data was sent successfully or not
  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") {
      Serial.println("headers received");
      break;
    }
  }
  String line = client.readStringUntil('\n');
  if (line.startsWith("{\"state\":\"success\"")) {
    Serial.println("esp8266/Arduino CI successfull!");
  } else {
    Serial.println("esp8266/Arduino CI has failed");
  }
  Serial.print("reply was : ");
  Serial.println(line);
  Serial.println("closing connection");
  Serial.println("==========");
  Serial.println();
  client.stop();
  //----------------------------------------
  delay(1000);
  
// store_msgbit=1;
} 
//=========================================
// gsm program
void send_sms(String sms)
{
    // Basic GSM init
  sendCommand("AT");                // Check module
  sendCommand("AT+CMGF=1");         // Set SMS to text mode
  delay(1000);

  // Send SMS
  sim900.println("AT+CMGS=\"+919764272225\""); // Replace with your number
  delay(1000);
  sim900.print(sms);
  delay(500);
  sim900.write(26); // CTRL+Z to send SMS
  Serial.println("Message sent!");
}


void sendCommand(String cmd) {
  sim900.println(cmd);
  delay(1000);
  while (sim900.available()) {
    Serial.write(sim900.read());
  }
}

///-------------------program end 