#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"
#include <ESP32Servo.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
const int pinPotRaices = 36;
const int pinPotSuperficie = 34;
const int pinDHT = 15;
const int pinLED = 2;
const int pinServo = 13;
#define DHTTYPE DHT22
DHT dht(pinDHT, DHTTYPE);
Servo techoServo;
bool apiPronosticoLluvia = false;
unsigned long ultimoCambioClima = 0;
unsigned long tiempoSueloSecoInicio = 0;
bool sueloEstabaSecoCompletamente = false;
int segundosSeco = 0;
const unsigned long LIMITE_RESISTENCIA_SECO = 10000;
const unsigned long DURACION_RIEGO_EMERGENCIA = 5000;
unsigned long tiempoInicioRiegoEmergencia = 0;
bool enRiegoEmergenciaActivo = false;
bool emergenciaBloqueadaPorHoy = false;
void setup() {
Serial.begin(115200);
lcd.init();
lcd.backlight();
dht.begin();
pinMode(pinLED, OUTPUT);
digitalWrite(pinLED, LOW);
ESP32PWM::allocateTimer(0);
techoServo.setPeriodHertz(50);
techoServo.attach(pinServo, 500, 2400);
techoServo.write(0);
lcd.setCursor(0, 0);
lcd.print("SISTEMA RIEGO IOT");
lcd.setCursor(0, 1);
lcd.print("Iniciando: ");
delay(500);
for (int i = 11; i < 16; i++) {
lcd.setCursor(i, 1);
lcd.print((char)255);
delay(400);
}
lcd.clear();
}
void loop() {
float temperatura = dht.readTemperature();
int valorSup = analogRead(pinPotSuperficie);
int valorRaiz = analogRead(pinPotRaices);
float porcentajeSup = (valorSup / 4095.0) * 100.0;
float porcentajeRaiz = (valorRaiz / 4095.0) * 100.0;
if (millis() - ultimoCambioClima > 15000) {
apiPronosticoLluvia = !apiPronosticoLluvia;
ultimoCambioClima = millis();
}
bool sueloSecoTotal = (porcentajeSup < 40.0 && porcentajeRaiz < 50.0);
bool iniciarConteoEspera = (sueloSecoTotal && apiPronosticoLluvia);
if (!sueloSecoTotal) {
sueloEstabaSecoCompletamente = false;
segundosSeco = 0;
enRiegoEmergenciaActivo = false;
emergenciaBloqueadaPorHoy = false;
}
else if (iniciarConteoEspera && !enRiegoEmergenciaActivo && !emergenciaBloqueadaPorHoy) {
if (!sueloEstabaSecoCompletamente) {
tiempoSueloSecoInicio = millis();
sueloEstabaSecoCompletamente = true;
}
segundosSeco = (millis() - tiempoSueloSecoInicio) / 1000;
}
else if (sueloSecoTotal && !apiPronosticoLluvia && !enRiegoEmergenciaActivo) {
sueloEstabaSecoCompletamente = false;
segundosSeco = 0;
}
if (sueloEstabaSecoCompletamente && !emergenciaBloqueadaPorHoy && (millis() - tiempoSueloSecoInicio > LIMITE_RESISTENCIA_SECO)) {
if (!enRiegoEmergenciaActivo) {
enRiegoEmergenciaActivo = true;
tiempoInicioRiegoEmergencia = millis();
}
}
if (enRiegoEmergenciaActivo && (millis() - tiempoInicioRiegoEmergencia > DURACION_RIEGO_EMERGENCIA)) {
enRiegoEmergenciaActivo = false;
emergenciaBloqueadaPorHoy = true;
}
bool activarBomba = false;
String motivoEstado = "";
if (enRiegoEmergenciaActivo) {
activarBomba = true;
motivoEstado = "EMERGENCIA";
}
else if (emergenciaBloqueadaPorHoy) {
activarBomba = false;
motivoEstado = "Espera Hum";
}
else if (sueloSecoTotal && apiPronosticoLluvia) {
activarBomba = false;
motivoEstado = "API Lluvia";
}
else if (apiPronosticoLluvia) {
activarBomba = false;
motivoEstado = "API Lluvia";
}
else if (porcentajeSup < 40.0) {
if (porcentajeRaiz >= 50.0) {
activarBomba = false;
motivoEstado = "Raiz Humed";
} else {
activarBomba = true;
motivoEstado = "Regando   ";
}
} else {
activarBomba = false;
motivoEstado = "Suelo OK  ";
}
digitalWrite(pinLED, activarBomba ? HIGH : LOW);
bool techoActivo = (temperatura > 30.0);
techoServo.write(techoActivo ? 90 : 0);
lcd.setCursor(0, 0);
if (emergenciaBloqueadaPorHoy) {
lcd.print("S:" + String((int)porcentajeSup) + "% R:" + String((int)porcentajeRaiz) + "% ¡STOP!  ");
}
else if (sueloSecoTotal && apiPronosticoLluvia) {
lcd.print("S:" + String((int)porcentajeSup) + "% R:" + String((int)porcentajeRaiz) + "% C:" + String(segundosSeco) + "s   ");
}
else {
lcd.print("S:" + String((int)porcentajeSup) + "% R:" + String((int)porcentajeRaiz) + "%         ");
}
lcd.setCursor(0, 1);
lcd.print(motivoEstado + " T:" + String(techoActivo ? "ABR" : "CER") + "    ");
Serial.print("Suelo S:" + String((int)porcentajeSup) + "% R:" + String((int)porcentajeRaiz) + "% | ");
Serial.print("Contador Seco: " + String(segundosSeco) + "s | ");
Serial.print("API Lluvia hoy?: " + String(apiPronosticoLluvia ? "SI" : "NO") + " | ");
Serial.println("Bomba (LED): " + String(activarBomba ? "ENCENDIDA" : "APAGADA") + " [" + motivoEstado + "]");
delay(200);
}