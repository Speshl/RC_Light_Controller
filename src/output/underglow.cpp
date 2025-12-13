#include "output.h"

bool checkUnderglowRoleApplys(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(channelCfg.underglowConfig.enabled && levelCfg.roles.underglow){
        return true;
    }
    return false;
}

void showUnderglowSolid(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];

    CRGB color = reorderColor(channelCfg.underglowConfig.primaryColor, channelCfg.colorOrder);
    setLedsColor(channel, channelCfg.underglowConfig.firstLed, channelCfg.underglowConfig.numLeds, color);
    return;
}

void showUnderglowBreathe(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];

    //int brightness = 127.5 * (1.0 + sin(millis() / 2000.0 * PI));
    CRGB initialColor = channelCfg.underglowConfig.primaryColor;
    if(state->animationState.underglow.breatheState >= 3){
        initialColor = channelCfg.underglowConfig.secondaryColor;
    }

    uint8_t raw = state->animationState.underglow.breatheBrightness;
    uint8_t gamma = ease8InOutCubic(raw); // or dim8_video(raw)
    CRGB dimmed = initialColor;
    dimmed.nscale8_video(gamma);
    CRGB color = reorderColor(dimmed, channelCfg.colorOrder);
    setLedsColor(channel, channelCfg.underglowConfig.firstLed, channelCfg.underglowConfig.numLeds, color);
    return;
}

void showUnderglowPalette(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];

    CRGBPalette16 palette;
    switch(channelCfg.underglowConfig.palette){
        case PALETTE_RAINBOW:
            palette = RainbowColors_p;
            break;
        case PALETTE_CLOUD:
            palette = CloudColors_p;
            break;
        case PALETTE_LAVA:
            palette = LavaColors_p;
            break;
        case PALETTE_OCEAN:
            palette = OceanColors_p;
            break;
        case PALETTE_FOREST:
            palette = ForestColors_p;
            break;
        case PALETTE_PARTY:
            palette = PartyColors_p;
            break;
        case PALETTE_HEAT:
            palette = HeatColors_p;
            break;
        default:
            palette = RainbowColors_p;
            break;
    }

    int speed = 3;
    // if(channelCfg.underglowConfig.speed > 0){
    //     speed = channelCfg.underglowConfig.speed;
    // }

    CRGB color = reorderColor(ColorFromPalette(palette, state->animationState.underglow.palettePos / speed, 255, LINEARBLEND), channelCfg.colorOrder);
    setLedsColor(channel, channelCfg.underglowConfig.firstLed, channelCfg.underglowConfig.numLeds, color);
    return;
}

void showRGBUnderglow(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];
    LevelConfig levelCfg = state->config.levelConfigs[state->inputState.level];

    if(!state->inputState.enabled){
        clearSection(channel, channelCfg.underglowConfig.firstLed, channelCfg.underglowConfig.numLeds);
        return;
    }

    if(!checkUnderglowRoleApplys(state, channel)){
        clearSection(channel, channelCfg.underglowConfig.firstLed, channelCfg.underglowConfig.numLeds);
        return;
    }

    switch(channelCfg.underglowConfig.type){
        case UNDERGLOW_BREATHE:
            showUnderglowBreathe(state, channel);
            break;
        case UNDERGLOW_PALETTE:
            showUnderglowPalette(state, channel);
            break;
        case UNDERGLOW_SOLID:
        default:
            showUnderglowSolid(state, channel);
            break;
    }
}

void showUnderglow(State* state, int channel){
    OutputChannelConfig channelCfg = state->config.outputConfig.channelConfigs[channel];

    switch(channelCfg.type){
        case SINGLE_LED:
            // Single LED not supported for underglow
            break;
        case RGB_LED:
            showRGBUnderglow(state, channel);
            break;
        default:
            //Serial.println("Invalid output type");
            break;
    }
}