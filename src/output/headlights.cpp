#include "output.h"

bool checkHeadLightRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.headConfig.enabled && levelCfg.roles.head){
        return true;
    }
    return false;
}

void showSingleHeadLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkHeadLightRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    analogWrite(channelCfg.pin, 255);
    return;
}

void showRGBHeadLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.headConfig.firstLed, channelCfg.headConfig.numLeds);
        return;
    }

    if(!checkHeadLightRoleApplys(state, channel)){
        clearSection(channel, channelCfg.headConfig.firstLed, channelCfg.headConfig.numLeds); //turn off if doesn't match
        return;
    }

    CRGB color = reorderColor(CRGB::White, channelCfg.colorOrder); // Make color configurable
    setLedsColor(channel, channelCfg.headConfig.firstLed, channelCfg.headConfig.numLeds, color);
    return;
}

void showHeadLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleHeadLight(state, channel);
            break;
        case RGB_LED:
            showRGBHeadLight(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}