#define PIR_PIN 27
#define LDR_PIN 35
#define MOSFET_PIN 25
#define RELAY_PIN 26
#define TX_PIN 17
#define RX_PIN 16

const int MIN_LIGHT = 1100;
const int MAX_LIGHT = 4095;

const unsigned long OFF_TIME = 10000;
const unsigned long PWM_INTERVAL = 200;
const unsigned long SERIAL_INTERVAL = 1000;

unsigned long lastMotion = 0;
unsigned long lastPWM = 0;
unsigned long lastSerial = 0;

bool occupied = false;
bool motionRegistered = false;
bool fanStatus = false;
bool pwmReady = false;

float lightPercentage = 0;
float ledPercentage = 0;

int lightValue = 0;
int pwm = 0;
int previousPWM = 0;
int pir = 0;

void sendData()
{
  Serial2.print("DATA,");
  Serial2.print(occupied);
  Serial2.print(",");
  Serial2.print(lightValue);
  Serial2.print(",");
  Serial2.print(lightPercentage, 1);
  Serial2.print(",");
  Serial2.print(pwm);
  Serial2.print(",");
  Serial2.print(ledPercentage, 1);
  Serial2.print(",");
  Serial2.println(fanStatus);
}

void setup()
{
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);

  pinMode(PIR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(MOSFET_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(MOSFET_PIN, LOW);
  digitalWrite(RELAY_PIN, LOW);

  analogReadResolution(12);

  pwmReady = ledcAttach(MOSFET_PIN, 1000, 8);

  if (pwmReady)
  {
    ledcWrite(MOSFET_PIN, 0);
    Serial.println("PWM READY");
  }
  else
  {
    Serial.println("PWM ERROR");
  }

  Serial.println("SMART OFFICE ENERGY SYSTEM");
  Serial.println("MASTER UART READY");

  for (int i = 60; i > 0; i--)
  {
    Serial.print("PIR Calibration: ");
    Serial.println(i);

    Serial2.print("CAL,");
    Serial2.println(i);

    delay(1000);
  }

  Serial.println("SYSTEM READY");
  Serial2.println("READY");
}

void loop()
{
  unsigned long now = millis();

  bool previousOccupied = occupied;

  pir = digitalRead(PIR_PIN);

  if (pir == HIGH)
  {
    lastMotion = now;
    motionRegistered = true;
  }

  occupied = motionRegistered &&
             (now - lastMotion < OFF_TIME);

  if (fanStatus != occupied)
  {
    fanStatus = occupied;
    digitalWrite(RELAY_PIN, fanStatus ? HIGH : LOW);
  }

  if (now - lastPWM >= PWM_INTERVAL ||
      previousOccupied != occupied)
  {
    lastPWM = now;

    lightValue = analogRead(LDR_PIN);

    lightPercentage = constrain(
      100.0 * (lightValue - MIN_LIGHT) /
      (MAX_LIGHT - MIN_LIGHT),
      0.0, 100.0
    );

    if (occupied && pwmReady)
    {
      pwm = round(
        255.0 * (1.0 - lightPercentage / 100.0)
      );

      if (lightValue <= MIN_LIGHT)
      {
        pwm = 255;
      }

      if (lightValue >= MAX_LIGHT)
      {
        pwm = 0;
      }
    }
    else
    {
      pwm = 0;
    }

    if (pwmReady && pwm != previousPWM)
    {
      ledcWrite(MOSFET_PIN, pwm);
      previousPWM = pwm;
    }

    ledPercentage = pwm * 100.0 / 255.0;
  }

  if (now - lastSerial >= SERIAL_INTERVAL ||
      previousOccupied != occupied)
  {
    lastSerial = now;

    sendData();

    Serial.println("==========================");

    Serial.print("Office: ");
    Serial.println(occupied ? "OCCUPIED" : "EMPTY");

    Serial.print("PIR: ");
    Serial.println(pir);

    Serial.print("LDR ADC: ");
    Serial.println(lightValue);

    Serial.print("Ambient Light: ");
    Serial.print(lightPercentage, 1);
    Serial.println("%");

    Serial.print("PWM: ");
    Serial.print(pwm);
    Serial.println("/255");

    Serial.print("LED PWM: ");
    Serial.print(ledPercentage, 1);
    Serial.println("%");

    Serial.print("MOSFET: ");
    Serial.println(pwm > 0 ? "ON" : "OFF");

    Serial.print("Fan: ");
    Serial.println(fanStatus ? "ON" : "OFF");

    Serial.print("Free Heap: ");
    Serial.print(ESP.getFreeHeap());
    Serial.println(" bytes");

    Serial.print("Uptime: ");
    Serial.print(millis() / 1000);
    Serial.println(" seconds");

    Serial.println("DATA SENT TO SLAVE");

    Serial.println("==========================");
  }

  delay(10);
}
