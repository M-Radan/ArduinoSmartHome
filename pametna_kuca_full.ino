#include<Servo.h>                                                     //uključivanje servo biblioteke
#include <Wire.h>                                                     // ova biblioteka omogućuje komunikaciju s uređajima
#include <LiquidCrystal_I2C.h>                                        //uključivanje LCD biblioteke
#include <dht.h>                                                      //uključivanje biblioteke za toplinu i vlažnost
LiquidCrystal_I2C lcd(0x27,2,1,0,4,5,6,7);                            //postavljanje LCD I2C adrese
dht DHT;                                                              //deklaliranje senzora temperature i vlage
Servo motor;                                                          // kreiranje servo objekta za upravljanje servo motorom
int pos = 0;                                                          // varijabla za pohranjivanje položaja servo motora
const int dht_dpin=A0;                                                //deklariranje konstantne vrijednosti dht_dpin na ulazu A0                            
int ledsoba1=4;                                                       //definiranje ledsoba1=4
int ledsoba2=7;                                                       //definiranje ledsoba2=7
int ledbor=2;                                                         //definiranje ledboravak=2
int ledkuh=6;                                                         //definiranje ledkuhinja=6
int ledulaz=5;                                                        //definiranje ledulaz=5
int fotopotkrov=A2;                                                   //definiranje fotootpornika potkrovlje=A2
int fotoulaz=A1;                                                      //definiranje fotootpornika ulaz=A1
int vent=11;                                                          //definiranje ventilatora=11
int stafotopotkrov;                                                   //inicijalizacija svjetlosti fotootpoika potkrovlja
int stafotoulaz;                                                      //inicijalizacija svjetlosti fotootponika ispred garaže

void setup() 
{
motor.attach(9);                                                      // spaja servo na pin 9 na servo objekt
Serial.begin(9600);                                                   //inicijalizacija serijske veze
lcd.begin (16,2);                                                     //16 stupaca i 2 reda na display-u 
lcd.setBacklightPin(3,POSITIVE);
lcd.setBacklight(HIGH);
Serial.println("Vlaznost i temperatura\n\n");                         //pošalji preko serijske veze tekst "Vlaznost i temperatura\n\n"
delay(1000);                                                          //čeka  1000ms
pinMode (ledsoba1,OUTPUT);                                            //postavi izvod ledsoba1 kao izlazni
pinMode (ledsoba2,OUTPUT);                                            //postavi izvod ledsoba2 kao izlazni
pinMode (ledbor,OUTPUT);                                              //postavi izvod ledbor kao izlazni
pinMode (ledkuh,OUTPUT);                                              //postavi izvod ledkuh kao izlazni
pinMode (ledulaz,OUTPUT);                                             //postavi izvod ledulaz kao izlazni
pinMode(fotopotkrov,INPUT);                                           //postavi izvod fotopotkrov kao ulazni
pinMode(fotoulaz,INPUT);                                              //postavi izvod fotoulaz kao ulazni 
pinMode(vent,OUTPUT);                                                 //postavi izvod vent kao izlazni
}

void loop() {
DHT.read11(dht_dpin);                                                 //pošalji preko serijske veze tekst "Vlaznost zraka = "
Serial.print("Vlaznost zraka = ");                                    //pošalji preko serijske veze vrijednost vlažnosti DHT.humidity
Serial.print(DHT.humidity);                                           //pošalji preko serijske veze vrijednost vlažnosti DHT.humidity
Serial.print("%  ");                                                  //pošalji preko serijske veze tekst "%  "
Serial.print("temperatura = ");                                       //pošalji preko serijske veze tekst "temperatura = "
Serial.print(DHT.temperature);                                        //pošalji preko serijske veze vrijednost temperature DHT.temperature
Serial.println("C  ");                                                //pošalji preko serijske veze tekst "C  "
delay(2000);                                                          //čeka  2000ms
lcd.setCursor ( 0, 0 );                                               //gore lijevo
lcd.print ("temperatura = ");                                         //pošalji na lcd tekst "temperatura = "
lcd.setCursor ( 0, 1 );                                               //dolje lijevo   
lcd.print (DHT.humidity);
stafotopotkrov=analogRead(fotopotkrov);                               //čitanje ulaznog pina fotopokrova (A2)
stafotoulaz=analogRead(fotoulaz);                                     //čitanje ulaznog pina fotoulaz (A1)
Serial.println(stafotopotkrov);                                       //pošalji preko serijske veze stafotopotkrov
Serial.println(stafotoulaz);                                          //pošalji preko serijske veze stafotoulaz
if(stafotopotkrov<700){                                               //ako je vrijednost svjetlosti očitane sa fotootpornika manja od 700
digitalWrite(ledsoba1, HIGH);                                         //uključuje (svijetli) se led dioda ledsoba1
digitalWrite(ledsoba2, HIGH);                                         //uključuje (svijetli) se led dioda ledsoba2
digitalWrite(ledbor, HIGH);                                           //uključuje (svijetli) se led dioda ledbor (boravak)
digitalWrite(ledkuh, HIGH);                                           //uključuje (svijetli) se led dioda ledkuh (kuhinja)
digitalWrite(ledulaz, HIGH);                                          //uključuje (svijetli) se led dioda ledulaz
delay(100);   }                                                       //čeka 100ms
else{                                                                 //ako je vrijednost svjetlosti očitane sa fotootpornika jednaka ili veća od 700
digitalWrite(ledsoba1, LOW);                                          //isključuje (ne svijetli) se led dioda ledsoba1 
digitalWrite(ledsoba2, LOW);                                          //isključuje (ne svijetli) se led dioda ledsoba2
digitalWrite(ledbor, LOW);                                            //isključuje (ne svijetli) se led dioda ledbor (boravak)
digitalWrite(ledkuh, LOW);                                            //isključuje (ne svijetli) se led dioda ledkuh (kuhinja)
digitalWrite(ledulaz, LOW);                                           //isključuje (ne svijetli) se led dioda ledulaz
delay(100);  }                                                        //čeka 100ms
if (DHT.temperature>=24){                                             //ako je vrijednost temperature očitane sa senzora temperature DHT 11 jednaka ili veća od 700
digitalWrite(vent,HIGH);                                              //uključuje (pali) se ventilator vent
delay(100);   }                                                       //čeka  100ms
else{                                                                 //ako je vrijednost temperature očitane sa senzora temperature DHT 11 jednaka manja od 700
digitalWrite(vent,LOW);                                               //isključuje (gasi) se ventilator vent
delay(100);  }                                                        //čeka 100ms
if (stafotoulaz<700){                                                 //ako je vrijednost očitana sa fotootpornika manja od 700
for (pos = 0; pos <= 120; pos += 1)                                   // ide od 0 stupnjeva do 120 stupnjeva (otvaranje garažnih vrata)
motor.write(pos);                                                     // kaže motoru da ide na poziciju u varijabli 'pos'
delay(3000);                                                          // čeka 3000ms da servo dosegne poziciju
for (pos = 120; pos >= 1; pos -= 1)                                   // ide od 120 stupnjeva do 0 stupnjeva (zatvaranje garažnih vrata)
motor.write(pos);                                                     // kaže motoru da ide na poziciju u varijabli 'pos'
delay(10);        }}                                                  // čeka 10ms da servo dosegne poziciju
