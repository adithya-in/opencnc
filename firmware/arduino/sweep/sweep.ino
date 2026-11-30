// Speed sweep — find the highest smooth step rate at 1/16.
//
// For each target rate it runs a short S-curve move: ramp from 100 steps/s
// up to the target, cruise, ramp back down. Prints the rate before each move
// so you can note which one starts to buzz.

const int EN = 8;
const int MOTORS = 3;
const int stepPin[MOTORS] = {2, 3, 4};
const int dirPin[MOTORS]  = {5, 6, 7};

const int   N        = 800;   // 10 mm at 80 steps/mm
const int   PULSE_US = 5;

const float RATES[] = {200, 400, 600, 800, 1000, 1500, 2000, 2500, 3000, 3500};
const int   NRATES  = sizeof(RATES) / sizeof(RATES[0]);

float smoothstep(float t) {
  if (t < 0) t = 0;
  if (t > 1) t = 1;
  return t * t * (3.0 - 2.0 * t);
}

void moveAll(bool forward, float vmax) {
  for (int m = 0; m < MOTORS; m++) digitalWrite(dirPin[m], forward ? HIGH : LOW);
  delayMicroseconds(20);

  unsigned long next = micros();
  for (int i = 0; i < N; i++) {
    float p = (float)i / (float)(N - 1);
    float f;
    if (p < 0.3)       f = smoothstep(p / 0.3);
    else if (p < 0.7)  f = 1.0;
    else               f = smoothstep((1.0 - p) / 0.3);

    float v = 100.0 + (vmax - 100.0) * f;
    if (v < 50) v = 50;
    unsigned long interval = (unsigned long)(1000000.0 / v);

    while ((long)(micros() - next) < 0) { }

    for (int m = 0; m < MOTORS; m++) digitalWrite(stepPin[m], HIGH);
    delayMicroseconds(PULSE_US);
    for (int m = 0; m < MOTORS; m++) digitalWrite(stepPin[m], LOW);

    next += interval;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(EN, OUTPUT);
  digitalWrite(EN, LOW);
  for (int m = 0; m < MOTORS; m++) {
    pinMode(stepPin[m], OUTPUT);
    pinMode(dirPin[m], OUTPUT);
    digitalWrite(stepPin[m], LOW);
    digitalWrite(dirPin[m], LOW);
  }
  Serial.println();
  Serial.println("SPEED SWEEP (1/16, 80 steps/mm)");
  delay(1500);
}

void loop() {
  for (int r = 0; r < NRATES; r++) {
    Serial.print("rate ");
    Serial.print(RATES[r], 0);
    Serial.print(" steps/s  (");
    Serial.print(RATES[r] / 80.0, 1);
    Serial.println(" mm/s) forward");
    moveAll(true, RATES[r]);
    delay(600);

    for (int r2 = 0; r2 < 0; r2++) {}   // placeholder

    Serial.print("rate ");
    Serial.print(RATES[r], 0);
    Serial.println(" reverse");
    moveAll(false, RATES[r]);
    delay(900);
  }
  Serial.println("--- sweep complete, repeating ---");
  delay(2000);
}
