#include <LiquidCrystal.h>

LiquidCrystal lcd(8, 9, 10, 11, 12, 13);

// Ultrahangos szenzorok
#define TRIG1 2
#define ECHO1 3
#define TRIG2 4
#define ECHO2 5

// Piezo
#define PIEZO 6

// Gomb
#define BUTTON 7

// Játék változók
int pont1 = 0;
int pont2 = 0;

float T1;  // Feladat távolság Játékos1
float T2;  // Feladat távolság Játékos2

// függvény: ultrahang távolság mérés
float meres(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 30000);  // 30ms
  float tav = duration * 0.0343 / 2.0; // cm
  return tav;
}

// Hangok
void inditoHang() {
  tone(PIEZO, 600, 150);
  delay(150);
  tone(PIEZO, 900, 200);
  delay(200);
  noTone(PIEZO);
}

void eredmenyHang() {
  tone(PIEZO, 900, 150);
  delay(150);
  tone(PIEZO, 600, 200);
  delay(200);
  noTone(PIEZO);
}

// Setup
void setup() {
  lcd.begin(16, 2);

  Serial.begin(9600);

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(PIEZO, OUTPUT);

  pinMode(BUTTON, INPUT_PULLUP);

  lcd.clear();
  lcd.print("Tavolsagi Jatek");
  delay(2500);
}

void loop() {

  // [8.00..30.00] cm
  T1 = random(80, 200) / 10.0;
  T2 = random(80, 200) / 10.0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("J1: ");
  lcd.print(pont1);
  lcd.print("p J2: ");
  lcd.print(pont2);
  lcd.print("p");

  lcd.setCursor(0, 1);
  lcd.print(T1, 1);
  lcd.print("   ||   ");
  lcd.print(T2, 1);

  inditoHang();

  // Várakozás a gomblenyomás eseményére
  while (digitalRead(BUTTON) == HIGH) {
    delay(10);
  }
  delay(200);

 
  float G1 = meres(TRIG1, ECHO1);
  float G2 = meres(TRIG2, ECHO2);

    // Serial kiírás
  Serial.print("J1 mért tav: ");
  Serial.print(G1);
  Serial.print(" cm, J2 mért tav: ");
  Serial.print(G2);
  Serial.println(" cm");

  // nyertes eldöntése
  float diff1 = abs(G1 - T1);
  float diff2 = abs(G2 - T2);

  if (diff1 < diff2) pont1++;
  else if (diff2 < diff1) pont2++;
  // ha egyforma → nincs pont

  // EREDMÉNY kijelzés
  lcd.clear();
  
  lcd.setCursor(0, 0);
  lcd.print("J1: ");
  lcd.print(pont1);
  lcd.print("p J2: ");
  lcd.print(pont2);
  lcd.print("p");

  lcd.setCursor(0, 1);
  lcd.print("Tav ");
  lcd.print(diff1, 1);
  lcd.print(" : ");
  lcd.print(diff2, 1);

  eredmenyHang();

  delay(5000);
}
