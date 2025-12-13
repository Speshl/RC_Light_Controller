#include "output.h"

bool checkBrakeRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.brakeConfig.enabled && levelCfg.roles.brake && state->inputState.brakes){
        return true;
    }
    return false;
}

void showSingleBrake(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkBrakeRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    analogWrite(channelCfg.pin, 255);
    return;
}

void showRGBBrake(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.brakeConfig.firstLed, channelCfg.brakeConfig.numLeds);
        return;
    }

    if(!checkBrakeRoleApplys(state, channel)){
        clearSection(channel, channelCfg.brakeConfig.firstLed, channelCfg.brakeConfig.numLeds); //turn off if doesn't match
        return;
    }

    CRGB color = reorderColor(channelCfg.brakeConfig.primaryColor, channelCfg.colorOrder); // Make color configurable
    setLedsColor(channel, channelCfg.brakeConfig.firstLed, channelCfg.brakeConfig.numLeds, color);
    return;
}

void showBrakeLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleBrake(state, channel);
            break;
        case RGB_LED:
            showRGBBrake(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}