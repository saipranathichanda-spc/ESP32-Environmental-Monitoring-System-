
#include "DHT.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define DHTPIN 4
#define DHTTYPE DHT22

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define AIR_PIN 34
#define GREEN_LED 18
#define RED_LED 19
#define BUZZER 23

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

DHT dht(DHTPIN, DHTTYPE);

struct DHTData {
  float temperature;
  float humidity;
};

QueueHandle_t dhtQueue;
QueueHandle_t airQueue;

// Function declaration
void updateOLED(float temperature, float humidity, int airQuality);


// ---------------- DHT TASK ----------------

void dhtTask(void *parameter) {
  while (true) {

    DHTData data;

    data.temperature = dht.readTemperature();
    data.humidity = dht.readHumidity();

    if (!isnan(data.temperature) && !isnan(data.humidity)) {

      xQueueOverwrite(dhtQueue, &data);

      Serial.print("[DHT TASK] Temperature: ");
      Serial.print(data.temperature);
      Serial.print(" C | Humidity: ");
      Serial.println(data.humidity);
    }

    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}


// ---------------- AIR QUALITY TASK ----------------

void airQualityTask(void *parameter) {
  while (true) {

    int reading = analogRead(AIR_PIN);

    xQueueOverwrite(airQueue, &reading);

    Serial.print("[AIR TASK] Air Quality ADC: ");
    Serial.println(reading);

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}


// ---------------- ALERT TASK ----------------

void alertTask(void *parameter) {

  DHTData receivedDHT;
  int receivedAirQuality;

  float temp = 0;
  float hum = 0;
  int air = 0;

  bool dhtReceived = false;
  bool airReceived = false;

  while (true) {

    if (xQueueReceive(dhtQueue, &receivedDHT, 0) == pdTRUE) {
      temp = receivedDHT.temperature;
      hum = receivedDHT.humidity;
      dhtReceived = true;
    }

    if (xQueueReceive(airQueue, &receivedAirQuality, 0) == pdTRUE) {
      air = receivedAirQuality;
      airReceived = true;
    }

    if (dhtReceived && airReceived) {

      updateOLED(temp, hum, air);

      Serial.print("[ALERT CHECK] Temp: ");
      Serial.print(temp);
      Serial.print(" | Humidity: ");
      Serial.print(hum);
      Serial.print(" | Air: ");
      Serial.println(air);

      if (temp > 35 || hum > 70 || air > 2500) {

        Serial.println(">>> ALERT CONDITION DETECTED <<<");

        digitalWrite(GREEN_LED, LOW);
        digitalWrite(RED_LED, HIGH);

        tone(BUZZER, 2000);

      } else {

        Serial.println("[ALERT TASK] NORMAL");

        digitalWrite(GREEN_LED, HIGH);
        digitalWrite(RED_LED, LOW);

        noTone(BUZZER);
      }
    }

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}


// ---------------- OLED FUNCTION ----------------

void updateOLED(float temperature, float humidity, int airQuality) {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.println("ENVIRONMENT MONITOR");
  display.println("---------------------");

  display.print("Temp: ");
  display.print(temperature);
  display.println(" C");

  display.print("Humidity: ");
  display.print(humidity);
  display.println(" %");

  display.print("Air Quality: ");
  display.println(airQuality);

  if (temperature > 35 || humidity > 70 || airQuality > 2500) {
    display.println("STATUS: ALERT!");
  } else {
    display.println("STATUS: NORMAL");
  }

  display.display();
}


// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);
  Serial.println("SYSTEM STARTED");

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  dht.begin();

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");

    while (true) {
      delay(1000);
    }
  }

  // Startup LED test
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, HIGH);
  delay(1000);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  // Create queues before starting tasks
  dhtQueue = xQueueCreate(1, sizeof(DHTData));
  airQueue = xQueueCreate(1, sizeof(int));

  if (dhtQueue == NULL || airQueue == NULL) {
    Serial.println("Queue creation failed!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("Queues initialized");

  // Create DHT task
  BaseType_t dhtTaskStatus = xTaskCreate(
    dhtTask,
    "DHT Task",
    4096,
    NULL,
    2,
    NULL
  );

  // Create Air Quality task
  BaseType_t airTaskStatus = xTaskCreate(
    airQualityTask,
    "Air Quality Task",
    2048,
    NULL,
    2,
    NULL
  );

  // Create Alert task
  BaseType_t alertTaskStatus = xTaskCreate(
    alertTask,
    "Alert Task",
    4096,
    NULL,
    3,
    NULL
  );

  if (dhtTaskStatus != pdPASS ||
      airTaskStatus != pdPASS ||
      alertTaskStatus != pdPASS) {

    Serial.println("Task creation failed!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("All three tasks created successfully");
}


// ---------------- MAIN LOOP ----------------

void loop() {
  vTaskDelay(pdMS_TO_TICKS(1000));
}
