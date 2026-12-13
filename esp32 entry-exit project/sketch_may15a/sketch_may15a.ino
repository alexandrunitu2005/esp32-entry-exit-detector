#define SENSOR_A_PIN 34       
#define SENSOR_B_PIN 35       

#define LED_RED_PIN 25        
#define LED_GREEN_PIN 27      
unsigned long lastTriggerTime = 0;
const unsigned long timeout = 2000; 
int state = 0;

void setup() {
  Serial.begin(115200);

  pinMode(SENSOR_A_PIN, INPUT);
  pinMode(SENSOR_B_PIN, INPUT);

  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);

  digitalWrite(LED_RED_PIN, LOW);
  digitalWrite(LED_GREEN_PIN, LOW);
}

void loop() {
  bool sensorA = digitalRead(SENSOR_A_PIN) == LOW; 
  bool sensorB = digitalRead(SENSOR_B_PIN) == LOW;
  unsigned long currentTime = millis();

  switch (state) {
    case 0: 
      if (sensorA) {
        state = 1; 
        lastTriggerTime = currentTime;
      } else if (sensorB) {
        state = 2; 
        lastTriggerTime = currentTime;
      }
      break;

    case 1: 
      if (sensorB && (currentTime - lastTriggerTime < timeout)) {
        Serial.println(">> INTRARE detectata");
        aprindeLedVerde();
        state = 0;
      }
      break;

    case 2: 
      if (sensorA && (currentTime - lastTriggerTime < timeout)) {
        Serial.println("<< IESIRE detectata");
        aprindeLedRosu();
        state = 0;
      }
      break;
  }

  if (currentTime - lastTriggerTime > timeout) {
    state = 0;
  }

  delay(50); 
}

void aprindeLedVerde() {
  digitalWrite(LED_GREEN_PIN, HIGH);
  digitalWrite(LED_RED_PIN, LOW);
  delay(1500); 
  digitalWrite(LED_GREEN_PIN, LOW);
}

void aprindeLedRosu() {
  digitalWrite(LED_RED_PIN, HIGH);
  digitalWrite(LED_GREEN_PIN, LOW);
  delay(1500); 
  digitalWrite(LED_RED_PIN, LOW);
}
