#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);


int hatchButton = 2;
int red = 3;
int green = 4;
unsigned long lastSendTime;

unsigned long lastSendTimeR;
String screen = "";

void setup() {
  Serial.begin(115200);
  pinMode(hatchButton, INPUT);
  pinMode(red,OUTPUT);
  pinMode(green,OUTPUT);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED FAILED");
    while (1); // stop here
  }

  // This now ALWAYS runs if OLED is OK
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
    screen = "CLOSED";
  display.println("Hatch:");
  display.println(screen);
  delay(1000);
}

int hatchStatus =0;
String dist ="";

void loop() {
  display.clearDisplay();
  display.setCursor(0,0);
    display.print("Hatch:");
  display.print(screen);
  if(millis()-lastSendTime > 10000){
      Serial.println("AT+SEND=2,5,SONIC");

  lastSendTime=millis();
  }
  display.setCursor(0,20);
 display.print("Water \nlevel:");
 display.println(dist);
 display.display();
    int buttonState = digitalRead(hatchButton);
  


String message = "";
String readings ="";

char byte;
int commas =0;
int len =0;
 if (hatchStatus == 0){
 digitalWrite(red,HIGH);
 digitalWrite(green,LOW);

 }
else if (hatchStatus==1){
digitalWrite(green,HIGH);
digitalWrite(red,LOW);
}

if(buttonState&&hatchStatus==0){
    Serial.println("AT+SEND=2,4,OPEN");
    delay(500);
}
else if(buttonState&&hatchStatus==1)
{
  Serial.println("AT+SEND=2,5,CLOSE");
  delay(500);
}

  while (Serial.available()) {
     byte = Serial.read();

     message = message + byte;


}
int comma1 = message.indexOf(',');
int comma2 = message.indexOf(',',comma1+1);
int comma3 = message.indexOf(',',comma2+1);
int range = comma3-comma2-1;
int msgStart = comma2+1;



if(message != ""){
  for(int i =0;i<range;i++){
 readings+=message[msgStart];
 

  msgStart++;

  }
     
}
  if(readings == "OPENED"){
    screen = readings;
    hatchStatus =1;
    
  }
  else if(readings == "CLOSED"){
    hatchStatus=0;
    screen =readings;
    
  }
  else if(readings[0] == 'U'){
    readings.remove(0,1);
    dist = readings;

  }
   /*if(readings[0]=='S'){
    readings.remove(0,1);
  display.setCursor(30, 0);
  display.println(readings);
  display.display();
 hatchStatus=readings.toInt();*/
   

    // process incoming LoRa data
    // (you can parse +RCV here)
 // }


}//end loop
