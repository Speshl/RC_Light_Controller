#include "config.h"

Config config;

Config GetBaseConfig(){
  Config cfg;

  cfg.sysConfig.forcedShutdown = false;
  
  for(int i=0; i<MAX_CHANNELS; i++){
    cfg.outputConfig.channelConfigs[i].pin = pinNums[i];
  }
  return cfg;
}

void PrintLeftTurnConfig(TurnConfig turnConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Left Turn : Enabled : ");
  Serial.println(turnConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Left Turn : Type : ");
  Serial.println(turnConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Left Turn : Primary Color: ");
  Serial.println(ColorToHexString(turnConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Left Turn : Secondary Color: ");
  Serial.println(ColorToHexString(turnConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Left Turn : First LED: ");
  Serial.println(turnConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Left Turn : Num LEDs: ");
  Serial.println(turnConfig.numLeds);


}

void PrintRightTurnConfig(TurnConfig turnConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Right Turn : Enabled : ");
  Serial.println(turnConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Right Turn : Type : ");
  Serial.println(turnConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Right Turn : Primary Color: ");
  Serial.println(ColorToHexString(turnConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Right Turn : Secondary Color: ");
  Serial.println(ColorToHexString(turnConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Right Turn : First LED: ");
  Serial.println(turnConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Right Turn : Num LEDs: ");
  Serial.println(turnConfig.numLeds);
}

void PrintBrakeConfig(BrakeConfig brakeConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Brake : Enabled : ");
  Serial.println(brakeConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Brake : Type: ");
  Serial.println(brakeConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Brake : Primary Color: ");
  Serial.println(ColorToHexString(brakeConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Brake : Secondary Color: ");
  Serial.println(ColorToHexString(brakeConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Right Turn : First LED: ");
  Serial.println(brakeConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Right Turn : Num LEDs: ");
  Serial.println(brakeConfig.numLeds);
}

void PrintTailConfig(TailConfig tailConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Tail : Enabled : ");
  Serial.println(tailConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Tail : Type: ");
  Serial.println(tailConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Tail : Primary Color: ");
  Serial.println(ColorToHexString(tailConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Tail : Secondary Color: ");
  Serial.println(ColorToHexString(tailConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Tail : First LED: ");
  Serial.println(tailConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Tail : Num LEDs: ");
  Serial.println(tailConfig.numLeds);
}

void PrintHeadConfig(HeadConfig headConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Head : Enabled : ");
  Serial.println(headConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Head : Type : ");
  Serial.println(headConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Head : Primary Color: ");
  Serial.println(ColorToHexString(headConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Head : Secondary Color: ");
  Serial.println(ColorToHexString(headConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Head : First LED: ");
  Serial.println(headConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Head : Num LEDs: ");
  Serial.println(headConfig.numLeds);
}

void PrintReverseConfig(ReverseConfig reverseConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Reverse : Enabled : ");
  Serial.println(reverseConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Reverse : Type : ");
  Serial.println(reverseConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Reverse : Primary Color: ");
  Serial.println(ColorToHexString(reverseConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Reverse : Secondary Color: ");
  Serial.println(ColorToHexString(reverseConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Reverse : First LED: ");
  Serial.println(reverseConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Reverse : Num LEDs: ");
  Serial.println(reverseConfig.numLeds);
}

void PrintHazardConfig(HazardConfig hazardConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Hazard : Enabled : ");
  Serial.println(hazardConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Hazard : Type : ");
  Serial.println(hazardConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Hazard : Primary Color: ");
  Serial.println(ColorToHexString(hazardConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Hazard : Secondary Color: ");
  Serial.println(ColorToHexString(hazardConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Hazard : First LED: ");
  Serial.println(hazardConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Hazard : Num LEDs: ");
  Serial.println(hazardConfig.numLeds);
}

void PrintRunningConfig(RunningConfig runningConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Running : Enabled : ");
  Serial.println(runningConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Running : Type : ");
  Serial.println(runningConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Running : Primary Color: ");
  Serial.println(ColorToHexString(runningConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Running : Secondary Color: ");
  Serial.println(ColorToHexString(runningConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Running : First LED: ");
  Serial.println(runningConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Running : Num LEDs: ");
  Serial.println(runningConfig.numLeds);
}

void PrintAux1Config(AuxConfig aux1Config, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux1 : Enabled : ");
  Serial.println(aux1Config.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux1 : Type : ");
  Serial.println(aux1Config.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux1 : Primary Color: ");
  Serial.println(ColorToHexString(aux1Config.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux1 : Secondary Color: ");
  Serial.println(ColorToHexString(aux1Config.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux1 : First LED: ");
  Serial.println(aux1Config.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux1 : Num LEDs: ");
  Serial.println(aux1Config.numLeds);
}

void PrintAux2Config(AuxConfig aux2Config, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux2 : Enabled : ");
  Serial.println(aux2Config.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux2 : Type : ");
  Serial.println(aux2Config.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux2 : Primary Color: ");
  Serial.println(ColorToHexString(aux2Config.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux2 : Secondary Color: ");
  Serial.println(ColorToHexString(aux2Config.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux2 : First LED: ");
  Serial.println(aux2Config.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Aux2 : Num LEDs: ");
  Serial.println(aux2Config.numLeds);
}

void PrintUnderglowConfig(UnderglowConfig underglowConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Underglow : Enabled : ");
  Serial.println(underglowConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Underglow : Type : ");
  Serial.println(underglowConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Underglow : Palette : ");
  Serial.println(underglowConfig.palette);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Underglow : Primary Color: ");
  Serial.println(ColorToHexString(underglowConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Underglow : Secondary Color: ");
  Serial.println(ColorToHexString(underglowConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Underglow : First LED: ");
  Serial.println(underglowConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Underglow : Num LEDs: ");
  Serial.println(underglowConfig.numLeds);
}

void PrintThrottleBrakeConfig(ThrottleBrakeConfig tbConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Throttle Brake : Enabled : ");
  Serial.println(tbConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Throttle Brake : Type : ");
  Serial.println(tbConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Throttle Brake : Throttle Color: ");
  Serial.println(ColorToHexString(tbConfig.throttleColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Throttle Brake : Brake Color: ");
  Serial.println(ColorToHexString(tbConfig.brakeColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Throttle Brake : First LED: ");
  Serial.println(tbConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Throttle Brake : Num LEDs: ");
  Serial.println(tbConfig.numLeds);
}

void PrintExhaustConfig(ExhaustConfig exhaustConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Exhaust : Enabled : ");
  Serial.println(exhaustConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Exhaust : Type : ");
  Serial.println(exhaustConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Exhaust : Palette : ");
  Serial.println(exhaustConfig.palette);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Exhaust : First LED: ");
  Serial.println(exhaustConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Exhaust : Num LEDs: ");
  Serial.println(exhaustConfig.numLeds);
}

void PrintEmergencyConfig(EmergencyConfig emergencyConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Emergency : Enabled : ");
  Serial.println(emergencyConfig.enabled);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Emergency : Type : ");
  Serial.println(emergencyConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Emergency : Primary Color: ");
  Serial.println(ColorToHexString(emergencyConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Emergency : Secondary Color: ");
  Serial.println(ColorToHexString(emergencyConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Emergency : Strobe Position: ");
  Serial.println(emergencyConfig.strobePos);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Emergency : First LED: ");
  Serial.println(emergencyConfig.firstLed);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Emergency : Num LEDs: ");
  Serial.println(emergencyConfig.numLeds);
}

void PrintChannelConfig(OutputChannelConfig channelConfig, int channelIndex){
  channelIndex++; // Convert to 1-based index for display
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Pin: ");
  Serial.println(channelConfig.pin);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Type: ");
  Serial.println(int32_t(channelConfig.type));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Order: ");
  Serial.println(ColorOrderToString(channelConfig.colorOrder));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("StripLEDCount: ");
  Serial.println(channelConfig.stripLedCount);

  PrintLeftTurnConfig(channelConfig.rightTurnConfig, channelIndex);
  PrintRightTurnConfig(channelConfig.leftTurnConfig, channelIndex);
  PrintBrakeConfig(channelConfig.brakeConfig, channelIndex);
  PrintTailConfig(channelConfig.tailConfig, channelIndex);
  PrintHeadConfig(channelConfig.headConfig, channelIndex);
  PrintReverseConfig(channelConfig.reverseConfig, channelIndex);
  PrintHazardConfig(channelConfig.hazardConfig, channelIndex);
  PrintRunningConfig(channelConfig.runningConfig, channelIndex);
  PrintAux1Config(channelConfig.aux1Config, channelIndex);
  PrintAux2Config(channelConfig.aux2Config, channelIndex);
  PrintExhaustConfig(channelConfig.exhaustConfig, channelIndex);
  PrintThrottleBrakeConfig(channelConfig.throttleBrakeConfig, channelIndex);
  PrintUnderglowConfig(channelConfig.underglowConfig, channelIndex);
  PrintEmergencyConfig(channelConfig.emergencyConfig, channelIndex);
}

void PrintInputConfig(InputConfig inputConfig){
  Serial.println("Input Config:");
  Serial.print("Type: ");
  Serial.println(inputConfig.type);
  Serial.print("Steer Channel: ");
  Serial.println(inputConfig.steerChannel);
  Serial.print("Steer Inverted: ");
  Serial.println(inputConfig.steerInverted);
  Serial.print("ESC Channel: ");
  Serial.println(inputConfig.escChannel);
  Serial.print("ESC Inverted: ");
  Serial.println(inputConfig.escInverted);
  Serial.print("Enable Channel: ");
  Serial.println(inputConfig.enableChannel);
  Serial.print("Level Channel: ");
  Serial.println(inputConfig.levelChannel);
}

void PrintLevelConfig(LevelConfig levelConfig, int levelIndex){
  levelIndex++; // Convert to 1-based index for display
  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Left Turn: ");
  Serial.println(levelConfig.roles.leftTurn);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Right Turn: ");
  Serial.println(levelConfig.roles.rightTurn);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Brake: ");
  Serial.println(levelConfig.roles.brake);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Tail: ");
  Serial.println(levelConfig.roles.tail);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Head: ");
  Serial.println(levelConfig.roles.head);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Reverse: ");
  Serial.println(levelConfig.roles.reverse);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Hazard: ");
  Serial.println(levelConfig.roles.hazard);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Running: ");
  Serial.println(levelConfig.roles.running);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Aux1: ");
  Serial.println(levelConfig.roles.aux1);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Aux2: ");
  Serial.println(levelConfig.roles.aux2);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Underglow: ");
  Serial.println(levelConfig.roles.underglow);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Throttle Brake Light: ");
  Serial.println(levelConfig.roles.throttleBrake);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Emergency Lights: ");
  Serial.println(levelConfig.roles.emergency);

  Serial.print("[LV");
  Serial.print(levelIndex);
  Serial.print("] Exhaust Flame: ");
  Serial.println(levelConfig.roles.exhaust);
}

void PrintConfig(Config cfg){
  PrintInputConfig(cfg.inputConfig);
  for(int i=0; i<NUM_LEVELS; i++){
    PrintLevelConfig(cfg.levelConfigs[i], i);
  }

  for(int i=0; i<MAX_CHANNELS; i++){
    PrintChannelConfig(cfg.outputConfig.channelConfigs[i], i);
  }
}
