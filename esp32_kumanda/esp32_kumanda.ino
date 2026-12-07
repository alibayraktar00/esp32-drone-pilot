/*
 * ESP32 Drone Kumandası - 2 Joystick
 * Joystick değerlerini USB seri port üzerinden oyuna gönderir.
 *
 * Bağlantılar (joystick VCC -> 3.3V, 5V'a BAĞLAMA!):
 *   Sol joystick : VRx -> GPIO34, VRy -> GPIO35, SW -> GPIO25
 *   Sağ joystick : VRx -> GPIO32, VRy -> GPIO33, SW -> GPIO26
 *   Her iki joystick GND -> GND
 *
 * Gönderilen satır biçimi (115200 baud, ~50 Hz):
 *   J,solX,solY,sagX,sagY,solButon,sagButon
 *   Eksenler 0-4095, butonlar 1 = basılı.
 */

const int SOL_X = 34;
const int SOL_Y = 35;
const int SOL_BTN = 25;
const int SAG_X = 32;
const int SAG_Y = 33;
const int SAG_BTN = 26;

int ortalamaOku(int pin) {
  long toplam = 0;
  for (int i = 0; i < 8; i++) toplam += analogRead(pin);
  return toplam / 8;
}

void setup() {
  Serial.begin(115200);
  pinMode(SOL_BTN, INPUT_PULLUP);
  pinMode(SAG_BTN, INPUT_PULLUP);
  analogReadResolution(12);       // 0-4095
  analogSetAttenuation(ADC_11db); // 0-3.3V aralığını oku
}

void loop() {
  Serial.printf("J,%d,%d,%d,%d,%d,%d\n",
                ortalamaOku(SOL_X), ortalamaOku(SOL_Y),
                ortalamaOku(SAG_X), ortalamaOku(SAG_Y),
                digitalRead(SOL_BTN) == LOW ? 1 : 0,
                digitalRead(SAG_BTN) == LOW ? 1 : 0);
  delay(20);
}
