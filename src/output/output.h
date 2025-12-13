#ifndef OUTPUT_H
#define OUTPUT_H
#include "../config/config.h"


void SetupOutput(Config cfg);

void ShowState(State* state);

void showRole(State* state, int channel);
CRGB reorderColor(CRGB color, EOrder order);
void clearStrip(int channel);
void clearSection(int channel, int led, int numLeds);
void fillStrip(int channel, CRGB color);
void setLedColor(int channel, int led, CRGB color);
void setLedsColor(int channel, int led, int numLeds, CRGB color);

bool checkHazardRoleApplys(State* state, int channel);
void showHazardLight(State* state, int channel);

bool checkBrakeRoleApplys(State* state, int channel);
void showBrakeLight(State* state, int channel);

bool checkLeftTurnRoleApplys(State* state, int channel);
void showLeftTurnSignal(State* state, int channel);

bool checkRightTurnRoleApplys(State* state, int channel);
void showRightTurnSignal(State* state, int channel);

bool checkHeadLightRoleApplys(State* state, int channel);
void showHeadLight(State* state, int channel);

bool checkTailLightRoleApplys(State* state, int channel);
void showTailLight(State* state, int channel);

bool checkReverseLightRoleApplys(State* state, int channel);
void showReverseLight(State* state, int channel);

bool checkRunningLightRoleApplys(State* state, int channel);
void showRunningLight(State* state, int channel);

bool checkAux1RoleApplys(State* state, int channel);
void showAux1Light(State* state, int channel);

bool checkAux2RoleApplys(State* state, int channel);
void showAux2Light(State* state, int channel);

bool checkUnderglowRoleApplys(State* state, int channel);
void showUnderglow(State* state, int channel);

bool checkEmergencyRoleApplys(State* state, int channel);
void showEmergencyLight(State* state, int channel);

bool checkExhaustRoleApplys(State* state, int channel);
void showExhaust(State* state, int channel);

bool checkThrottleBrakeLightRoleApplys(State* state, int channel);
void showThrottleBrakeLight(State* state, int channel);

#endif