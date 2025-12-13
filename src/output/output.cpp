#include "output.h"

CRGB led_strips[MAX_CHANNELS][NUM_STRIP_LEDS];
// Private functions

void clear(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    switch(channelCfg.type){
        case SINGLE_LED:
            analogWrite(channelCfg.pin, 0);
            break;
        case RGB_LED:
            clearStrip(channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}

void clearStrip(int channel){
    fillStrip(channel, CRGB::Black);
}

void clearSection(int channel, int led, int numLeds){
    setLedsColor(channel, led, numLeds, CRGB::Black);
}

void fillStrip(int channel, CRGB color){
    for(int i = 0; i < NUM_STRIP_LEDS; i++){
        setLedColor(channel, i, color);
    }
}

void setLedColor(int channel, int led, CRGB color){
    led_strips[channel][led] = color;
}

void setLedsColor(int channel, int led, int numLeds, CRGB color){
    for(int i = led; i < led + numLeds; i++){
        setLedColor(channel, i, color);
    }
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
    bool roleFound = false;
    // Check all roles that apply to channel
    if(checkThrottleBrakeLightRoleApplys(state, channel)){
        showThrottleBrakeLight(state, channel);
        roleFound = true;
    }
    
    if(checkExhaustRoleApplys(state, channel)){
        showExhaust(state, channel);
        roleFound = true;
    }

    if(checkAux2RoleApplys(state, channel)){
        showAux2Light(state, channel);
        roleFound = true;
    }

    if(checkAux1RoleApplys(state, channel)){
        showAux1Light(state, channel);
        roleFound = true;
    }

    if(checkRunningLightRoleApplys(state, channel)){
        showRunningLight(state, channel);
        roleFound = true;
    }

    if(checkTailLightRoleApplys(state, channel)){
        showTailLight(state, channel);
        roleFound = true;
    }

    if(checkHeadLightRoleApplys(state, channel)){
        showHeadLight(state, channel);
        roleFound = true;
    }

    if(checkRightTurnRoleApplys(state, channel)){
        showRightTurnSignal(state, channel);
        roleFound = true;
    }

    if(checkLeftTurnRoleApplys(state, channel)){
        showLeftTurnSignal(state, channel);
        roleFound = true;
    }

    if(checkUnderglowRoleApplys(state, channel)){
        showUnderglow(state, channel);
        roleFound = true;
    }

    if(checkEmergencyRoleApplys(state, channel)){
        showEmergencyLight(state, channel);
        roleFound = true;
    }

    if(checkReverseLightRoleApplys(state, channel)){
        showReverseLight(state, channel);
        roleFound = true;
    }

    if(checkBrakeRoleApplys(state, channel)){
        showBrakeLight(state, channel);
        roleFound = true;
    }

    if(checkHazardRoleApplys(state, channel)){
        showHazardLight(state, channel);
        roleFound = true;
    }

    // if no roles apply, clear the strip
    if(!roleFound){
        clear(state, channel);
    }
}