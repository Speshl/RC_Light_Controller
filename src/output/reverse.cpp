#include "output.h"

bool checkReverseLightRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.reverseConfig.enabled && levelCfg.roles.reverse && state->inputState.reverse){
        return true;
    }
    return false;
}

void showSingleReverseLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkReverseLightRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    analogWrite(channelCfg.pin, 255);
    return;
}

void showRGBReverseLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.reverseConfig.firstLed, channelCfg.reverseConfig.numLeds);
        return;
    }

    if(!checkReverseLightRoleApplys(state, channel)){
        clearSection(channel, channelCfg.reverseConfig.firstLed, channelCfg.reverseConfig.numLeds);
        return;
    }

    CRGB color = reorderColor(CRGB::White, channelCfg.colorOrder); // Make color configurable
    setLedsColor(channel, channelCfg.reverseConfig.firstLed, channelCfg.reverseConfig.numLeds, color);
    return;
}

void showReverseLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleReverseLight(state, channel);
            break;
        case RGB_LED:
            showRGBReverseLight(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}