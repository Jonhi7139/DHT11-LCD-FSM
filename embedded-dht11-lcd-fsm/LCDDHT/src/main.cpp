#include <Arduino.h>
#include <LiquidCrystal.h>//LCD library
#include<DHT.h>//DHT library

#define pinDHT 8//Data pin DHT
DHT dht(pinDHT,DHT11);//Creates an DHT object (class DHT from DHT library)

#define RS 12
#define enable 11
#define d4 5
#define d5 4
#define d6 3
#define d7 2 //Pins for the LCD

float temperature;
float humidity;
float index;//false sets to celcios;;

LiquidCrystal lcd(RS, enable,d4,d5,d6,d7);//creates an lcd object in 4bits mode (does not use d0-d3) 
//the order matters because the 7th is the MSB


typedef struct{
  int state;//state now
  unsigned long tes;//time entering state
}fsm_t;
fsm_t fsm;//creates an struct for the FSM

typedef struct
{
  int pin;
  bool state;
  bool lastState;
  unsigned long tes=0;
  unsigned long tis=0;
} button;//creates a struct for the buttons
button s1,s2;

enum{//enum to assign numbers for the states
  Menu,
  Temperature,
  Humidity,
  HeatIndex
};

void stateUpdate(fsm_t &fsm,int newState,float temp,float hum,float inde);
bool time(button &b);
byte Cel[8]={                   //creates celsius symbol
  0b00110,
  0b01001,
  0b01001,
  0b00110,
  0b00000,
  0b00000,
  0b00000,
};



void setup(){
  dht.begin();//initializes the dht
  lcd.begin(16,2);//initializes the lcd and sets the dimensions
  lcd.createChar(0,Cel);        //stores the celsius symbol in the lcd memory position 0
  fsm.state=-1;
  stateUpdate(fsm,Menu,temperature,humidity,index);
  s1.pin=13;
  s2.pin=7;
  pinMode(s1.pin,INPUT_PULLUP);
  pinMode(s2.pin,INPUT_PULLUP);
  s1.state=0;
  s2.state=0;
  s1.lastState=s1.state;
  s2.lastState=s2.state;
  temperature=dht.readTemperature();
  humidity=dht.readHumidity();
  index=dht.computeHeatIndex(false);//false is for celsius
}

void loop()
{ 
  s2.lastState=s2.state;
  s1.lastState=s1.state;
  s1.state=!digitalRead(s1.pin);
  s2.state=!digitalRead(s2.pin);
  switch(fsm.state)
  {
    case Menu:
      if(time(s1))
      {
        stateUpdate(fsm,Temperature,temperature,humidity,index);
      }
      break;
    case Temperature:
      if(millis()-fsm.tes>5000)
      {
        lcd.setCursor(5,0);
        temperature=dht.readTemperature();
        humidity=dht.readHumidity();
        index=dht.computeHeatIndex(false);
        fsm.tes=millis();
        lcd.print(temperature,1);
        break;
      }
      if(s1.state&&s1.state!=s1.lastState)
      {
        stateUpdate(fsm,Humidity,temperature,humidity,index);
        break;
      }
      if(s2.state&&s2.state!=s2.lastState)
      {
        stateUpdate(fsm,HeatIndex,temperature,humidity,index);
        break;
      }
      break;

    case Humidity:
      if(millis()-fsm.tes>5000)
      {
        lcd.setCursor(9,0);
        temperature=dht.readTemperature();
        humidity=dht.readHumidity();
        index=dht.computeHeatIndex(false);
        lcd.print(humidity,1);
        fsm.tes=millis();

        break;
      }
      if(s1.state&&s1.state!=s1.lastState)
      {
        stateUpdate(fsm,HeatIndex,temperature,humidity,index);
        break;
      }
      if(s2.state&&s2.state!=s2.lastState)
      {
        stateUpdate(fsm,Temperature,temperature,humidity,index);
        break;
      }
      break;

    case HeatIndex:
      if(millis()-fsm.tes>5000)
      {
        lcd.setCursor(8,0);
        temperature=dht.readTemperature();
        humidity=dht.readHumidity();
        index=dht.computeHeatIndex(false);
        lcd.print(index,1);
        fsm.tes=millis();
        break;
      }
      if(s1.state&&s1.state!=s1.lastState)
      {
        stateUpdate(fsm,Temperature,temperature,humidity,index);
        break;
      }
      if(s2.state&&s2.state!=s2.lastState)
      {
        stateUpdate(fsm,Humidity,temperature,humidity,index);
        break;
      }
      break;
  }
}




void stateUpdate(fsm_t &fsm,int newState,float temp,float hum,float ind)
{
  if(fsm.state!=newState)
  {
    fsm.state=newState;
    switch(newState)
    {
      case Menu:
        lcd.clear();
        lcd.setCursor(6,0);
        lcd.print("Menu");
        lcd.setCursor(0,1);
        lcd.print("Hold Left");
        fsm.tes=millis();
        break;

      case Temperature:
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Temp:");
        lcd.setCursor(5,0);
        lcd.print(temp,1);
        lcd.setCursor(0,1);
        lcd.print("<-");
        lcd.setCursor(14,1);
        lcd.print("->");
        lcd.setCursor(10,0);
        lcd.write(byte(0));
        lcd.setCursor(9,0);
        lcd.print('C');
        fsm.tes=millis();
        break;

      case Humidity:
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Humidity:");
        lcd.setCursor(9,0);
        lcd.print(hum,1);
        lcd.setCursor(13,0);
        lcd.print('%');
        lcd.setCursor(0,1);
        lcd.print("<-");
        lcd.setCursor(14,1);
        lcd.print("->");
        fsm.tes=millis();
        break;

      case HeatIndex:
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("H.Index:");
        lcd.setCursor(8,0);
        lcd.print(ind,1);
        lcd.setCursor(0,1);
        lcd.print("<-");
        lcd.setCursor(14,1);
        lcd.print("->");
        lcd.setCursor(13,0);
        lcd.write(byte(0));
        lcd.setCursor(12,0);
        lcd.print('C');
        fsm.tes=millis();
        break;
    }
  }
}
bool time(button &b)
{
  b.tis=millis();
  b.state=(!(digitalRead(b.pin)));
  if(b.state!=b.lastState)
  {
    b.lastState=b.state;
    b.tes=millis();
    return false;
  }
  else
  {
    if(b.tis-b.tes>=2000&&b.state==1 )
    {
      return true;
    }
  return false;
  }
}

