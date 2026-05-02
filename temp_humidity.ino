#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Si7021.h>
#include <DHT.h>

// Screen dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Hardware Setup
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
Adafruit_Si7021 sensor = Adafruit_Si7021();

// Define two display objects
Adafruit_SSD1306 display1(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_SSD1306 display2(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire1, -1);

void setup() {
  Serial.begin(115200);

  // Initialize Sensors
  dht.begin();
  if (!sensor.begin()) {
    Serial.println("Si7021 not found!");
  }

  // Initialize Bus 0 (Wire) - Use default pins
  Wire.begin(8, 9); 
  display1.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display1.clearDisplay();
  display1.setTextSize(1);
  display1.setTextColor(WHITE);

  // Initialize Bus 1 (Wire1) - Use custom pins
  Wire1.begin(17, 18);
  display2.begin(SSD1306_SWITCHCAPVCC, 0x3C, &Wire1);
  display2.clearDisplay();
  display2.setTextSize(1);
  display2.setTextColor(WHITE);
}

void loop() {
  // Read Data
  float hSi = sensor.readHumidity();
  float tSi = sensor.readTemperature();
  float hDht = dht.readHumidity();
  float tDht = dht.readTemperature();
// Update Display 1 (Si7021)
  display1.clearDisplay();
  display1.setTextSize(2); // Increased font size
  display1.setCursor(0, 7); // Shifted down 7px from top
  display1.println("Si7021");
  display1.setTextSize(2); // Optional: keep units smaller if needed, or remove for all size 2
  display1.print("T: "); display1.print(tSi); display1.println(" C");
  display1.print("H: "); display1.print(hSi); display1.println(" %");
  display1.display();

  // Update Display 2 (DHT11)
  display2.clearDisplay();
  display2.setTextSize(2);
  display2.setCursor(0, 7); // Shifted down 7px from top
  display2.println("DHT11");
  display2.setTextSize(2);
  display2.print("T: "); display2.print(tDht); display2.println(" C");
  display2.print("H: "); display2.print(hDht); display2.println(" %");
  display2.display();
  
  delay(2000);
}