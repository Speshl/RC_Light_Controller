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

void PrintUnderglowConfig(UnderglowConfig underglowConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.println("] Underglow Config:");

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Primary Color: ");
  Serial.println(ColorToHexString(underglowConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Secondary Color: ");
  Serial.println(ColorToHexString(underglowConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Type: ");
  Serial.println(underglowConfig.type);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Palette: ");
  Serial.println(underglowConfig.palette);
}

void PrintThrottleBrakeConfig(ThrottleBrakeConfig tbConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.println("] Throttle Brake Config:");

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Throttle Color: ");
  Serial.println(ColorToHexString(tbConfig.throttleColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Brake Color: ");
  Serial.println(ColorToHexString(tbConfig.brakeColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Type: ");
  Serial.println(tbConfig.type);
}

void PrintExhaustConfig(ExhaustConfig exhaustConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.println("] Exhaust Config:");

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Palette: ");
  Serial.println(exhaustConfig.palette);
}

void PrintEmergencyConfig(EmergencyConfig emergencyConfig, int channelIndex){
  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.println("] Emergency Config:");

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Primary Color: ");
  Serial.println(ColorToHexString(emergencyConfig.primaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Secondary Color: ");
  Serial.println(ColorToHexString(emergencyConfig.secondaryColor));

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] Type: ");
  Serial.println(emergencyConfig.type);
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

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.println("] Roles: ");

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Left Turn: ");
  Serial.println(channelConfig.roles.leftTurn);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Right Turn: ");
  Serial.println(channelConfig.roles.rightTurn);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Brake: ");
  Serial.println(channelConfig.roles.brake);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Tail: ");
  Serial.println(channelConfig.roles.tail);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Head: ");
  Serial.println(channelConfig.roles.head);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Reverse: ");
  Serial.println(channelConfig.roles.reverse);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Hazard: ");
  Serial.println(channelConfig.roles.hazard);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Running: ");
  Serial.println(channelConfig.roles.running);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Aux1: ");
  Serial.println(channelConfig.roles.aux1);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Aux2: ");
  Serial.println(channelConfig.roles.aux2);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Emergency: ");
  Serial.println(channelConfig.roles.emergency);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Throttle Brake: ");
  Serial.println(channelConfig.roles.throttleBrake);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Underglow: ");
  Serial.println(channelConfig.roles.underglow);

  Serial.print("[CH");
  Serial.print(channelIndex);
  Serial.print("] ");
  Serial.print("Exhaust: ");
  Serial.println(channelConfig.roles.exhaust);

  PrintUnderglowConfig(channelConfig.underglowConfig, channelIndex);
  PrintThrottleBrakeConfig(channelConfig.throttleBrakeConfig, channelIndex);
  PrintExhaustConfig(channelConfig.exhaustConfig, channelIndex);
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
