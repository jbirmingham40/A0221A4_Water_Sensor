#include <Arduino.h>
#include <SoftwareSerial.h>

// A0221A4 RS-485 Ultrasonic Sensor

// Requires the MAX485 to TTL converter
// Documentation states it runs on 3.3V and 5V but only seem to get it working on 3.3V
// Not sure if required but ended up powering the converter and the sensor from a power supply separate from the microcontroller

// Wiring:
// MAX485/TTL Converter DO and RE need to both go to Arudino pin D5
// MAX485/TTL Converter RO goes to Arudino pin D10 
// MAX485/TTL Converter DI goes to pin 11 
// MAX485/TTL Converter A goes to Sensor A BLUE
// MAX485/TTL Converter B goes to Sensor B GREEN
// MAX485/TTL Converter VCC goes to 3.3V power supply
// MAX485/TTL Converter GND goes to ground power supply
// Sensor VCC Red goes to 3.3V power supply
// Sensor GND Black goes to ground on power supply

byte GET_ADDRESS[8] = {0xFF, 0x03, 0x02, 0x00, 0x00, 0x01, 0x90, 0x6C};
byte GET_DISTANCE[8] = {0x01, 0x03, 0x01, 0x00, 0x00, 0x01, 0x85, 0xF6};

SoftwareSerial mySerial(10, 11);
#define TRN_PIN PIN5

#define TIMEOUT_DELAY 5000

unsigned long time = 0;

void sendData(String note, byte *data)
{
    time = millis();
    digitalWrite(TRN_PIN, 1);
    Serial.print(note);
    for (int i = 0; i < 8; i++)
    {
        Serial.print(data[i], HEX);
        Serial.print(" ");
    }
    Serial.println();
    Serial.flush();
    mySerial.write(data, 8);
    mySerial.flush();
    digitalWrite(TRN_PIN, 0);
    delay(10);
}

void receiveData()
{
    byte data[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    while (mySerial.available() == 0)
    {
        if (millis() - time > TIMEOUT_DELAY)
        {
            Serial.println("Request Timed Out...");
            break;
        }
    }
    if (mySerial.available() > 0)
    {
        mySerial.readBytes(data, 7);
        for (int i = 0; i < 7; i++)
        {
            Serial.print(data[i], HEX);
            Serial.print(" ");
        }
        Serial.println();
    }
    delay(10);
}

void getDistance()
{
    byte data[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    while (mySerial.available() == 0)
    {
        if (millis() - time > TIMEOUT_DELAY)
        {
            Serial.println("Request Timed Out...");
            break;
        }
    }
    if (mySerial.available() > 0)
    {
        mySerial.readBytes(data, 7);
        uint16_t distance = data[5] | (data[4] << 8); // + (data[6] << 16);// | (data[6] << 24);
        Serial.print("distance - ");
        Serial.println(distance);

        float distanceMM = (float) distance / 250;
        Serial.print("distance mm - ");
        Serial.println(distanceMM);


        for (int i = 0; i < 7; i++)
        {
            Serial.print(data[i], HEX);
            Serial.print(" ");
        }
        Serial.println();
    }
    delay(10);
}
void setup()
{
    Serial.begin(115200);
    mySerial.begin(9600);
    Serial.println("Begin Program...");
    pinMode(TRN_PIN, OUTPUT);
    sendData("Getting Address: ", GET_ADDRESS);
    receiveData();
}

void loop()
{
    sendData("Getting Distance: ", GET_DISTANCE);
    getDistance();
    delay(1000);
}