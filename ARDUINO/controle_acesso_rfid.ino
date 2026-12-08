
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 leitor(SS_PIN, RST_PIN);
bool leituraAtiva = false;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  leitor.PCD_Init();
}

void loop() {
  // Recebe comandos do Python
  if (Serial.available()) {
    char comando = Serial.read();

    if (comando == 'L') {
      leituraAtiva = true;
    } else if (comando == 'P') {
      leituraAtiva = false;
    }
  }

  // Não lê cartões enquanto estiver desativado
  if (!leituraAtiva) {
    return;
  }

  if (!leitor.PICC_IsNewCardPresent()) {
    return;
  }

  if (!leitor.PICC_ReadCardSerial()) {
    return;
  }

  Serial.print("UID:");

  for (byte i = 0; i < leitor.uid.size; i++) {
    if (leitor.uid.uidByte[i] < 0x10) {
      Serial.print("0");
    }

    Serial.print(leitor.uid.uidByte[i], HEX);
  }

  Serial.println();

  leitor.PICC_HaltA();
  leitor.PCD_StopCrypto1();

  leituraAtiva = false;
  delay(300);
}
