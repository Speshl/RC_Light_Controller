#include "output.h"

bool checkLeftTurnRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.leftTurnConfig.enabled && levelCfg.roles.leftTurn && state->inputState.leftTurn){
        return true;
    }
    return false;
}

void showSingleLeftTurn(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkLeftTurnRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    if(state->animationState.roleStates.leftTurn.blinkOn){
        analogWrite(channelCfg.pin, 255);
    }else{
        analogWrite(channelCfg.pin, 0);
    }
    return;
}

void showRGBLeftTurn(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.leftTurnConfig.firstLed, channelCfg.leftTurnConfig.numLeds);
        return;
    }

    if(!checkLeftTurnRoleApplys(state, channel)){
        clearSection(channel, channelCfg.leftTurnConfig.firstLed, channelCfg.leftTurnConfig.numLeds); //turn off if doesn't match
        return;
    }

    if(state->animationState.roleStates.leftTurn.blinkOn){
        CRGB color = reorderColor(channelCfg.leftTurnConfig.primaryColor, channelCfg.colorOrder); // Make color configurable
        setLedsColor(channel, channelCfg.leftTurnConfig.firstLed, channelCfg.leftTurnConfig.numLeds, color);
    }else{
        clearSection(channel, channelCfg.leftTurnConfig.firstLed, channelCfg.leftTurnConfig.numLeds);
    }
    return;
}

void showLeftTurnSignal(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleLeftTurn(state, channel);
            break;
        case RGB_LED:
            showRGBLeftTurn(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}