

//Dht sensore dichiarazioni
#include "DHT.h"

#define DHTPIN 11
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

//Max6675 sensore dichiarazioni
#include "max6675.h"

int thermoDO = 2;
int thermoCS = 3;
int thermoCLK = 4;
int vccPin = 5;
int gndPin = 6;
float T_cop;


MAX6675 thermocouple(thermoCLK, thermoCS, thermoDO);

//Ntc
float Vout = 0;
float R1 = 10000;
float R25 = 10000;
const float Vi = 1023;
float RT;
float T1;
const float T0 = 273.15;
const float T2 = 298.15;
const float B = 3965;



void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  dht.begin();
  pinMode(gndPin, OUTPUT);
  pinMode(vccPin, OUTPUT);

  digitalWrite(vccPin, HIGH);
  digitalWrite(gndPin, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
//DHT
  float T = dht.readTemperature();
  Serial.print(T);
  Serial.print(F("°C  "));
  //Max6675
  Serial.print("C = "); 
  T_cop=(thermocouple.readCelsius());
  Serial.println(T_cop);
  delay(500);
  //ntc
  Vout= analogRead(A0);
  RT = (Vi/Vout - 1)*R1;
  T1 = (B/(log(RT/R25) + (B/T2))) - T0;
  Serial.print("C =");
  Serial.println(T1);
}
