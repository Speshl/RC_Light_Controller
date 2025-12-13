#include "output.h"

bool checkThrottleBrakeLightRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.throttleBrakeConfig.enabled && levelCfg.roles.throttleBrake){
        return true;
    }
    return false;
}

void showThrottleBrakeLightTop(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];

    int valuePerLed = (INPUT_HIGH - INPUT_MID) / channelCfg.throttleBrakeConfig.numLeds;
    int absValue = abs(state->inputValues.esc - INPUT_MID);
    int numFullLeds = absValue / valuePerLed;
    int partialBrightness = absValue % valuePerLed;

    CRGB color = reorderColor(channelCfg.throttleBrakeConfig.throttleColor, channelCfg.colorOrder);
    if (state->inputValues.esc < INPUT_MID){
        color = reorderColor(channelCfg.throttleBrakeConfig.brakeColor, channelCfg.colorOrder);
    }

    int stopPos = channelCfg.throttleBrakeConfig.firstLed + channelCfg.throttleBrakeConfig.numLeds;

    for(int i=channelCfg.throttleBrakeConfig.firstLed; i<stopPos; i++){
        int idx = (stopPos-1)-i;
        if(i < numFullLeds){
            setLedColor(channel, idx, color);
        }else if(i == numFullLeds){
            float percentBrightness = ((float)partialBrightness / (float)valuePerLed);
            setLedColor(channel, idx, color.scale8(255 * percentBrightness));
        }else{
            setLedColor(channel, idx, CRGB::Black);
        }
    }
}

void showThrottleBrakeLightBottom(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];

    int valuePerLed = (INPUT_HIGH - INPUT_MID) / channelCfg.throttleBrakeConfig.numLeds;
    int absValue = abs(state->inputValues.esc - INPUT_MID);
    int numFullLeds = absValue / valuePerLed;
    int partialBrightness = absValue % valuePerLed;

    CRGB color = reorderColor(channelCfg.throttleBrakeConfig.throttleColor, channelCfg.colorOrder);
    if (state->inputValues.esc < INPUT_MID){
        color = reorderColor(channelCfg.throttleBrakeConfig.brakeColor, channelCfg.colorOrder);
    }

    int stopPos = channelCfg.throttleBrakeConfig.firstLed + channelCfg.throttleBrakeConfig.numLeds;

    for(int i=channelCfg.throttleBrakeConfig.firstLed; i<stopPos; i++){
        if(i < numFullLeds){
            setLedColor(channel, i, color);
        }else if(i == numFullLeds){
            float percentBrightness = ((float)partialBrightness / (float)valuePerLed);
            setLedColor(channel, i, color.scale8(255 * percentBrightness));
        }else{
            setLedColor(channel, i, CRGB::Black);
        }
    }
}

void showThrottleBrakeLightMid(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];

    int valuePerLed = (INPUT_HIGH - INPUT_MID) / channelCfg.throttleBrakeConfig.numLeds;
    int absValue = abs(state->inputValues.esc - INPUT_MID);
    int numFullLeds = absValue / valuePerLed;
    int partialBrightness = absValue % valuePerLed;

    CRGB color = reorderColor(channelCfg.throttleBrakeConfig.throttleColor, channelCfg.colorOrder);
    if (state->inputValues.esc < INPUT_MID){
        color = reorderColor(channelCfg.throttleBrakeConfig.brakeColor, channelCfg.colorOrder);
    }

    int stopPos = channelCfg.throttleBrakeConfig.firstLed + channelCfg.throttleBrakeConfig.numLeds;

    for(int i=channelCfg.throttleBrakeConfig.firstLed; i<stopPos; i++){
        int leftIdx = (stopPos/2)-i-1;
        int rightIdx = (stopPos/2)+i;
        if(i < numFullLeds){
            setLedColor(channel, leftIdx, color);
            setLedColor(channel, rightIdx, color);
        }else if(i == numFullLeds){
            float percentBrightness = ((float)partialBrightness / (float)valuePerLed);
            setLedColor(channel, leftIdx, color.scale8(255 * percentBrightness));
            setLedColor(channel, rightIdx, color.scale8(255 * percentBrightness));
        }else{
            setLedColor(channel, leftIdx, CRGB::Black);
            setLedColor(channel, rightIdx, CRGB::Black);
        }
    }
}

void showRGBThrottleBrakeLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearStrip(channel);
        return;
    }

    if(!checkThrottleBrakeLightRoleApplys(state, channel)){
        clearStrip(channel);
        return;
    }

    switch(channelCfg.throttleBrakeConfig.type){
        case TB_TOP:
            showThrottleBrakeLightTop(state, channel);
            break;
        case TB_BOTTOM:
            showThrottleBrakeLightBottom(state, channel);
            break;
        case TB_MID:
        default:
            showThrottleBrakeLightMid(state, channel);
            break;
    }
}

void showThrottleBrakeLight(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];

    switch(channelCfg.type){
        case SINGLE_LED:
            // Single LED not supported for throttle/brake lights
            break;
        case RGB_LED:
            showRGBThrottleBrakeLight(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}