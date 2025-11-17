// ======= Pin Motor =======
const int motorKiriMaju = 5;   
const int motorKiriMundur = 6; 
const int motorKananMaju = 9;  
const int motorKananMundur = 10; 

// ======= PWM Kecepatan =======
int kecepatan = 200; // 0 - 255

// ======= Sensor Ultrasonik =======
const int trigPin = 7;
const int echoPin = 8;
long jarak;

// ======= LED & Buzzer =======
const int ledPin = 13;
const int buzzerPin = 12;

void setup() {
  pinMode(motorKiriMaju, OUTPUT);
  pinMode(motorKiriMundur, OUTPUT);
  pinMode(motorKananMaju, OUTPUT);
  pinMode(motorKananMundur, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
  Serial.println("Robot Siap. Perintah: maju, mundur, kiri, kanan, berhenti, auto, speed <0-255>");
}

// ======= Loop utama =======
void loop() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();

    if (command == "maju") maju();
    else if (command == "mundur") mundur();
    else if (command == "kiri") kiri();
    else if (command == "kanan") kanan();
    else if (command == "berhenti") berhenti();
    else if (command.startsWith("speed")) {
      kecepatan = command.substring(6).toInt();
      Serial.print("Kecepatan diubah menjadi: ");
      Serial.println(kecepatan);
    }
    else if (command == "auto") autoMode();
    else Serial.println("Perintah tidak dikenal");
  }
}

// ======= Fungsi Gerak Robot dengan PWM =======
void maju() {
  analogWrite(motorKiriMaju, kecepatan);
  analogWrite(motorKiriMundur, 0);
  analogWrite(motorKananMaju, kecepatan);
  analogWrite(motorKananMundur, 0);
  Serial.println("Robot maju");
}

void mundur() {
  analogWrite(motorKiriMaju, 0);
  analogWrite(motorKiriMundur, kecepatan);
  analogWrite(motorKananMaju, 0);
  analogWrite(motorKananMundur, kecepatan);
  Serial.println("Robot mundur");
}

void kiri() {
  analogWrite(motorKiriMaju, 0);
  analogWrite(motorKiriMundur, kecepatan);
  analogWrite(motorKananMaju, kecepatan);
  analogWrite(motorKananMundur, 0);
  Serial.println("Robot belok kiri");
}

void kanan() {
  analogWrite(motorKiriMaju, kecepatan);
  analogWrite(motorKiriMundur, 0);
  analogWrite(motorKananMaju, 0);
  analogWrite(motorKananMundur, kecepatan);
  Serial.println("Robot belok kanan");
}

void berhenti() {
  analogWrite(motorKiriMaju, 0);
  analogWrite(motorKiriMundur, 0);
  analogWrite(motorKananMaju, 0);
  analogWrite(motorKananMundur, 0);
  Serial.println("Robot berhenti");
}

// ======= Mode Auto (Hindari Rintangan) =======
void autoMode() {
  Serial.println("Mode auto aktif");
  while (true) {
    jarak = getJarak();
    if (jarak < 15) {  // sensor jarak kurang dari 15 cm
      berhenti();
      digitalWrite(buzzerPin, HIGH);
      delay(300);
      digitalWrite(buzzerPin, LOW);
      mundur();
      delay(500);
      kanan();
      delay(500);
    } else {
      maju();
    }

    if (Serial.available() > 0) {
      String cmd = Serial.readStringUntil('\n');
      cmd.trim();
      if (cmd == "berhenti") {
        berhenti();
        Serial.println("Mode auto dihentikan");
        break;
      }
    }
  }
}

// ======= Fungsi Sensor Ultrasonik =======
long getJarak() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long durasi = pulseIn(echoPin, HIGH);
  long cm = durasi * 0.034 / 2;
  return cm;
}
