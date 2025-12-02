#include "output.h"

bool checkHazardRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.roles.hazard && levelCfg.roles.hazard && state->inputState.hazards){
        return true;
    }
    return false;
}

void showSingleHazard(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkHazardRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(state->animationState.roleStates.hazards.blinkOn){
        analogWrite(channelCfg.pin, 255);
    }
    analogWrite(channelCfg.pin, 0);
    return;
}

void showRGBHazard(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearStrip(channel);
        return;
    }

    if(!checkHazardRoleApplys(state, channel)){
        clearStrip(channel);
        return;
    }

    if(state->animationState.roleStates.hazards.blinkOn){
        CRGB color = reorderColor(CRGB::Gold, channelCfg.colorOrder);
        for(int i=0;i<channelCfg.stripLedCount;i++){
            setLedColor(channel, i, color);
        }
    }
    clearStrip(channelCfg.pin);
    return; // Hazards handled, exit function
}

void showHazardLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleHazard(state, channel);
            break;
        case RGB_LED:
            showRGBHazard(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}