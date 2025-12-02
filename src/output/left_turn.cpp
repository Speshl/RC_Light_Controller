#include "output.h"

bool checkLeftTurnRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.roles.leftTurn && levelCfg.roles.leftTurn && state->inputState.leftTurn){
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
        clearStrip(channel);
        return;
    }

    if(!checkLeftTurnRoleApplys(state, channel)){
        clearStrip(channel); //turn off if doesn't match
        return;
    }

    if(state->animationState.roleStates.leftTurn.blinkOn){
        CRGB color = reorderColor(channelCfg.turnSignalConfig.primaryColor, channelCfg.colorOrder); // Make color configurable
        for(int i=0;i<channelCfg.stripLedCount;i++){
            setLedColor(channel, i, color);
        }
    }else{
        clearStrip(channelCfg.pin);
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