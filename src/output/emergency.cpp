#include "output.h"

bool checkEmergencyRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.emergencyConfig.enabled && levelCfg.roles.emergency){
        return true;
    }
    return false;
}

void showEmergencyLightSolid(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    CRGB color = reorderColor(channelCfg.emergencyConfig.primaryColor, channelCfg.colorOrder);
    if(state->animationState.emergency.solidAlternateColor){
        color = reorderColor(channelCfg.emergencyConfig.secondaryColor, channelCfg.colorOrder);
    }

    setLedsColor(channel, channelCfg.emergencyConfig.firstLed, channelCfg.emergencyConfig.numLeds, color);
}

void showEmergencyLightWrap(State* state, int channel){ //Split
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    CRGB primaryColor = reorderColor(channelCfg.emergencyConfig.primaryColor, channelCfg.colorOrder);
    CRGB secondaryColor = reorderColor(channelCfg.emergencyConfig.secondaryColor, channelCfg.colorOrder);

   int stopPos = channelCfg.emergencyConfig.firstLed + channelCfg.emergencyConfig.numLeds;

    for(int i=channelCfg.emergencyConfig.firstLed;i<stopPos;i++){
        if((state->animationState.emergency.strobePos == 0 || state->animationState.emergency.strobePos == 2)){
            if(i < stopPos/2){
                setLedColor(channel, i, secondaryColor);
            }else{
                setLedColor(channel, i, primaryColor);
            }
        }else if((state->animationState.emergency.strobePos == 3 || state->animationState.emergency.strobePos == 5)){
            if(i >= stopPos/2){
                setLedColor(channel, i, secondaryColor);
            }else{
                setLedColor(channel, i, primaryColor);
            }
        }else{
            setLedColor(channel, i, secondaryColor);
        }
    }
}

void showRGBEmergencyLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.emergencyConfig.firstLed, channelCfg.emergencyConfig.numLeds);
        return;
    }

    if(!checkEmergencyRoleApplys(state, channel)){
        clearSection(channel, channelCfg.emergencyConfig.firstLed, channelCfg.emergencyConfig.numLeds);
        return;
    }

    switch(state->config.outputConfig.channelConfigs[channel].emergencyConfig.type){
        case EMERGENCY_WRAP:
            showEmergencyLightWrap(state, channel);
            break;
        case EMERGENCY_SOLID:
        default:
            showEmergencyLightSolid(state, channel);
            break;
    }
}

void showSingleEmergencyLights(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        analogWrite(channelCfg.pin, 0);
        return;
    }

    if(!checkEmergencyRoleApplys(state, channel)){
        analogWrite(channelCfg.pin, 0); //turn off if doesn't match
        return;
    }

    bool onEven = false;
    if(channelCfg.emergencyConfig.strobePos % 2 == 0){
        onEven = true;
    }

    if(state->animationState.emergency.strobePos % 2 == 0 && onEven){
        analogWrite(channelCfg.pin, 255); // on on even positions
        return;
    }else if(state->animationState.emergency.strobePos % 2 == 1 && !onEven){
        analogWrite(channelCfg.pin, 255); // on on odd positions
        return;
    }

    analogWrite(channelCfg.pin, 0);
    return;
}

void showEmergencyLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    switch(channelCfg.type){
        case SINGLE_LED:
            showSingleEmergencyLights(state, channel);
            break;
        case RGB_LED:
            showRGBEmergencyLight(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}