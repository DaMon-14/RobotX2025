#include <QTRSensors.h>   
//minen 7.74 12 40 165
// Atentie !senzorul sa fie orientat spre exterior
QTRSensors qtr;
const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];
int MOTOR1_PIN1 = 3;
int MOTOR1_PIN2 = 5;
int MOTOR2_PIN1 = 9;
int MOTOR2_PIN2 = 6;
int vitezaMS;
int vitezaMD;
 int viteza_croaziera=60   ; /// se creste pana la maxim 255; 200
int poz_ref=35;

float Kp=1 ;  //se poate modifica  (acceleratie) valoare prea mare duce la instabilitate 10
float Kd=1 ;  //se poate modifica   (frana/redresare) valoare prea mare duce la instabilitate //to increase kd//fully charg ed battery 30
int eroare;
int eroare_ant;
int derivativ; 
int comanda;

void setup()
{
  Serial.begin(9600);
  pinMode(MOTOR1_PIN1, OUTPUT);
  pinMode(MOTOR1_PIN2, OUTPUT);
  pinMode(MOTOR2_PIN1, OUTPUT);
  pinMode(MOTOR2_PIN2, OUTPUT);
  // configure the sensors 
  qtr.setTypeAnalog();
  qtr.setSensorPins((const uint8_t[]){A0, A1, A2, A3, A4, A5,A6,A7}, SensorCount);
  qtr.setEmitterPin(2);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // turn on Arduino's LED to indicate we are in calibration mode
  for (uint16_t i = 0; i < 300; i++)
  {
    qtr.calibrate();
  }
  digitalWrite(LED_BUILTIN, LOW); // turn off Arduino's LED to indicate we are through with calibration

  delay(1000);
}
void loop()
{
  uint16_t position = qtr.readLineBlack(sensorValues)/100;
 Serial.println(position);
  eroare=poz_ref-position;
  derivativ=eroare-eroare_ant;
  comanda=Kp*eroare+Kd*derivativ;
  vitezaMS=viteza_croaziera+comanda;
  vitezaMD=viteza_croaziera-comanda;
  if(vitezaMS>=255)
  {
    vitezaMS=255;
  }
  if(vitezaMD>=255)
  {
    vitezaMD=255;
  }
  if(vitezaMS<=-255)
  {
    vitezaMS=-255;
  }
  if(vitezaMD<=-255)
  {
    vitezaMD=-255;
  }
  go(vitezaMS,vitezaMD);
  eroare_ant=eroare;
}

void go(int speedLeft, int speedRight) {
  if (speedLeft > 0) {
    analogWrite(MOTOR1_PIN1, speedLeft);
    digitalWrite(MOTOR1_PIN2, LOW);
  }
  else {
    digitalWrite(MOTOR1_PIN1, LOW);
    analogWrite(MOTOR1_PIN2, -speedLeft);
  }
  if (speedRight > 0) {
    analogWrite(MOTOR2_PIN1, speedRight);
    digitalWrite(MOTOR2_PIN2, LOW);

  }else {
    digitalWrite(MOTOR2_PIN1, LOW);
    analogWrite(MOTOR2_PIN2, -speedRight);
  }
}
