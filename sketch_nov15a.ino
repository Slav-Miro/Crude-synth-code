#include <Audio.h>   // only here to confirm the Audio Library is installed
#include <unistd.h>
#include "AudioObj.h"

#define POT1 A0
#define POT2 A1
#define POT3 A2

#define BUTTON1 0
#define BUTTON2 1
#define BUTTON3 2
#define BUTTON4 3
#define BUTTON5 4
#define BUTTON6 5
#define BUTTON7 6
#define BUTTON8 7
#define BUTTON9 8
#define BUTTON10 9
#define BUTTON11 11
#define BUTTON12 18

#define BUFFER_SIZE 8

int buffer[BUFFER_SIZE] = {0};
int buffer_index = 0;
int buffer_sum = 0;
float buffer_avg = 0;

int BUTTON_DEF_ARR[12] = {BUTTON1, BUTTON2, BUTTON3, BUTTON4, BUTTON5, BUTTON6, BUTTON7, BUTTON8, BUTTON9, BUTTON10, BUTTON11, BUTTON12};

void printb(int val){
  uint32_t mask = 0b10000000000000000000000000000000;
  for (int i = 0 ; i < 32 ; i ++){
    Serial.printf("%s", ((mask >> i) & val) ? "1" : "0");
  }
  Serial.printf("\n");
}

AudioObj audio_obj(BUTTON_DEF_ARR);
AudioOutputMQS  mqs;
AudioConnection patch1(audio_obj, 0, mqs, 0);
AudioConnection patch2(audio_obj, 0, mqs, 1);

void setup() {
  Serial.begin(115200);           // USB serial; the baud rate is ignored

  for (int i = 0 ; i < 12 ; i ++){
    pinMode(BUTTON_DEF_ARR[i], INPUT_PULLUP);
  }
    //tone(10, 440);


  audio_obj.debugging_stats();
  AudioMemory(10);
}

void loop() {

  audio_obj.button_screen();

}