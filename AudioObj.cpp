#include "AudioObj.h"

AudioObj::AudioObj(int *BUTTON_DEF) : AudioStream(0, NULL) {
    for (int i = 0; i < 12; i++) {
        BUTTON_ARR[i] = BUTTON_DEF[i];
        double freq = 261.63 * pow(2.0, i / 12.0);
        delta[i] = (uint32_t)(freq * 4294967296.0 / AUDIO_SAMPLE_RATE_EXACT);
    }
}

void AudioObj::printBits(uint16_t test_val){
    uint32_t mask = 0x8000;
    for (int i = 0 ; i < 16 ; i++){
        Serial.printf("%d", ((mask >> i) & test_val) ? 1 : 0);
    }
    Serial.print("\n");
}

void AudioObj::button_screen(){
    // Read each pin first
    
    uint16_t screenshot = 0;
    for (int i = 0 ; i < 12 ; i ++){
        bool on = digitalRead(BUTTON_ARR[i]);
        screenshot |= (uint16_t)(!on) << i;
    }

    printBits(screenshot);
    button_presses.store(screenshot);
}

void AudioObj::update(void){
    audio_block_t * block = allocate();
    // break if set up doesnt work
    if (!block) return;
    uint16_t keys = button_presses.load();

    for (int i = 0 ; i < AUDIO_BLOCK_SAMPLES; i++){
        int32_t sum = 0;

        for (int voices = 0; voices < 12 ; voices++){
            if (keys & (1u << voices)){
                phase[voices] += delta[voices];
                sum += (int16_t)(phase[voices] >> 16);
            }
        }
        
        // allow for 4 notes to at least make a chord
        sum /= 4;
        // Cut it off instead of overflowing
        if (sum > 32767) sum = 32767;
        if (sum < -32767) sum = -32767;

        block->data[i] = (int16_t)sum;
    }

    transmit(block);
    release(block);
}