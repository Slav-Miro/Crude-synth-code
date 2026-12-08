#pragma once
#include <Arduino.h>
#include <atomic>
#include <AudioStream.h>

#define BUTTON1_MASK    0x0001
#define BUTTON2_MASK    0x0002
#define BUTTON3_MASK    0x0004
#define BUTTON4_MASK    0x0008
#define BUTTON5_MASK    0x0010
#define BUTTON6_MASK    0x0020
#define BUTTON7_MASK    0x0040
#define BUTTON8_MASK    0x0080
#define BUTTON9_MASK    0x0100
#define BUTTON10_MASK   0x0200
#define BUTTON11_MASK   0x0400
#define BUTTON12_MASK   0x0800

class AudioObj : public AudioStream{
    private:
        int BUTTON_ARRAY[12] = {BUTTON1_MASK, BUTTON2_MASK, BUTTON3_MASK, BUTTON4_MASK, BUTTON5_MASK, BUTTON6_MASK, BUTTON7_MASK ,BUTTON8_MASK, BUTTON9_MASK, BUTTON10_MASK, BUTTON11_MASK, BUTTON12_MASK};
        
        // Update when have access to TEENSY board...
        int BUTTON_ARR[12];
        // Pin number for potentiometers input

        /*
                ____
               /    \
              /      \
             /        \______
            /                \
        */
        // Should be soldered but I know I will mess up somewhere...
        std::uint8_t attack_pot_pin, decay_pot_pin, sustain_pot_pin, release_pot_pin;

        // Seperate vars for actual pot value
        std::uint16_t attack_pot_val, decay_pot_val, sustain_pot_val, release_pot_val;

        // Value for the actual waveform at sampling rate
        uint32_t output_wave;

        // Atomic values to ensure button press order is maintained
        // Also top 4 bits will be wave type
        std::atomic<uint16_t> button_presses;

        // Needed by the AudioStream extension
        uint32_t phase[12] = {0}, delta[12] = {0};

        void printBits(uint16_t);
    public:
        AudioObj(int *);
        void debugging_stats(){
            Serial.printf("BITMASKS BINARY VALUES\n");
            for (auto i : BUTTON_ARRAY){
                printBits(i);
            }
        }


        virtual void update(void);


        // Atomicaly update button values
        void button_screen();
};