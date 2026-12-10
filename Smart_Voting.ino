
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>
#include <ESP32Servo.h>

// -------- PIN CONNECTIONS --------
#define RFID_SS       5
#define RFID_RST      4

#define BUTTON_A      25
#define BUTTON_B      26
#define BUTTON_C      34

#define TAMPER_SWITCH 32
#define BUZZER        33

#define SERVO_PIN     13
#define GREEN_LED     2
#define RED_LED       12

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(22, 21, 16, 17, 14, 27);

MFRC522 rfid(RFID_SS, RFID_RST);
Servo lockServo;

// -------- AUTHORIZED RFID CARDS --------
String authorizedUIDs[] = {
  "01020304",  // Blue Card
  "55667788",  // Yellow Card
  "11223344",  // Green Card
  "AABBCCDD"   // Red Card
};

const int totalAuthorizedCards = 4;

// -------- VOTE COUNTS --------
int votesA = 0;
int votesB = 0;
int votesC = 0;

// Store voters who have already voted
String votedUID[4];
int votedCount = 0;

bool tamperAlarm = false;
String currentUID = "";

// -------- RFID AUTHORIZATION --------
bool isAuthorized(String uid) {
  uid.toUpperCase();

  for (int i = 0; i < totalAuthorizedCards; i++) {
    if (uid == authorizedUIDs[i]) {
      return true;
    }
  }

  return false;
}

// -------- SETUP --------
void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_A, INPUT_PULLUP);
  pinMode(BUTTON_B, INPUT_PULLUP);

  // Candidate C: external 10k pulldown resistor
  pinMode(BUTTON_C, INPUT);

  // Tamper detection temporarily disabled
  pinMode(TAMPER_SWITCH, INPUT_PULLUP);

  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(BUZZER, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  lcd.begin(16, 2);

  SPI.begin(18, 19, 23, RFID_SS);
  rfid.PCD_Init();

  lockServo.attach(SERVO_PIN);
  lockServo.write(0);

  lcd.setCursor(0, 0);
  lcd.print("  SECURE VOTE   ");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);

  lcd.clear();
  lcd.print("Scan Your RFID");

  Serial.println("SecureVote Ready");
  Serial.println("4 RFID Cards Authorized");
  Serial.println("Scan RFID Card");
}

// -------- CHECK TAMPER --------
// Temporarily disabled for testing.
// Restore the HIGH detection condition
// after correcting the switch wiring.
void checkTamper() {
  tamperAlarm = false;
}

// -------- TAMPER ALARM --------
void handleTamper() {
  lcd.clear();
  lcd.print("!! TAMPERING !!");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM LOCKED");

  lockServo.write(0);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  Serial.println("WARNING: TAMPER DETECTED!");

  while (true) {
    digitalWrite(BUZZER, HIGH);
    delay(300);
    digitalWrite(BUZZER, LOW);
    delay(300);
  }
}

// -------- CHECK DUPLICATE VOTER --------
bool alreadyVoted(String uid) {
  for (int i = 0; i < votedCount; i++) {
    if (votedUID[i] == uid) {
      return true;
    }
  }

  return false;
}

// -------- RECORD VOTER --------
void recordVoter(String uid) {
  if (votedCount < 4) {
    votedUID[votedCount] = uid;
    votedCount++;
  }
}

// -------- DISPLAY RESULTS --------
void displayResults() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("A:");
  lcd.print(votesA);
  lcd.print(" B:");
  lcd.print(votesB);

  lcd.setCursor(0, 1);
  lcd.print("C:");
  lcd.print(votesC);
  lcd.print(" Total:");
  lcd.print(votesA + votesB + votesC);

  Serial.println("\n----- VOTING RESULTS -----");

  Serial.print("Candidate A: ");
  Serial.println(votesA);

  Serial.print("Candidate B: ");
  Serial.println(votesB);

  Serial.print("Candidate C: ");
  Serial.println(votesC);

  Serial.print("Total Votes: ");
  Serial.println(votesA + votesB + votesC);
}

// -------- CAST VOTE --------
void castVote() {
  lcd.clear();
  lcd.print("Select Candidate");
  lcd.setCursor(0, 1);
  lcd.print("A, B or C");

  Serial.println("Choose Candidate A, B or C");

  lockServo.write(90);
  digitalWrite(GREEN_LED, HIGH);

  unsigned long startTime = millis();
  bool voteRecorded = false;

  while (millis() - startTime < 15000) {

    checkTamper();

    if (tamperAlarm) {
      handleTamper();
    }

    // Candidate A
    if (digitalRead(BUTTON_A) == LOW) {
      votesA++;

      lcd.clear();
      lcd.print("Candidate A");
      lcd.setCursor(0, 1);
      lcd.print("Vote Recorded");

      Serial.println("Vote recorded for Candidate A");

      voteRecorded = true;
      break;
    }

    // Candidate B
    if (digitalRead(BUTTON_B) == LOW) {
      votesB++;

      lcd.clear();
      lcd.print("Candidate B");
      lcd.setCursor(0, 1);
      lcd.print("Vote Recorded");

      Serial.println("Vote recorded for Candidate B");

      voteRecorded = true;
      break;
    }

    // Candidate C
    // GPIO34 goes HIGH when pressed
    if (digitalRead(BUTTON_C) == HIGH) {
      votesC++;

      lcd.clear();
      lcd.print("Candidate C");
      lcd.setCursor(0, 1);
      lcd.print("Vote Recorded");

      Serial.println("Vote recorded for Candidate C");

      voteRecorded = true;
      break;
    }

    delay(30);
  }

  // Lock voting machine
  lockServo.write(0);
  digitalWrite(GREEN_LED, LOW);

  if (voteRecorded) {

    recordVoter(currentUID);

    digitalWrite(BUZZER, HIGH);
    delay(150);
    digitalWrite(BUZZER, LOW);

    Serial.println("Voter successfully recorded");

    delay(2000);

  } else {

    lcd.clear();
    lcd.print("Voting Timeout");

    Serial.println("Voting time expired");

    delay(2000);
  }

  displayResults();

  delay(4000);

  lcd.clear();
  lcd.print("Scan Your RFID");
}

// -------- MAIN LOOP --------
void loop() {

  checkTamper();

  if (tamperAlarm) {
    handleTamper();
  }

  // Check RFID card
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  currentUID = "";

  // Read RFID UID
  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      currentUID += "0";
    }

    currentUID += String(rfid.uid.uidByte[i], HEX);
  }

  currentUID.toUpperCase();

  Serial.print("Card UID: ");
  Serial.println(currentUID);

  // -------- RFID AUTHENTICATION --------
  if (isAuthorized(currentUID)) {

    Serial.println("Authorized RFID Card");

    if (alreadyVoted(currentUID)) {

      lcd.clear();
      lcd.print("Already Voted!");

      Serial.println("This card has already voted");

      delay(2000);

    } else if (votedCount >= 4) {

      lcd.clear();
      lcd.print("Voter Limit Full");

      Serial.println("All 4 voters have voted");

      delay(2000);

    } else {

      lcd.clear();
      lcd.print("Access Granted");

      Serial.println("Access Granted");

      digitalWrite(GREEN_LED, HIGH);
      delay(1000);
      digitalWrite(GREEN_LED, LOW);

      // Start voting
      castVote();
    }

  } else {

    lcd.clear();
    lcd.print("Access Denied");

    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 1000, 500);

    Serial.println("Unauthorized RFID card");

    delay(1500);

    digitalWrite(RED_LED, LOW);
  }

  // Finish RFID communication
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(500);
}
