// -------- RANDOM BLINK PINS --------
const int randomPins[] = {2, 3, 4};
const int numRandomPins = 3;

// -------- SEQUENCE PINS --------
const int seqPins[] = {5, 6, 7};
const int numSeqPins = 3;

// -------- RANDOM STATE --------
struct PinState {
  bool isOn;
  unsigned long lastChange;
  unsigned long interval;
  unsigned long nextStartDelay;
  bool active;
};

PinState states[numRandomPins];

// -------- SEQUENCE STATE --------
int seqIndex = 0;
bool seqState = false; // ON/OFF state
unsigned long seqLastChange = 0;
unsigned long seqInterval = 500; // default speed

unsigned long now;

void setup() {
  randomSeed(analogRead(A0));

  // Random pins setup
  for (int i = 0; i < numRandomPins; i++) {
    pinMode(randomPins[i], OUTPUT);
    digitalWrite(randomPins[i], LOW);

    states[i].isOn = false;
    states[i].active = false;
    states[i].lastChange = 0;
    states[i].interval = 0;
    states[i].nextStartDelay = random(1000, 7000);
  }

  // Sequence pins setup
  for (int i = 0; i < numSeqPins; i++) {
    pinMode(seqPins[i], OUTPUT);
    digitalWrite(seqPins[i], LOW);
  }
}

void loop() {
  now = millis();

  // ---------------- RANDOM BEHAVIOR ----------------
  for (int i = 0; i < numRandomPins; i++) {
    PinState &s = states[i];

    if (!s.active) {
      if (now - s.lastChange >= s.nextStartDelay) {
        s.active = true;
        s.isOn = true;
        digitalWrite(randomPins[i], HIGH);

        s.interval = random(300, 900);
        s.lastChange = now;
      }
      continue;
    }

    if (now - s.lastChange >= s.interval) {
      s.isOn = !s.isOn;
      digitalWrite(randomPins[i], s.isOn ? HIGH : LOW);

      s.lastChange = now;

      if (s.isOn) {
        s.interval = random(300, 10000);
      } else {
        s.interval = random(200, 800);
      }

      if (!s.isOn && random(0, 10) > 7) {
        s.active = false;
        s.nextStartDelay = random(2000, 15000);
        digitalWrite(randomPins[i], LOW);
      }
    }
  }

  // ---------------- SEQUENCE BEHAVIOR (D5-D7) ----------------
  if (now - seqLastChange >= seqInterval) {

    // turn all OFF first
    for (int i = 0; i < numSeqPins; i++) {
      digitalWrite(seqPins[i], LOW);
    }

    if (seqState) {
      // turn ON current pin
      digitalWrite(seqPins[seqIndex], HIGH);

      // move to next pin in sequence
      seqIndex++;
      if (seqIndex >= numSeqPins) {
        seqIndex = 0;
      }

      // randomize speed slightly (optional)
      seqInterval = random(100, 400);
    }

    // toggle ON/OFF state
    seqState = !seqState;

    seqLastChange = now;
  }
}