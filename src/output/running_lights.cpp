#include "output.h"

bool checkRunningLightRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.runningConfig.enabled && levelCfg.roles.running){
        return true;
    }
    return false;
}

void showSingleRunningLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkRunningLightRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    analogWrite(channelCfg.pin, 100); // low power for running lights
    return;
}

void showRGBRunningLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.runningConfig.firstLed, channelCfg.runningConfig.numLeds);
        return;
    }

    if(!checkRunningLightRoleApplys(state, channel)){
        clearSection(channel, channelCfg.runningConfig.firstLed, channelCfg.runningConfig.numLeds); //turn off if doesn't match
        return;
    }

    CRGB color = reorderColor(channelCfg.runningConfig.primaryColor, channelCfg.colorOrder); // Make color configurable
    setLedsColor(channel, channelCfg.runningConfig.firstLed, channelCfg.runningConfig.numLeds, color);
    return;
}

void showRunningLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleRunningLight(state, channel);
            break;
        case RGB_LED:
            showRGBRunningLight(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}