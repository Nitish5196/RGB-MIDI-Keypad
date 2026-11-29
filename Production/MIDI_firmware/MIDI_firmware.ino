
#include <Wire.h>
#include <Adafruit_TinyUSB.h>
#include <MIDI.h>
#include <Adafruit_MPR121.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define KEY_COUNT 25
#define SENSOR_COUNT 3
#define LED_COUNT 25

#define ACTIVITY_LED D0
#define ENC_CLK D1
#define ENC_DT D2
#define ENC_SW D3
#define LED_PIN D6
#define OCTAVE_UP D9
#define OCTAVE_DOWN D10

#define MIDI_CH 1
#define START_NOTE 60

Adafruit_USBD_MIDI usb_midi;
MIDI_CREATE_INSTANCE(Adafruit_USBD_MIDI, usb_midi, MIDI);

Adafruit_MPR121 sensors[SENSOR_COUNT];

Adafruit_NeoPixel pixels(
  LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800
);

Adafruit_SSD1306 display(128, 32, &Wire, -1);

const uint8_t sensorAddress[3] = {
  0x5A, 0x5B, 0x5C
};

const char *noteNames[12] = {
  "C", "C#", "D", "D#", "E", "F",
  "F#", "G", "G#", "A", "A#", "B"
};

bool sensorReady[3] = {};
bool keyState[KEY_COUNT] = {};
uint8_t activeNote[KEY_COUNT] = {};
unsigned long pressedAt[KEY_COUNT] = {};

int octaveShift = 0;
int ccValue = 64;

int lastEncoderCLK;
int lastEncoderButton;
int lastOctaveUp;
int lastOctaveDown;

bool displayReady = false;
bool activityState = false;

unsigned long lastBlink = 0;
unsigned long lastEncoderStep = 0;
unsigned long lastEncoderButtonTime = 0;
unsigned long lastUpChange = 0;
unsigned long lastDownChange = 0;

void showCurrentNote() {
  if (!displayReady) return;

  int currentKey = -1;
  unsigned long newestPress = 0;

  for (int i = 0; i < KEY_COUNT; i++) {
    if (keyState[i] &&
        (currentKey == -1 || pressedAt[i] >= newestPress)) {
      currentKey = i;
      newestPress = pressedAt[i];
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);

  if (currentKey >= 0) {
    int note = activeNote[currentKey];
    char noteText[6];

    snprintf(
      noteText, sizeof(noteText), "%s%d",
      noteNames[note % 12], note / 12 - 1
    );

    int16_t x1, y1;
    uint16_t w, h;

    display.getTextBounds(
      noteText, 0, 0, &x1, &y1, &w, &h
    );

    display.setCursor((128 - w) / 2, (32 - h) / 2);
    display.print(noteText);
  }

  display.display();
}

void readKeys() {
  uint16_t touchState[SENSOR_COUNT] = {};

  for (int i = 0; i < SENSOR_COUNT; i++) {
    if (sensorReady[i]) {
      touchState[i] = sensors[i].touched();
    }
  }

  bool anyTouched = false;
  bool ledsChanged = false;
  bool notesChanged = false;

  for (int key = 0; key < KEY_COUNT; key++) {
    int sensor = key / 12;
    int channel = key % 12;

    bool touched =
      sensorReady[sensor] &&
      (touchState[sensor] & (1 << channel));

    if (touched) anyTouched = true;

    if (touched && !keyState[key]) {
      keyState[key] = true;

      int note = START_NOTE + key + octaveShift * 12;
      note = constrain(note, 0, 127);

      activeNote[key] = note;
      pressedAt[key] = millis();

      MIDI.sendNoteOn(activeNote[key], 100, MIDI_CH);

      pixels.setPixelColor(
        key, pixels.Color(0, 80, 255)
      );

      ledsChanged = true;
      notesChanged = true;
    }

    if (!touched && keyState[key]) {
      keyState[key] = false;

      MIDI.sendNoteOff(activeNote[key], 0, MIDI_CH);

      pixels.setPixelColor(key, 0);

      ledsChanged = true;
      notesChanged = true;
    }
  }

  if (ledsChanged) pixels.show();
  if (notesChanged) showCurrentNote();

  unsigned long now = millis();

  if (anyTouched) {
    if (now - lastBlink >= 120) {
      lastBlink = now;
      activityState = !activityState;
      digitalWrite(ACTIVITY_LED, activityState);
    }
  } else {
    activityState = false;
    digitalWrite(ACTIVITY_LED, LOW);
  }
}

void readOctaveSwitches() {
  unsigned long now = millis();

  int up = digitalRead(OCTAVE_UP);
  int down = digitalRead(OCTAVE_DOWN);

  if (lastOctaveUp == HIGH && up == LOW &&
      now - lastUpChange > 180) {
    octaveShift = min(octaveShift + 1, 3);
    lastUpChange = now;
  }

  if (lastOctaveDown == HIGH && down == LOW &&
      now - lastDownChange > 180) {
    octaveShift = max(octaveShift - 1, -5);
    lastDownChange = now;
  }

  lastOctaveUp = up;
  lastOctaveDown = down;
}

void readEncoder() {
  unsigned long now = millis();
  int clk = digitalRead(ENC_CLK);

  if (lastEncoderCLK == HIGH && clk == LOW &&
      now - lastEncoderStep > 2) {
    if (digitalRead(ENC_DT) == HIGH) {
      ccValue = min(ccValue + 1, 127);
    } else {
      ccValue = max(ccValue - 1, 0);
    }

    MIDI.sendControlChange(1, ccValue, MIDI_CH);
    lastEncoderStep = now;
  }

  lastEncoderCLK = clk;

  int button = digitalRead(ENC_SW);

  if (lastEncoderButton == HIGH && button == LOW &&
      now - lastEncoderButtonTime > 180) {
    ccValue = 64;
    MIDI.sendControlChange(1, ccValue, MIDI_CH);
    lastEncoderButtonTime = now;
  }

  lastEncoderButton = button;
}

void setup() {
  Serial.begin(115200);

  if (!TinyUSBDevice.isInitialized()) {
    TinyUSBDevice.begin(0);
  }

  usb_midi.setStringDescriptor("RGB MIDI Keypad");
  MIDI.begin(MIDI_CHANNEL_OMNI);

  if (TinyUSBDevice.mounted()) {
    TinyUSBDevice.detach();
    delay(10);
    TinyUSBDevice.attach();
  }

  Wire.begin();

  pixels.begin();
  pixels.setBrightness(35);
  pixels.clear();
  pixels.show();

  pinMode(ACTIVITY_LED, OUTPUT);
  digitalWrite(ACTIVITY_LED, LOW);

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);

  pinMode(OCTAVE_UP, INPUT_PULLUP);
  pinMode(OCTAVE_DOWN, INPUT_PULLUP);

  lastEncoderCLK = digitalRead(ENC_CLK);
  lastEncoderButton = digitalRead(ENC_SW);
  lastOctaveUp = digitalRead(OCTAVE_UP);
  lastOctaveDown = digitalRead(OCTAVE_DOWN);

  displayReady = display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  );

  if (displayReady) {
    display.clearDisplay();
    display.display();
  }

  for (int i = 0; i < SENSOR_COUNT; i++) {
    sensorReady[i] = sensors[i].begin(sensorAddress[i]);

    if (!sensorReady[i]) {
      Serial.print("MPR121 not found: ");
      Serial.println(sensorAddress[i], HEX);
    }
  }

  showCurrentNote();
}

void loop() {
#ifdef TINYUSB_NEED_POLLING_TASK
  TinyUSBDevice.task();
#endif

  readKeys();
  readOctaveSwitches();
  readEncoder();

  MIDI.read();
}
