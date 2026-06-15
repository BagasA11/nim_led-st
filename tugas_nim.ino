#define D0 16
#define D1 5
#define D2 4
#define D4 2
#define D5 14

#define SHCLK D5 // shift register clock
#define LATCH D1 // storage register / latch
#define DATA  D2 // data input (sudah pindah ke D4)

int idx = 0;
const byte LED_ON = 0x3F; 
const byte LED_OFF = 0x00;

void write_value(int data_pin, int shift_pin, int latch_pin, byte first_, byte second_) {
  digitalWrite(latch_pin, LOW);
  shiftOut(data_pin, shift_pin, MSBFIRST, second_);
  shiftOut(data_pin, shift_pin, MSBFIRST, first_);
  digitalWrite(latch_pin, HIGH);
}

void animasi_nim(int data_pin, int shift_pin, int latch_pin, unsigned long delay_) {
  // 1 4 7 1 5
  byte fbit_value[] = {
    0x2, 16, 128, 0x1, 32
  }; 
  byte lbit_value[] = {
    0x0, 0x0, 0x0, 128, 0x0
  };

  for (int i=0; i<5; i++) {
    write_value(data_pin, shift_pin, latch_pin, fbit_value[i], lbit_value[i]);
    delay(delay_);
  }
}

void setup() {
  Serial.begin(9600);
  delay(100);
  Serial.println("\n=== Sistem Dimulai (DATA di D2) ===");
  delay(3000);
  
  pinMode(SHCLK, OUTPUT);
  pinMode(LATCH, OUTPUT);
  pinMode(DATA, OUTPUT);

  digitalWrite(SHCLK, LOW);
  digitalWrite(LATCH, LOW);
  digitalWrite(DATA, LOW);
  Serial.println("");
}

void loop() {
  animasi_nim(DATA, SHCLK, LATCH, 3000);
}