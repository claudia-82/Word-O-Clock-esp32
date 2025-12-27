#include <WiFi.h>
#include <time.h>
#include <Adafruit_NeoPixel.h>

#define PIN_LED 5
#define W 16
#define H 16
#define N (W * H)

Adafruit_NeoPixel m(N, PIN_LED, NEO_GRB + NEO_KHZ800);

// WLAN
const char* ssid     = "";      // <--- anpassen
const char* password = "";  // <--- anpassen

// Zeitzone Schweiz/Deutschland
const char* tzInfo = "CET-1CEST,M3.5.0,M10.5.0/3";

// Farben
uint32_t colBase;   // ES IST
uint32_t colMin;    // Minutenwörter
uint32_t colHour;   // Stundenwörter

// y_text: 0 = ganz oben (ALARM...), 15 = ganz unten (S+12340KMINUTENW)
// wir drehen auf die LED-Koordinaten um:
int xy_from_text(int x, int y_text) {
  int y = H - 1 - y_text;   // invertiert: Text oben -> LED unten
  if (y % 2 == 0) {
    return y * W + x;
  } else {
    return y * W + (W - 1 - x);
  }
}

void word(int y_text, int x1, int x2, uint32_t c) {
  for (int x = x1; x <= x2; x++) {
    m.setPixelColor(xy_from_text(x, y_text), c);
  }
}

void clearMatrix() {
  m.clear();
}

// --- Wort-Positionen für DEIN Printables-Layout ---
// ES:      Zeile 3, Spalte 14–15  (WLANUPDATERAUSES)
void showES() {
  word(3, 14, 15, colBase);
}

// IST:     Zeile 4, Spalte 7–9   (BRINGENISTGELBER)
void showIST() {
  word(4, 7, 9, colBase);
}

// Minutenwörter:
// FÜNF:    Zeile 8, Spalte 0–3   (FÜNFRISEURZOCKEN)
void showFuenfMin() {
  word(8, 0, 3, colMin);
}

// ZEHN:    Zeile 7, Spalte 0–3   (ZEHNWERKSTATTZUM)
void showZehnMin() {
  word(7, 0, 3, colMin);
}

// VIERTEL: Zeile 9, Spalte 9–15  (WORDCLOCKVIERTEL)
void showViertel() {
  word(9, 9, 15, colMin);
}

// HALB (Minuten): Zeile 6, Spalte 0–3 (HALBGURLAUBGENAU)
void showHalbMin() {
  word(6, 0, 3, colMin);
}

// ZWANZIG: Zeile 5, Spalte 8–14  (…ZEITZWANZIGF)
void showZwanzigMin() {
  word(5, 8, 14, colMin);
}

// NACH:    Zeile 11, Spalte 0–3  (NACHHALBSIEBENEI)
void showNach() {
  word(11, 0, 3, colMin);
}

// VOR:     Zeile 10, Spalte 0–2  (VORNEUSTARTERMIN)
void showVor() {
  word(10, 0, 2, colMin);
}

// Stundenwörter (in 12h-Ansicht):
// EINS:    Zeile 13, Spalte 0–3  (EINSDREIVIERZWEI)
void showHourEins() {
  word(13, 0, 3, colHour);
}

// ZWEI:    Zeile 13, Spalte 12–15
void showHourZwei() {
  word(13, 12, 15, colHour);
}

// DREI:    Zeile 13, Spalte 4–7
void showHourDrei() {
  word(13, 4, 7, colHour);
}

// VIER:    Zeile 13, Spalte 8–11
void showHourVier() {
  word(13, 8, 11, colHour);
}

// FÜNF:    Zeile 8, Spalte 0–3  (gleiche FÜNF)
void showHourFuenf() {
  word(8, 0, 3, colHour);
}

// SECHS:   Zeile 12, Spalte 0–4 (SECHSNEUNZEHNELF)
void showHourSechs() {
  word(12, 0, 4, colHour);
}

// SIEBEN:  Zeile 11, Spalte 9–14 (…SIEBENEI)
void showHourSieben() {
  word(11, 9, 14, colHour);
}

// ACHT:    Zeile 14, Spalte 0–3 (ACHTZWOLFUNFUUHR)
void showHourAcht() {
  word(14, 0, 3, colHour);
}

// NEUN:    Zeile 12, Spalte 5–8
void showHourNeun() {
  word(12, 5, 8, colHour);
}

// ZEHN:    Zeile 12, Spalte 9–12
void showHourZehn() {
  word(12, 9, 12, colHour);
}

// ELF:     Zeile 12, Spalte 13–15
void showHourElf() {
  word(12, 13, 15, colHour);
}

// ZWÖLF:   Zeile 14, Spalte 4–8 (ZWOLF)
void showHourZwoelf() {
  word(14, 4, 8, colHour);
}

// UHR:     Zeile 14, Spalte 13–15 (…UUHR)
void showUhr() {
  word(14, 13, 15, colHour);
}

// (MINUTEN gäbe es auch: Zeile 15, Spalte 8–14)

// Stunde anzeigen (1–12)
void showHourWord(int h12) {
  switch (h12) {
    case 1:  showHourEins();   break;
    case 2:  showHourZwei();   break;
    case 3:  showHourDrei();   break;
    case 4:  showHourVier();   break;
    case 5:  showHourFuenf();  break;
    case 6:  showHourSechs();  break;
    case 7:  showHourSieben(); break;
    case 8:  showHourAcht();   break;
    case 9:  showHourNeun();   break;
    case 10: showHourZehn();   break;
    case 11: showHourElf();    break;
    case 12: showHourZwoelf(); break;
  }
}

// Minutenlogik nach deutscher Schreibweise
// 0: ES IST [Stunde] UHR
// 5: FÜNF NACH
// 10: ZEHN NACH
// 15: VIERTEL NACH
// 20: ZWANZIG NACH
// 25: FÜNF VOR HALB (nächste Stunde)
// 30: HALB (nächste Stunde)
// 35: FÜNF NACH HALB (nächste Stunde)
// 40: ZWANZIG VOR (nächste Stunde)
// 45: VIERTEL VOR (nächste Stunde)
// 50: ZEHN VOR (nächste Stunde)
// 55: FÜNF VOR (nächste Stunde)

void showMinutes(int minute5, bool &useNextHour) {
  useNextHour = false;

  switch (minute5) {
    case 0:
      // keine Minutenwörter
      break;
    case 5:
      showFuenfMin();
      showNach();
      break;
    case 10:
      showZehnMin();
      showNach();
      break;
    case 15:
      showViertel();
      showNach();
      break;
    case 20:
      showZwanzigMin();
      showNach();
      break;
    case 25:
      showFuenfMin();
      showVor();
      showHalbMin();
      useNextHour = true;
      break;
    case 30:
      showHalbMin();
      useNextHour = true;
      break;
    case 35:
      showFuenfMin();
      showNach();
      showHalbMin();
      useNextHour = true;
      break;
    case 40:
      showZwanzigMin();
      showVor();
      useNextHour = true;
      break;
    case 45:
      showViertel();
      showVor();
      useNextHour = true;
      break;
    case 50:
      showZehnMin();
      showVor();
      useNextHour = true;
      break;
    case 55:
      showFuenfMin();
      showVor();
      useNextHour = true;
      break;
  }
}

// gesamte Zeit auf die Uhr schreiben
void showTimeOnClock(struct tm *ti) {
  int hour   = ti->tm_hour;
  int minute = ti->tm_min;

  // auf nächste 5 Minuten runden:
  int minute5 = ((minute + 2) / 5) * 5;
  if (minute5 == 60) {
    minute5 = 0;
    hour++;
  }

  clearMatrix();

  // "ES IST"
  showES();
  showIST();

  bool useNextHour = false;
  showMinutes(minute5, useNextHour);

  int displayHour = hour;
  if (useNextHour) {
    displayHour++;
  }

  // in 12h-Format
  displayHour = displayHour % 12;
  if (displayHour == 0) displayHour = 12;

  showHourWord(displayHour);

  if (minute5 == 0) {
    showUhr();
  }

  m.show();
}

// --- WLAN verbinden ---
void connectWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Verbinde mit WLAN");
  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 40) {
    delay(250);
    Serial.print(".");
    retries++;
  }
  Serial.println();
}

// --- Setup / Loop ---
void setup() {
  m.begin();
  m.setBrightness(80);  // ggf. anpassen
  clearMatrix();
  m.show();

  colBase = m.Color(255, 255, 255);   // ES IST in weiss
  colMin  = m.Color(255, 255, 255);    // Minuten weiss
  colHour = m.Color(255, 255, 255);   // Stunden weiss

  

  Serial.begin(115200);
  delay(1000);

  connectWiFi();

  configTzTime(tzInfo, "pool.ntp.org", "time.nist.gov");

  struct tm ti;
  while (!getLocalTime(&ti)) {
    Serial.println("Warte auf Zeit...");
    delay(500);
  }
}

void loop() {
  static unsigned long lastUpdate = 0;
  unsigned long now = millis();

  if (now - lastUpdate > 10000) { // alle 10 Sekunden aktualisieren
    lastUpdate = now;

    struct tm ti;
    if (getLocalTime(&ti)) {
      showTimeOnClock(&ti);
    }
  }
}
