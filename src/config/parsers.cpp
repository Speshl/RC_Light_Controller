#include "config.h"

bool GetBoolFromString(const std::string& value) {
  std::string lowercaseValue = value;
  std::transform(lowercaseValue.begin(), lowercaseValue.end(), lowercaseValue.begin(), ::tolower);
  
  if (lowercaseValue == "on" || lowercaseValue == "true" || lowercaseValue == "1") {
    return true;
  } else {
    return false; //default value
  }
}

CRGB GetColorFromHexString(const String& hexString) {
  unsigned long rgb = strtoul(hexString.substring(1).c_str(), NULL, 16);  // Skip the first character (#)
  uint8_t r = rgb >> 16;
  uint8_t g = rgb >> 8 & 0xFF;
  uint8_t b = rgb & 0xFF;
  return CRGB(r, g, b);
}

TurnSignalType GetTurnSignalTypeFromString(const std::string& value) {
  std::string lowercaseValue = value;
  std::transform(lowercaseValue.begin(), lowercaseValue.end(), lowercaseValue.begin(), ::tolower);
  
  if (lowercaseValue == "blink") {
    return TurnSignalType_BLINK;
  } else {
    return TurnSignalType_BLINK; //default value
  }
}

UnderGlowType GetUnderGlowTypeFromString(const std::string& value) {
  std::string lowercaseValue = value;
  std::transform(lowercaseValue.begin(), lowercaseValue.end(), lowercaseValue.begin(), ::tolower);
  
  if (lowercaseValue == "breathe") {
    return UNDERGLOW_BREATHE;
  } else if (lowercaseValue == "palette") {
    return UNDERGLOW_PALETTE;
  } else {
    return UNDERGLOW_SOLID; //default value
  }
}

ThrottleBrakeType GetThrottleBrakeTypeFromString(const std::string& value) {
  std::string lowercaseValue = value;
  std::transform(lowercaseValue.begin(), lowercaseValue.end(), lowercaseValue.begin(), ::tolower);
  
  if (lowercaseValue == "top") {
    return TB_TOP;
  } else if (lowercaseValue == "mid") {
    return TB_MID;
  } else {
    return TB_BOTTOM; //default value
  }
}

EmergencyType GetEmergencyTypeFromString(const std::string& value) {
  std::string lowercaseValue = value;
  std::transform(lowercaseValue.begin(), lowercaseValue.end(), lowercaseValue.begin(), ::tolower);
  
  if (lowercaseValue == "wrap") {
    return EMERGENCY_WRAP;
  } else {
    return EMERGENCY_SOLID; //default value
  }
}

ExhaustPalette GetExhaustPaletteFromString(const std::string& value) {
  std::string lowercaseValue = value;
  std::transform(lowercaseValue.begin(), lowercaseValue.end(), lowercaseValue.begin(), ::tolower);
  
  if (lowercaseValue == "blue") {
    return BLUE_EXHAUST_PALETTE;
  } else if (lowercaseValue == "green") {
    return GREEN_EXHAUST_PALETTE;
  } else if (lowercaseValue == "purple") {
    return PURPLE_EXHAUST_PALETTE;
  } else if (lowercaseValue == "cyan") {
    return CYAN_EXHAUST_PALETTE;
  } else if (lowercaseValue == "rainbow") {
    return RAINBOW_EXHAUST_PALETTE;
  } else {
    return DEFAULT_EXHAUST_PALETTE; //default value
  }
}

Palette GetPaletteFromString(const std::string& value) {
  std::string lowercaseValue = value;
  std::transform(lowercaseValue.begin(), lowercaseValue.end(), lowercaseValue.begin(), ::tolower);
  
  if (lowercaseValue == "cloud") {
    return PALETTE_CLOUD;
  } else if (lowercaseValue == "lava") {
    return PALETTE_LAVA;
  } else if (lowercaseValue == "ocean") {
    return PALETTE_OCEAN;
  } else if (lowercaseValue == "forest") {
    return PALETTE_FOREST;
  } else if (lowercaseValue == "party") {
    return PALETTE_PARTY;
  } else if (lowercaseValue == "heat") {
    return PALETTE_HEAT;
  } else {
    return PALETTE_RAINBOW; //default value
  }
}

EOrder GetColorOrderFromString(const std::string& value) {
  std::string lowercaseValue = value;
  std::transform(lowercaseValue.begin(), lowercaseValue.end(), lowercaseValue.begin(), ::tolower);
  
  if (lowercaseValue == "rgb") {
    return RGB;
  } else if (lowercaseValue == "grb") {
    return GRB;
  } else if (lowercaseValue == "brg") {
    return BRG;
  } else if (lowercaseValue == "rbg") {
    return RBG;
  } else if (lowercaseValue == "bgr") {
    return BGR;
  } else {
    return GBR; //default value
  }
}


Config ParseConfig(JsonDocument doc){
  Config cfg = GetBaseConfig();

  parseInputConfig(&cfg, doc["input_config"]);

  JsonArray levelCfgs = doc["level_configs"];
  //Serial.println("Parsing " + String(levelCfgs.size()) + " level configs");
  for(int i=0; i<levelCfgs.size(); i++){
    parseLevelConfig(&cfg, levelCfgs[i]);
  }

  JsonArray outCfgs = doc["out_configs"];
  //Serial.println("Parsing " + String(outCfgs.size()) + " out configs");
  for(int i=0; i<outCfgs.size(); i++){
    //Serial.println("Parsing out config " + String(i));
    parseOutConfig(&cfg, outCfgs[i], false);
  }

  return cfg;
}

void parseInputConfig(Config *cfg, JsonVariant doc){
  cfg->inputConfig.type = doc["signal_type"] == "SBUS" ? SBUS : CRSF;

  int steerChannel = doc["steer_channel"];
  if(steerChannel < 1 || steerChannel > 8){
      cfg->inputConfig.steerChannel = STEER_CHANNEL;
  }else{
      cfg->inputConfig.steerChannel = steerChannel;
  }

  cfg->inputConfig.steerInverted = GetBoolFromString(doc["invert_steer"]);

  int escChannel = doc["esc_channel"];
  if(escChannel < 1 || escChannel > 8){
      cfg->inputConfig.escChannel = ESC_CHANNEL;
  }else{
      cfg->inputConfig.escChannel = escChannel;
  }

  cfg->inputConfig.escInverted = GetBoolFromString(doc["invert_esc"]);

  int triggerChannel = doc["trigger_channel"];
  if(triggerChannel < 10 || triggerChannel > 16){
      cfg->inputConfig.enableChannel = SYSTEM_ENABLE_CHANNEL;
  }else{
      cfg->inputConfig.enableChannel = triggerChannel;
  }

  int levelChannel = doc["level_channel"];
  if(levelChannel < 10 || levelChannel > 16){
      cfg->inputConfig.levelChannel = LIGHT_LEVEL_CHANNEL;
  }else{
      cfg->inputConfig.levelChannel = levelChannel;
  }
}


void parseLevelConfig(Config *cfg, JsonVariant doc){
  int i = doc["level_num"];
  if(i < 1 || i > NUM_LEVELS){
      return;
  }

  i--; // 0 based index
  
  cfg->levelConfigs[i].roles.leftTurn = GetBoolFromString(doc["level_leftTurn"]);
  cfg->levelConfigs[i].roles.rightTurn = GetBoolFromString(doc["level_rightTurn"]);
  cfg->levelConfigs[i].roles.brake = GetBoolFromString(doc["level_brake"]);
  cfg->levelConfigs[i].roles.tail = GetBoolFromString(doc["level_tail"]);
  cfg->levelConfigs[i].roles.head = GetBoolFromString(doc["level_head"]);
  cfg->levelConfigs[i].roles.reverse = GetBoolFromString(doc["level_reverse"]);
  cfg->levelConfigs[i].roles.hazard = GetBoolFromString(doc["level_hazard"]);
  cfg->levelConfigs[i].roles.running = GetBoolFromString(doc["level_running"]);
  cfg->levelConfigs[i].roles.aux1 = GetBoolFromString(doc["level_aux1"]);
  cfg->levelConfigs[i].roles.aux2 = GetBoolFromString(doc["level_aux2"]);
  cfg->levelConfigs[i].roles.underglow = GetBoolFromString(doc["level_underglow"]);
  cfg->levelConfigs[i].roles.throttleBrake = GetBoolFromString(doc["level_throttle_light"]);
  cfg->levelConfigs[i].roles.exhaust = GetBoolFromString(doc["level_exhaust"]);
  cfg->levelConfigs[i].roles.emergency = GetBoolFromString(doc["level_emergency"]);
  return;
}

void parseLeftTurnConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].leftTurnConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].leftTurnConfig.type = GetTurnSignalTypeFromString(doc["turn_type"]);
  cfg->outputConfig.channelConfigs[i].leftTurnConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].leftTurnConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].leftTurnConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].leftTurnConfig.numLeds = doc["num_leds"];
}

void parseRightTurnConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].rightTurnConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].rightTurnConfig.type = TurnSignalType_BLINK; //fixed for now
  cfg->outputConfig.channelConfigs[i].rightTurnConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].rightTurnConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].rightTurnConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].rightTurnConfig.numLeds = doc["num_leds"];
}

void parseBrakeConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].brakeConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].brakeConfig.type = BRAKE_SOLID; //fixed for now
  cfg->outputConfig.channelConfigs[i].brakeConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].brakeConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].brakeConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].brakeConfig.numLeds = doc["num_leds"];
}

void parseTailConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].tailConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].tailConfig.type = TAIL_SOLID;
  cfg->outputConfig.channelConfigs[i].tailConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].tailConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].tailConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].tailConfig.numLeds = doc["num_leds"];
}

void parseHeadConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].headConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].headConfig.type = HEAD_SOLID;
  cfg->outputConfig.channelConfigs[i].headConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].headConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].headConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].headConfig.numLeds = doc["num_leds"];
}

void parseReverseConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].reverseConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].reverseConfig.type = REVERSE_SOLID;
  cfg->outputConfig.channelConfigs[i].reverseConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].reverseConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].reverseConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].reverseConfig.numLeds = doc["num_leds"];
}

void parseHazardConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].hazardConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].hazardConfig.type = HAZARD_FLASH; //fixed for now
  cfg->outputConfig.channelConfigs[i].hazardConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].hazardConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].hazardConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].hazardConfig.numLeds = doc["num_leds"];
}

void parseRunningConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].runningConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].runningConfig.type = RUNNING_SOLID;
  cfg->outputConfig.channelConfigs[i].runningConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].runningConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].runningConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].runningConfig.numLeds = doc["num_leds"];
}

void parseAux1Config(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].aux1Config.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].aux1Config.type = AUX_SOLID;
  cfg->outputConfig.channelConfigs[i].aux1Config.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].aux1Config.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].aux1Config.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].aux1Config.numLeds = doc["num_leds"];
}

void parseAux2Config(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].aux2Config.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].aux2Config.type = AUX_SOLID;
  cfg->outputConfig.channelConfigs[i].aux2Config.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].aux2Config.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].aux2Config.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].aux2Config.numLeds = doc["num_leds"];
}

void parseExhaustConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }
  cfg->outputConfig.channelConfigs[i].exhaustConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].exhaustConfig.type = EXHAUST_FLAME; //fixed for now
  cfg->outputConfig.channelConfigs[i].exhaustConfig.palette = GetExhaustPaletteFromString(doc["palette"]);
  cfg->outputConfig.channelConfigs[i].exhaustConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].exhaustConfig.numLeds = doc["num_leds"];
}

void parseThrottleBrakeConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].throttleBrakeConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].throttleBrakeConfig.type = GetThrottleBrakeTypeFromString(doc["type"]);
  cfg->outputConfig.channelConfigs[i].throttleBrakeConfig.throttleColor = GetColorFromHexString(doc["throttle_color"]);
  cfg->outputConfig.channelConfigs[i].throttleBrakeConfig.brakeColor = GetColorFromHexString(doc["brake_color"]);
  cfg->outputConfig.channelConfigs[i].throttleBrakeConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].throttleBrakeConfig.numLeds = doc["num_leds"];
}

void parseUnderglowConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].underglowConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].underglowConfig.type = GetUnderGlowTypeFromString(doc["type"]);
  cfg->outputConfig.channelConfigs[i].underglowConfig.palette = GetPaletteFromString(doc["palette"]);
  cfg->outputConfig.channelConfigs[i].underglowConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].underglowConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].underglowConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].underglowConfig.numLeds = doc["num_leds"];
}

void parseEmergencyConfig(Config *cfg, JsonVariant doc, int i){
  if (i < 0 || i >= MAX_CHANNELS) {
    return;
  }

  cfg->outputConfig.channelConfigs[i].emergencyConfig.enabled = GetBoolFromString(doc["enabled"]);
  cfg->outputConfig.channelConfigs[i].emergencyConfig.type = GetEmergencyTypeFromString(doc["type"]);
  cfg->outputConfig.channelConfigs[i].emergencyConfig.primaryColor = GetColorFromHexString(doc["primary_color"]);
  cfg->outputConfig.channelConfigs[i].emergencyConfig.secondaryColor = GetColorFromHexString(doc["secondary_color"]);
  cfg->outputConfig.channelConfigs[i].emergencyConfig.strobePos = doc["strobe_pos"];
  cfg->outputConfig.channelConfigs[i].emergencyConfig.firstLed = doc["first_led"];
  cfg->outputConfig.channelConfigs[i].emergencyConfig.numLeds = doc["num_leds"];
}

void parseOutConfig(Config *cfg, JsonVariant doc, bool web){
  int i = doc["idx"];
  if (i < 1 || i > MAX_CHANNELS) {
      return;
  }
  
  i--; // 0 based index

  //Serial.println("Parsing out config for channel " + String(i+1));
      
  cfg->outputConfig.channelConfigs[i].type = doc["type"] == "single" ? SINGLE_LED : RGB_LED;
  cfg->outputConfig.channelConfigs[i].colorOrder = GetColorOrderFromString(doc["order"]);
  
  int numLeds = doc["num_leds"];
  if(numLeds < 0 || numLeds >= NUM_STRIP_LEDS){
    numLeds = NUM_STRIP_LEDS;
  }
  cfg->outputConfig.channelConfigs[i].stripLedCount = numLeds;
  

  if(web){
    // parseUnderglowConfig(cfg, doc, i);
    // parseThrottleBrakeConfig(cfg, doc, i);
    // parseExhaustConfig(cfg, doc, i);
    // parseEmergencyConfig(cfg, doc, i);
  }else{
    parseLeftTurnConfig(cfg, doc["left_turn"], i);
    parseRightTurnConfig(cfg, doc["right_turn"], i);
    parseBrakeConfig(cfg, doc["brake"], i);
    parseTailConfig(cfg, doc["tail"], i);
    parseHeadConfig(cfg, doc["head"], i);
    parseReverseConfig(cfg, doc["reverse"], i);
    parseHazardConfig(cfg, doc["hazard"], i);
    parseRunningConfig(cfg, doc["running"], i);
    parseAux1Config(cfg, doc["aux1"], i);
    parseAux2Config(cfg, doc["aux2"], i);
    parseExhaustConfig(cfg, doc["exhaust"], i);
    parseThrottleBrakeConfig(cfg, doc["throttle_brake"], i);
    parseUnderglowConfig(cfg, doc["underglow"], i);
    parseEmergencyConfig(cfg, doc["emergency"], i);
  }

  return;
}