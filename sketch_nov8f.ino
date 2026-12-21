#include <REAL_TIME_DATA_inferencing.h>

// Exact Edge Impulse trained library header

#include<Wire.h>
#define BLYNK_TEMPLATE_ID "TMPL32_AREORm"
#define BLYNK_TEMPLATE_NAME "Fall Detector"
#define BLYNK_AUTH_TOKEN "R-HVOMDMnemTOvJDDjhheDTzyQcXjIC1"
#include <BlynkSimpleEsp32.h>

const int MPU_addr = 0x68;
const int BUZZER_PIN = 4;

char auth[] = BLYNK_AUTH_TOKEN;
const char *ssid = "realme 11x 5G";
const char *pass = "HareKrishna";

int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;

// Edge Impulse Feature Buffer (2 seconds @ 50Hz = 100 samples x 3 axes)
float features[EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE];

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin(21, 22);
  Wire.beginTransmission(MPU_addr);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  // --- NON-BLOCKING WI-FI & BLYNK SETUP ---
  Serial.print("Attempting Wi-Fi connection");
  WiFi.begin(ssid, pass);

  int wifi_attempts = 0;
  // Wait up to 6 seconds (12 * 500ms) for Wi-Fi
  while (WiFi.status() != WL_CONNECTED && wifi_attempts < 12) {
    delay(500);
    Serial.print(".");
    wifi_attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi Connected! Configuring Blynk...");
    Blynk.config(auth);
    Blynk.connect(3000); // Try connecting to Blynk server for up to 3 seconds
  } else {
    Serial.println("\nNo Wi-Fi found. Running in OFFLINE Edge AI mode!");
  }

  Serial.println("\n=== ESP32 TinyML Edge AI Fall Detector Ready ===");
}

void loop() {
  // Only process Blynk background tasks if online
  if (Blynk.connected()) {
    Blynk.run();
  }

  float last_amp = 0.0;

  // 1. Collect 2 seconds of sensor data into TinyML feature buffer (strictly 50Hz)
  for (size_t ix = 0; ix < EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE; ix += 3) {
    mpu_read();
    
    // Normalize raw accelerometer values (in g's)
    features[ix + 0] = (float)AcX / 16384.00;
    features[ix + 1] = (float)AcY / 16384.00;
    features[ix + 2] = (float)AcZ / 16384.00;

    last_amp = sqrt(pow(features[ix + 0], 2) + pow(features[ix + 1], 2) + pow(features[ix + 2], 2));

    delay(20); // 50 Hz sampling rate (20ms)
  }

  // Update raw magnitude telemetry on Blynk Gauge (V0) once per window if online
  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, (int)(last_amp * 10));
  }

  // 2. Package buffer for TinyML Classifier
  signal_t signal;
  int err = numpy::signal_from_buffer(features, EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE, &signal);
  if (err != 0) {
    Serial.printf("Error creating signal from buffer (%d)\n", err);
    return;
  }

  // 3. Run TinyML Neural Network Inference ON-BOARD ESP32
  ei_impulse_result_t result = { 0 };
  EI_IMPULSE_ERROR r = run_classifier(&signal, &result, false);
  if (r != 0) {
    Serial.printf("ERR: Failed to run classifier (%d)\n", r);
    return;
  }

  // 4. Evaluate AI Confidence Scores (fall, idle, walking)
  Serial.println("\n--- TinyML Inference Results ---");
  float fall_confidence = 0.0;
  
  for (size_t ix = 0; ix < EI_CLASSIFIER_LABEL_COUNT; ix++) {
    Serial.printf("Label: %s | Confidence: %.2f\n", result.classification[ix].label, result.classification[ix].value);
    
    if (strcmp(result.classification[ix].label, "fall") == 0) {
      fall_confidence = result.classification[ix].value;
    }
  }

  // 5. Trigger Alert ONLY if "fall" Probability >= 80%
  if (fall_confidence >= 0.80) {
    Serial.println("\n🚨 EDGE AI CONFIRMED FALL DETECTED! 🚨\n");

    // Send Alert to Blynk Dashboard ONLY if connected
    if (Blynk.connected()) {
      Blynk.virtualWrite(V1, 255);
      Blynk.logEvent("fall_alert", "Edge AI Alert: Fall Confirmed!");
    }

    // Hardware Buzzer Beep (Works both ONLINE and OFFLINE)
    for (int i = 0; i < 6; i++) {
      digitalWrite(BUZZER_PIN, HIGH);
      delay(500);
      digitalWrite(BUZZER_PIN, LOW);
      delay(200);
    }

    if (Blynk.connected()) {
      Blynk.virtualWrite(V1, 0);
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void mpu_read() {
  Wire.beginTransmission(MPU_addr);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_addr, 14, true);

  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();
  Tmp = Wire.read() << 8 | Wire.read();
  GyX = Wire.read() << 8 | Wire.read();
  GyY = Wire.read() << 8 | Wire.read();
  GyZ = Wire.read() << 8 | Wire.read();
}