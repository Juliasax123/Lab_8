#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

// GUItool: begin automatically generated code
AudioInputI2S            i2s2;           //xy=55,64
AudioEffectBitcrusher    bitcrusher1;    //xy=241,71
AudioEffectDelay         delay1;         //xy=258,197
AudioMixer4              mixer1;         //xy=429,137
AudioOutputI2S           i2s1;           //xy=585,150
AudioConnection          patchCord1(i2s2, 0, bitcrusher1, 0);
AudioConnection          patchCord2(i2s2, 0, delay1, 0);
AudioConnection          patchCord3(bitcrusher1, 0, mixer1, 0);
AudioConnection          patchCord4(delay1, 0, mixer1, 1);
AudioConnection          patchCord5(delay1, 1, mixer1, 2);
AudioConnection          patchCord6(delay1, 2, mixer1, 3);
AudioConnection          patchCord7(mixer1, 0, i2s1, 0);
AudioConnection          patchCord8(mixer1, 0, i2s1, 1);
AudioControlSGTL5000     sgtl5000_1;     //xy=436,370
// GUItool: end automatically generated code

int bitPin = A11;
int bitVal;
int mappedBitVal;

int samplePin = A12;
int sampleVal;
int mappedSampleVal;

int delayPin = 32;
bool delayVal;

float crossPin = A13;
float crossVal;
float mappedCrossVal;

void setup() {
  // put your setup code here, to run once:
  AudioMemory(500);
  Serial.begin(9600);
  sgtl5000_1.enable();
  sgtl5000_1.volume(0.1);
  sgtl5000_1.inputSelect(AUDIO_INPUT_LINEIN);
  sgtl5000_1.lineInLevel(8);
  pinMode(bitPin, INPUT);
  pinMode(samplePin, INPUT);
  pinMode(delayPin, INPUT);
}


void checkBitCrush(){
  bitVal = analogRead(bitPin);
  mappedBitVal = map(bitVal, 0, 1023, 1, 16);
  sampleVal = analogRead(samplePin);
  mappedSampleVal = map(sampleVal, 0, 1023, 1, 44100);
  bitcrusher1.bits(mappedBitVal);
  bitcrusher1.sampleRate(mappedSampleVal);
}

void checkDelay(){
  delayVal = digitalRead(delayPin);
  if (delayVal == HIGH){
    delay1.delay(0, 110);
    delay1.delay(1, 220);
    delay1.delay(2, 330);
  }

  else{
    delay1.delay(0, 0);
    delay1.delay(1, 0);
    delay1.delay(2, 0);
  }
}

void checkCrossFade(){
  crossVal = analogRead(crossPin);
  mappedCrossVal = map(crossVal, 0, 1023, 0, 1);
  mixer1.gain(0, crossVal);
  mixer1.gain(1, 1 - crossVal);
  mixer1.gain(2, 1 - crossVal);
  mixer1.gain(3, 1 - crossVal);
}

void loop() {
  // put your main code here, to run repeatedly:
  checkBitCrush();
  checkDelay();
  checkCrossFade();
}