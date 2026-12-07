// SMART TRAFFIC LIGHT CONTROLLER
// Arduino Mega + 4 Ultrasonic Sensors + 12 LEDs

// Ultrasonic Sensor Pins
const int trigPins[4] = {44, 7, 5, 31};
const int echoPins[4] = {42, 6, 4, 29};

// Traffic LED Pins
const int redPins[4]    = {13, 46, 23, 10};
const int yellowPins[4] = {12, 48, 25, 9};
const int greenPins[4]  = {11, 50, 27, 8};

byte selectedRoad = 0;
byte signals = 0;

// Show Traffic Lights
// 0 = Red, 1 = Yellow, 2 = Green

void showLights(byte road, byte color) {
  for (int i = 0; i < 4; i++) {

    digitalWrite(redPins[i],
      (i == road && color != 0) ? LOW : HIGH);

    digitalWrite(yellowPins[i],
      (i == road && color == 1) ? HIGH : LOW);

    digitalWrite(greenPins[i],
      (i == road && color == 2) ? HIGH : LOW);
  }
}

// Read Ultrasonic Distance
long readDistance(int sensor) {

  digitalWrite(trigPins[sensor], LOW);
  delayMicroseconds(3);

  digitalWrite(trigPins[sensor], HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPins[sensor], LOW);

  long duration = pulseIn(echoPins[sensor], HIGH, 30000);

  if (duration == 0) return 400;

  return duration * 0.0343 / 2;
}

// Detect Traffic Density
int detectTraffic(long distance) {

  if (distance <= 15) return 3;
  if (distance <= 30) return 2;
  if (distance <= 50) return 1;

  return 0;
}

void setup() {

  Serial.begin(9600);

  for (int i = 0; i < 4; i++) {

    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);

    pinMode(redPins[i], OUTPUT);
    pinMode(yellowPins[i], OUTPUT);
    pinMode(greenPins[i], OUTPUT);

    digitalWrite(trigPins[i], LOW);
  }

  // Initially all roads RED
  showLights(0, 0);
}

void loop() {

  int density[4];
  int maxDensity = -1;

  // Read all four roads
  for (int i = 0; i < 4; i++) {

    long distance = readDistance(i);

    density[i] = detectTraffic(distance);

    Serial.print("Road ");
    Serial.print(i + 1);
    Serial.print(" Density: ");
    Serial.println(density[i]);

    delay(60);
  }

  // Select highest traffic road
  selectedRoad = 0;
  maxDensity = -1;

  for (int step = 0; step < 4; step++) {

    int road = (signals + step) % 4;

    if (density[road] > maxDensity) {

      maxDensity = density[road];
      selectedRoad = road;
    }
  }

  // Green time based on traffic
  int seconds = 5 + (maxDensity * 5);

  Serial.print("GREEN ROAD: ");
  Serial.println(selectedRoad + 1);

  // Green Signal
  showLights(selectedRoad, 2);
  delay(seconds * 1000UL);

  // Yellow Signal
  showLights(selectedRoad, 1);
  delay(2000);

  // All Roads Red
  showLights(selectedRoad, 0);
  delay(1000);

  signals = (selectedRoad + 1) % 4;
}
