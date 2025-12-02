#include "output.h"

bool checkAux2RoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.roles.aux2 && levelCfg.roles.aux2){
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

    if(!(channelCfg.roles.aux2 && levelCfg.roles.aux2)){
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
        clearStrip(channel);
        return;
    }

    if(!checkAux2RoleApplys(state, channel)){
        clearStrip(channel); //turn off if doesn't match
        return;
    }

    CRGB color = reorderColor(CRGB::White, channelCfg.colorOrder); // Make color configurable
    for(int i=0;i<channelCfg.stripLedCount;i++){
        setLedColor(channel, i, color);
    }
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