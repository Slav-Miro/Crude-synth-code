#include "AudioObj.h"

AudioObj::AudioObj(){
    Serial.print("Audio object initialized\n");
}

void AudioObj::printBits(uint16_t test_val){
    uint32_t mask = 0x8000;
    for (int i = 0 ; i < 16 ; i++){
        Serial.printf("%d", ((mask >> i) & test_val) ? 1 : 0);
    }
    Serial.print("\n");
}