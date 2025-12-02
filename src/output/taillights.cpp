#include "output.h"

bool checkTailLightRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.roles.tail && levelCfg.roles.tail){
        return true;
    }
    return false;
}

void showSingleTailLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkTailLightRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    analogWrite(channelCfg.pin, 75); // low power for tail lights
    return;
}

void showRGBTailLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearStrip(channel);
        return;
    }

    if(!checkTailLightRoleApplys(state, channel)){
        clearStrip(channel); //turn off if doesn't match
        return;
    }

    CRGB color = reorderColor(CRGB(127, 0, 0), channelCfg.colorOrder); // Make color configurable
    for(int i=0;i<channelCfg.stripLedCount;i++){
        setLedColor(channel, i, color);
    }
    return;
}

void showTailLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleTailLight(state, channel);
            break;
        case RGB_LED:
            showRGBTailLight(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}