#include <U8g2lib.h>
#include <Wire.h>
#include <math.h>
#include <PID_v1.h>

// OLED setup
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, 6, 5);
int width = 72;
int height = 40;
int xOffset = 28;
int yOffset = 24;

// thermistor setup
int ThermistorPin = 2; // ADC thermistor
float R1 = 10000;      // pull-up resistor value (100K Ohm)
float c1 = 1.009249522e-03;
float c2 = 2.378405444e-04;
float c3 = 2.019202697e-07;
float Tc;

// PID setup
int HeaterPin = 0;      // heatbed pwm output
double Setpoint = 25.0; // set temp °C
double Input, Output;
double Kp = 20.0, Ki = 5.0, Kd = 1.0;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

void setup()
{
  Serial.begin(115200);

  // OLED init
  u8g2.begin();
  u8g2.setContrast(255);
  u8g2.setBusClock(400000);
  u8g2.setFont(u8g2_font_ncenB10_tr);

  pinMode(HeaterPin, OUTPUT);

  myPID.SetOutputLimits(0, 255);
  myPID.SetMode(AUTOMATIC);
}

void loop()
{
  // read thermistor
  int Vo = analogRead(ThermistorPin);
  if (Vo == 0)
  {
    Serial.println("ADC-Wert = 0, Verdrahtung prüfen!");
    return;
  }
  float R2 = R1 * (4095.0 / (float)Vo - 1.0);
  float logR2 = log(R2);
  float inv_T = c1 + c2 * logR2 + c3 * pow(logR2, 3);
  Tc = (1.0 / inv_T) - 273.15;

  // PID input
  Input = Tc;
  myPID.Compute();

  // heatbed (PWM)
  analogWrite(HeaterPin, (int)Output);

  // debug
  Serial.printf("Set: %.2f °C | Act: %.2f °C | PWM: %.0f\n", Setpoint, Tc, Output);

  // OLED
  u8g2.clearBuffer();
  u8g2.drawFrame(xOffset, yOffset, width, height);
  u8g2.setCursor(xOffset + 5, yOffset + 20);
  u8g2.printf("Ist: %.2fC", Tc);
  u8g2.setCursor(xOffset + 5, yOffset + 36);
  u8g2.printf("Soll: %.2fC", Setpoint);
  u8g2.sendBuffer();

  delay(500);
}