#include "output.h"

bool checkRightTurnRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.rightTurnConfig.enabled && levelCfg.roles.rightTurn && state->inputState.rightTurn){
        return true;
    }
    return false;
}

void showSingleRightTurn(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkRightTurnRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    if(state->animationState.roleStates.rightTurn.blinkOn){
        analogWrite(channelCfg.pin, 255);
    }else{
        analogWrite(channelCfg.pin, 0);
    }
    return;
}

void showRGBRightTurn(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.rightTurnConfig.firstLed, channelCfg.rightTurnConfig.numLeds);
        return;
    }

    if(!checkRightTurnRoleApplys(state, channel)){
        clearSection(channel, channelCfg.rightTurnConfig.firstLed, channelCfg.rightTurnConfig.numLeds);
        return;
    }

    if(state->animationState.roleStates.rightTurn.blinkOn){
        CRGB color = reorderColor(channelCfg.rightTurnConfig.primaryColor, channelCfg.colorOrder); // Make color configurable
        setLedsColor(channel, channelCfg.rightTurnConfig.firstLed, channelCfg.rightTurnConfig.numLeds, color);
    }else{
        clearSection(channel, channelCfg.rightTurnConfig.firstLed, channelCfg.rightTurnConfig.numLeds);
    }
    return;
}

void showRightTurnSignal(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleRightTurn(state, channel);
            break;
        case RGB_LED:
            showRGBRightTurn(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}