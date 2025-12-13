#include "output.h"

bool checkAux2RoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.aux2Config.enabled && levelCfg.roles.aux2){
        return true;
    }
    return false;
}

void showSingleAux2Light(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkAux2RoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    analogWrite(channelCfg.pin, 255);
    return;
}

void showRGBAux2Light(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.aux2Config.firstLed, channelCfg.aux2Config.numLeds);
        return;
    }

    if(!checkAux2RoleApplys(state, channel)){
        clearSection(channel, channelCfg.aux2Config.firstLed, channelCfg.aux2Config.numLeds);
        return;
    }

    CRGB color = reorderColor(CRGB::White, channelCfg.colorOrder); // Make color configurable
    setLedsColor(channel, channelCfg.aux2Config.firstLed, channelCfg.aux2Config.numLeds, color);
    return;
}

void showAux2Light(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleAux2Light(state, channel);
            break;
        case RGB_LED:
            showRGBAux2Light(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }

}