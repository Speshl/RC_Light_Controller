#include "output.h"

bool checkAux1RoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.aux1Config.enabled && levelCfg.roles.aux1){
        return true;
    }
    return false;
}

void showSingleAux1Light(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkAux1RoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    analogWrite(channelCfg.pin, 255);
    return;
}

void showRGBAux1Light(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.aux1Config.firstLed, channelCfg.aux1Config.numLeds);
        return;
    }

    if(!checkAux1RoleApplys(state, channel)){
        clearSection(channel, channelCfg.aux1Config.firstLed, channelCfg.aux1Config.numLeds); //turn off if doesn't match
        return;
    }

    CRGB color = reorderColor(CRGB::White, channelCfg.colorOrder); // Make color configurable
    setLedsColor(channel, channelCfg.aux1Config.firstLed, channelCfg.aux1Config.numLeds, color);
    return;
}

void showAux1Light(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleAux1Light(state, channel);
            break;
        case RGB_LED:
            showRGBAux1Light(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}