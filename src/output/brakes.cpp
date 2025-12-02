#include "output.h"

bool checkBrakeRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.roles.brake && levelCfg.roles.brake && state->inputState.brakes){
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
        clearStrip(channel);
        return;
    }

    if(!checkBrakeRoleApplys(state, channel)){
        clearStrip(channel); //turn off if doesn't match
        return;
    }

    CRGB color = reorderColor(CRGB::Red, channelCfg.colorOrder); // Make color configurable
    for(int i=0;i<channelCfg.stripLedCount;i++){
        setLedColor(channel, i, color);
    }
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