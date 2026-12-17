#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(7, 8);
const byte address[6] = "00001";
const int sensorPin = A0;

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
}

void loop() {
  int raw = analogRead(sensorPin);
  float voltage = raw * (5.0 / 1023.0);
  float tempC = voltage  * 100.0;

  bool ok = radio.write(&tempC, sizeof(tempC));

  if (ok) {
    Serial.print("Sent: ");
    Serial.println(tempC);
  } else {
    Serial.println("Send error");
  }

  delay(1000);
}
