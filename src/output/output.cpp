#include "output.h"

CRGB led_strips[MAX_CHANNELS][NUM_STRIP_LEDS];

// Private functions
void clearStrip(int channel){
    fillStrip(channel, CRGB::Black);
}

void fillStrip(int channel, CRGB color){
    for(int i = 0; i < NUM_STRIP_LEDS; i++){
        setLedColor(channel, i, color);
    }
}

void setLedColor(int channel, int led, CRGB color){
    led_strips[channel][led] = color;
}

CRGB reorderColor(CRGB color, EOrder order){
    CRGB newColor = CRGB::Black;
    switch(order){
        case RGB:
            newColor = CRGB(color.r, color.g, color.b);
            break;
        case RBG:
            newColor = CRGB(color.r, color.b, color.g);
            break;
        case GRB:
            newColor = CRGB(color.g, color.r, color.b);
            break;
        case GBR:
            newColor = CRGB(color.g, color.b, color.r);
            break;
        case BRG:
            newColor = CRGB(color.b, color.r, color.g);
            break;
        case BGR:
            newColor = CRGB(color.b, color.g, color.r);
            break;
        default:
            newColor = CRGB::Black;
            Serial.print("Invalid color order: ");
            Serial.println(order);
            break;
    }
    return newColor;
}

// Public functions
void SetupOutput(Config cfg){
    // setup led outputs
    for (int i = 0; i < MAX_CHANNELS; i++) {
        if (cfg.outputConfig.channelConfigs[i].type == SINGLE_LED){
            pinMode(cfg.outputConfig.channelConfigs[i].pin, OUTPUT);
        }else if (cfg.outputConfig.channelConfigs[i].type == RGB_LED){
            EOrder order = cfg.outputConfig.channelConfigs[i].colorOrder;

            if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_1){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_1, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_2){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_2, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_3){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_3, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_4){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_4, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_5){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_5, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_6){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_6, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_7){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_7, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_8){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_8, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_9){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_9, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_10){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_10, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_11){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_11, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_12){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_12, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_13){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_13, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_14){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_14, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_15){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_15, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else if(cfg.outputConfig.channelConfigs[i].pin == OUTPUT_PIN_16){
                FastLED.addLeds<CHIPSET, OUTPUT_PIN_16, COLOR_ORDER>(led_strips[i], NUM_STRIP_LEDS);
            }else{
                Serial.print("Invalid pin for LED strip: ");
                Serial.println(cfg.outputConfig.channelConfigs[i].pin);
            }
            
        }
    }

    //FastLED.setMaxPowerInVoltsAndMilliamps(VOLTS, MAX_AMPS); //Not using due to issues with fading
    FastLED.setBrightness(BRIGHTNESS); // Make configurable on the global animation tab
    FastLED.clear();
    FastLED.show();
}

void ShowState(State* state){
    for (int i = 0; i < MAX_CHANNELS; i++) {
        showRole(state, i);
    }
    FastLED.show();
}

void showRole(State* state, int channel){
    // Check if roles apply in order of priority and apply the highest priority one that does
    if(checkHazardRoleApplys(state, channel)){
        return showHazardLight(state, channel);
    }else if(checkBrakeRoleApplys(state, channel)){
        return showBrakeLight(state, channel);
    }else if(checkEmergencyRoleApplys(state, channel)){
        return showEmergencyLight(state, channel);
    }else if(checkUnderglowRoleApplys(state, channel)){
        return showUnderglow(state, channel);
    }else if(checkLeftTurnRoleApplys(state, channel)){
        return showLeftTurnSignal(state, channel);
    }else if(checkRightTurnRoleApplys(state, channel)){
        return showRightTurnSignal(state, channel);
    }else if(checkHeadLightRoleApplys(state, channel)){
        return showHeadLight(state, channel);
    }else if(checkTailLightRoleApplys(state, channel)){
        return showTailLight(state, channel);
    }else if(checkReverseLightRoleApplys(state, channel)){
        return showReverseLight(state, channel);
    }else if(checkRunningLightRoleApplys(state, channel)){
        return showRunningLight(state, channel);
    }else if(checkAux1RoleApplys(state, channel)){
        return showAux1Light(state, channel);
    }else if(checkAux2RoleApplys(state, channel)){
        return showAux2Light(state, channel);
    }else if(checkExhaustRoleApplys(state, channel)){
        return showExhaust(state, channel);
    }else if(checkThrottleBrakeLightRoleApplys(state, channel)){
        return showThrottleBrakeLight(state, channel);
    }
}