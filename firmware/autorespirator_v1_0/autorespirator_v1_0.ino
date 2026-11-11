//Odbiornik radiowy
#define CH4        26  // Przycisk 1 – pojedyncza sekwencja
#define CH3        25  // Przycisk 2 – tryb zapętlony
#define CH2        33  // przycisk 3 - puste
#define CH1        32  // przycisk 4 - puste

//Krańcówki
#define ENDSTOP_DOL    2
#define ENDSTOP_GORA   4

//Sterowniki Silników
#define DIR1_PIN   19
#define STEP1_PIN  18
#define DIR2_PIN   22
#define STEP2_PIN  21
#define EN_PIN     23

const unsigned int D = 400;    // delay pomiędzy pojedyńczym krokiem silnika w us

const int TIMEOUT_MS = 2500;   // maksymalny czas ruchy w jedną strone  - tryb auto
const int odstep = 200;        // odstęp między sekwencjami - tryb auto

bool czyTrybCiagly = false;
bool czyTrwaSekwencja = false;
bool przerwanoTrybCiagly = false;
bool lastStateBtn1;
bool lastStateBtn2;
unsigned long startMillis;
unsigned long ostatniCzasSekwencji = 0;

void setup() {
  pinMode(CH4, INPUT_PULLUP);
  pinMode(CH3, INPUT_PULLUP);
  pinMode(ENDSTOP_DOL, INPUT_PULLUP);
  pinMode(ENDSTOP_GORA, INPUT_PULLUP);
  pinMode(DIR1_PIN, OUTPUT);
  pinMode(STEP1_PIN, OUTPUT);
  pinMode(DIR2_PIN, OUTPUT);
  pinMode(STEP2_PIN, OUTPUT);
  pinMode(EN_PIN, OUTPUT);
  
  digitalWrite(EN_PIN, HIGH);
  
  lastStateBtn1 = digitalRead(CH4);
  lastStateBtn2 = digitalRead(CH3);
  startMillis = millis();
  
  Serial.begin(115200);
}

void loop() {
  // Zabezpieczenie przeciwko początkowym przypadkowym ruchom
  if (millis() - startMillis < 3000) return;
  
  // Obsługa przycisku 1 – pojedyncza sekwencja
  bool btn1 = digitalRead(CH4);
  if (lastStateBtn1 == HIGH && btn1 == LOW && !czyTrwaSekwencja) {
    czyTrwaSekwencja = true;
    PelenRuch();
    czyTrwaSekwencja = false;
  }
  lastStateBtn1 = btn1;
  
  // Obsługa przycisku 2 – przełączanie trybu ciągłego
  sprawdzPrzycisk2();
  
  // Jeśli aktywny tryb ciągły i nie trwa sekwencja – uruchom sekwencję
  if (czyTrybCiagly && !czyTrwaSekwencja && millis() - ostatniCzasSekwencji >= odstep) {
    czyTrwaSekwencja = true;
    przerwanoTrybCiagly = false;  // Reset flagi przerwania
    
    PelenRuch();
    
    czyTrwaSekwencja = false;
    ostatniCzasSekwencji = millis();
    
    // Jeśli tryb ciągły został wyłączony w trakcie sekwencji to zakończ pętlę
    if (przerwanoTrybCiagly) {
      Serial.println("Tryb ciągły został wyłączony – zatrzymuję zapętlenie");
      czyTrybCiagly = false;        // Upewnij się, że tryb jest wyłączony
      przerwanoTrybCiagly = false;  // Reset flagi
    }
  }
}

// Funkcja do sprawdzania przycisku 2
void sprawdzPrzycisk2() {
  bool btn2 = digitalRead(CH3);
  if (lastStateBtn2 == HIGH && btn2 == LOW) {
    if (czyTrwaSekwencja) {
      // Jeśli trwa sekwencja - oznacz do przerwania po jej zakończeniu
      przerwanoTrybCiagly = true;
      Serial.println("Tryb ciągły zostanie wyłączony po zakończeniu obecnej sekwencji");
    } else {
      // Jeśli nie trwa sekwencja - normalnie przełącz tryb
      czyTrybCiagly = !czyTrybCiagly;
      Serial.print("Tryb ciągły: ");
      Serial.println(czyTrybCiagly ? "WŁĄCZONY" : "WYŁĄCZONY");
      ostatniCzasSekwencji = millis();
      przerwanoTrybCiagly = false;  // Reset flagi na wszelki wypadek
    }
  }
  lastStateBtn2 = btn2;
}

// Główna sekwencja
void PelenRuch() {
  Serial.println("=== ROZPOCZĘCIE SEKWENCJI ===");
  Serial.println("Ruch w dół \/ ");
  obracajDoKoncowki(false, ENDSTOP_DOL, TIMEOUT_MS);
  
  Serial.println("Pauza między ruchami -- ");
  delay(100);
  
  Serial.println("Ruch w górę /\ ");
  obracajDoKoncowki(true, ENDSTOP_GORA, TIMEOUT_MS);
  Serial.println("=== SEKWENCJA ZAKOŃCZONA ===");
}

// Ruch do krańcówki lub timeout z możliwością sprawdzania przycisku
bool obracajDoKoncowki(bool kierunek, int pinStop, unsigned long timeout) {
  digitalWrite(EN_PIN, LOW);
  digitalWrite(DIR1_PIN, kierunek ? HIGH : LOW);
  digitalWrite(DIR2_PIN, kierunek ? LOW : HIGH);
  
  unsigned long start = millis();
  
  while (true) {
    // Sprawdź przycisk 2 w trakcie ruchu (ale nie przerywaj sekwencji)
    sprawdzPrzycisk2();
    
    if (digitalRead(pinStop) == LOW) {
      Serial.println("Krańcówka osiągnięta");
      break;
    }
    
    if (millis() - start > timeout) {
      Serial.println("Przekroczono czas – zmiana kierunku");
      break;
    }
    
    digitalWrite(STEP1_PIN, HIGH);
    digitalWrite(STEP2_PIN, HIGH);
    delayMicroseconds(D);
    digitalWrite(STEP1_PIN, LOW);
    digitalWrite(STEP2_PIN, LOW);
    delayMicroseconds(D);
  }
  
  digitalWrite(EN_PIN, HIGH);
  return digitalRead(pinStop) == LOW;
}
