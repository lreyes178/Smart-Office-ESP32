#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define SDA_PIN 21
#define SCL_PIN 22
#define RX_PIN 16
#define TX_PIN 17

int occupied = 0;
int lightValue = 0;
int pwm = 0;
int fanStatus = 0;

float lightPercentage = 0;
float ledPercentage = 0;

int displayPage = 0;

bool dataReceived = false;
bool calibrating = false;
bool refreshLCD = true;

unsigned long lastLCD = 0;
unsigned long lastData = 0;

const unsigned long LCD_INTERVAL = 3000;
const unsigned long CONNECTION_TIMEOUT = 5000;

char buffer[100];
int bufferIndex = 0;
bool discardLine = false;

char previousLine[2][17] = {"", ""};

void writeLCD(byte row, const char* text)
{
  char line[17];

  snprintf(line, sizeof(line), "%-16.16s", text);

  if (strcmp(previousLine[row], line) != 0)
  {
    lcd.setCursor(0, row);
    lcd.print(line);
    strcpy(previousLine[row], line);
  }
}

void processData(char* message)
{
  Serial.print("Received: ");
  Serial.println(message);

  if (strncmp(message, "CAL,", 4) == 0)
  {
    int seconds = atoi(message + 4);

    char line[17];

    snprintf(line, sizeof(line),
             "Wait: %d sec", seconds);

    writeLCD(0, "PIR CALIBRATION");
    writeLCD(1, line);

    calibrating = true;
    dataReceived = false;
    lastData = millis();

    return;
  }

  if (strcmp(message, "READY") == 0)
  {
    calibrating = false;
    dataReceived = false;
    lastData = millis();

    writeLCD(0, "SYSTEM READY");
    writeLCD(1, "WAITING DATA");

    return;
  }

  int newOccupied;
  int newADC;
  int newPWM;
  int newFan;

  float newLight;
  float newLED;

  int result = sscanf(
    message,
    "DATA,%d,%d,%f,%d,%f,%d",
    &newOccupied,
    &newADC,
    &newLight,
    &newPWM,
    &newLED,
    &newFan
  );

  if (result == 6 &&
      newOccupied >= 0 && newOccupied <= 1 &&
      newADC >= 0 && newADC <= 4095 &&
      newPWM >= 0 && newPWM <= 255 &&
      newLight >= 0 && newLight <= 100 &&
      newLED >= 0 && newLED <= 100 &&
      newFan >= 0 && newFan <= 1)
  {
    if (occupied != newOccupied || !dataReceived)
    {
      displayPage = 0;
      refreshLCD = true;
    }

    occupied = newOccupied;
    lightValue = newADC;
    lightPercentage = newLight;
    pwm = newPWM;
    ledPercentage = newLED;
    fanStatus = newFan;

    dataReceived = true;
    calibrating = false;
    lastData = millis();
  }
  else
  {
    Serial.println("INVALID DATA");
  }
}

void receiveData()
{
  while (Serial2.available())
  {
    char character = Serial2.read();

    if (character == '\n')
    {
      if (!discardLine && bufferIndex > 0)
      {
        buffer[bufferIndex] = '\0';
        processData(buffer);
      }

      bufferIndex = 0;
      discardLine = false;
    }
    else if (character != '\r' && !discardLine)
    {
      if (bufferIndex < sizeof(buffer) - 1)
      {
        buffer[bufferIndex++] = character;
      }
      else
      {
        bufferIndex = 0;
        discardLine = true;
      }
    }
  }
}

void updateLCD()
{
  char line1[17];
  char line2[17];

  if (!occupied)
  {
    writeLCD(0, "OFFICE EMPTY");
    writeLCD(1, "ALL LOADS OFF");

    displayPage = 0;

    return;
  }

  switch (displayPage)
  {
    case 0:

      writeLCD(0, "OFFICE OCCUPIED");

      writeLCD(1,
               fanStatus ? "AC: ON" : "AC: OFF");

      break;

    case 1:

      snprintf(line1, sizeof(line1),
               "Ambient: %.1f%%", lightPercentage);

      snprintf(line2, sizeof(line2),
               "LED: %.1f%%", ledPercentage);

      writeLCD(0, line1);
      writeLCD(1, line2);

      break;

    case 2:

      snprintf(line1, sizeof(line1),
               "LDR ADC: %d", lightValue);

      snprintf(line2, sizeof(line2),
               "PWM: %d/255", pwm);

      writeLCD(0, line1);
      writeLCD(1, line2);

      break;
  }

  displayPage++;

  if (displayPage >= 3)
  {
    displayPage = 0;
  }
}

void setup()
{
  Serial.begin(115200);

  Serial2.begin(9600, SERIAL_8N1,
                RX_PIN, TX_PIN);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  delay(500);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  writeLCD(0, "SMART OFFICE");
  writeLCD(1, "SLAVE READY");

  Serial.println("SMART OFFICE SLAVE");
  Serial.println("LCD I2C: 0x27");

  delay(2000);

  writeLCD(0, "WAITING MASTER");
  writeLCD(1, "UART 9600 BPS");

  lastData = millis();
}

void loop()
{
  receiveData();

  unsigned long now = millis();

  if (now - lastData >= CONNECTION_TIMEOUT)
  {
    writeLCD(0, "CONNECTION LOST");
    writeLCD(1, "WAITING MASTER");

    dataReceived = false;
    calibrating = false;
    refreshLCD = true;
    displayPage = 0;
  }
  else if (!calibrating && dataReceived)
  {
    if (now - lastLCD >= LCD_INTERVAL ||
        refreshLCD)
    {
      lastLCD = now;
      refreshLCD = false;

      updateLCD();
    }
  }

  delay(10);
}
