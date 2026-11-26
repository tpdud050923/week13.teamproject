
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

byte char1[8] = {B00000,
  B00000,
  B01110,
  B01000,
  B01110,
  B00100,
  B11111,
  B00000
  // '도' 사용자 정의 문자
};

byte char2[8] = {B01110,
  B01000,
  B01110,
  B00000,
  B11111,
  B00100,
  B01110,
  B00010
  // '둑' 사용자 정의 문자
};

LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial BTSerial(4, 5);

int state = 0;       // 0: 대기, 1: 경보, 2: 해제
int buzzeron = 0;    // 부저 상태
unsigned long buzzertime = 0;

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);

  pinMode(8, OUTPUT); // TRIG
  pinMode(9, INPUT);  // ECHO
  pinMode(10, OUTPUT); // BUZZER

  lcd.init();
  lcd.backlight();

  lcd.createChar(0, char1);
  lcd.createChar(1, char2);

  lcd.setCursor(0, 0);
  lcd.print("System Ready");
}

void loop() {

  // 블루투스 수신
  if (BTSerial.available()) {
    char data = BTSerial.read();

    if (data == '1' && state == 1) {
      state = 2; 
      buzzeron = 0;
      digitalWrite(10, LOW);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("safe mode");
      delay(2000);
    }
  } 

  // 초음파 센서 측정
  digitalWrite(8, LOW);
  delayMicroseconds(2);

  digitalWrite(8, HIGH);
  delayMicroseconds(10);
  digitalWrite(8, LOW);

  unsigned long time = pulseIn(9, HIGH, 30000);

  float distance = time / 29.41 / 2.0;

  Serial.println(distance);

  // 대기 상태에서 접근 감지
  if (state == 0 && distance > 0 && distance <= 15) {
    state = 1;
    buzzeron = 0;
    buzzertime = millis();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.write(byte(0));
    lcd.write(byte(1));
  }

  // 해제 상태에서 물체가 멀어지면 다시 대기
  if (state == 2 && distance > 15) {
    state = 0;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("System Ready");
    delay(1000);
  }

  // 경보 상태
  if (state == 1) {
    tone(10,523);
    delay(1000);
    noTone(10);
    delay(1000);
  }
  // 경보 상태가 아니면 부저 OFF
  else {
    digitalWrite(10, LOW);
  }

  delay(50);
}

