// Slow load test — 10 mm moves at a crawl.
//
// If the axis will not move at this speed, the problem is mechanical
// (binding, belt tension, loose pulley) or the current limit.
// If it moves here but not in the fast test, the problem is speed/torque.

const int EN = 8;
const int MOTORS = 3;
const int stepPin[MOTORS] = {2, 3, 4};
const int dirPin[MOTORS]  = {5, 6, 7};

const int   N        = 800;    // 10 mm at 80 steps/mm
const float V_START  = 100.0;  // steps/s  (1.25 mm/s)
const float V_MAX    = 600.0;  // steps/s  (7.5 mm/s)
const int   PULSE_US = 5;

float smoothstep(float t) {
  if (t < 0) t = 0;
  if (t > 1) t = 1;
  return t * t * (3.0 - 2.0 * t);
}

void moveAll(bool forward) {
  for (int m = 0; m < MOTORS; m++) digitalWrite(dirPin[m], forward ? HIGH : LOW);
  delayMicroseconds(20);

  unsigned long next = micros();
  for (int i = 0; i < N; i++) {
    float p = (float)i / (float)(N - 1);
    float f;
    if (p < 0.3)       f = smoothstep(p / 0.3);
    else if (p < 0.7)  f = 1.0;
    else               f = smoothstep((1.0 - p) / 0.3);

    float v = V_START + (V_MAX - V_START) * f;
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
  Serial.println("SLOW test: 10 mm moves, 1.25 -> 7.5 mm/s");
  delay(1500);
}

void loop() {
  Serial.println("forward");
  moveAll(true);
  delay(1000);
  Serial.println("reverse");
  moveAll(false);
  delay(1000);
}
