#include "config.h"

const char* ColorOrderToString(EOrder order) {
  switch (order) {
    case RGB: return "RGB";
    case RBG: return "RBG";
    case GRB: return "GRB";
    case GBR: return "GBR";
    case BRG: return "BRG";
    case BGR: return "BGR";
    default: return "RGB";
  }
}

String BoolToString(bool value) {
  return value ? "on" : "off";
}

String ColorToHexString(const CRGB& color) {
  char hex[8];
  snprintf(hex, sizeof(hex), "#%02X%02X%02X", color.r, color.g, color.b);
  return String(hex);
}

const char* FlamePaletteToString(ExhaustPalette palette) {
  switch (palette) {
    case BLUE_EXHAUST_PALETTE: return "blue";
    case GREEN_EXHAUST_PALETTE: return "green";
    case PURPLE_EXHAUST_PALETTE: return "purple";
    case CYAN_EXHAUST_PALETTE: return "cyan";
    case RAINBOW_EXHAUST_PALETTE: return "rainbow";
    default: return "default";
  }
}

const char* UnderGlowTypeToString(UnderGlowType type) {
  switch (type) {
    case UNDERGLOW_BREATHE: return "breathe";
    case UNDERGLOW_PALETTE: return "palette";
    default: return "solid";
  }
}

const char* UnderGlowPaletteToString(Palette palette) {
  switch (palette) {
    case PALETTE_RAINBOW: return "rainbow";
    case PALETTE_CLOUD: return "cloud";
    case PALETTE_LAVA: return "lava";
    case PALETTE_OCEAN: return "ocean";
    case PALETTE_FOREST: return "forest";
    case PALETTE_PARTY: return "party";
    case PALETTE_HEAT: return "heat";
    default: return "rainbow";
  }
}

const char* ThrottleBrakeTypeToString(ThrottleBrakeType type) {
  switch (type) {
    case TB_TOP: return "top";
    case TB_MID: return "mid";
    default: return "bottom";
  }
}

JsonDocument ConfigToJson(Config *cfg){
  JsonDocument jsonCfg;
  jsonCfg["input_config"] = InputConfigToJson(cfg);
  JsonArray levelCfgs = jsonCfg["level_configs"].to<JsonArray>();
  JsonArray outCfgs = jsonCfg["out_configs"].to<JsonArray>();

  for(int i=0; i<NUM_LEVELS; i++){
    levelCfgs.add(LevelConfigToJson(cfg, i));
  }

  for(int i=0; i<MAX_CHANNELS; i++){
    outCfgs.add(OutConfigToJson(cfg, i));
  }
  
  return jsonCfg;
}

JsonDocument InputConfigToJson(Config *cfg){
  JsonDocument inputCfg;
  inputCfg["signal_type"] = cfg->inputConfig.type == SBUS ? "SBUS" : "CRSF";
  inputCfg["steer_channel"] = cfg->inputConfig.steerChannel;
  inputCfg["invert_steer"] =  BoolToString(cfg->inputConfig.steerInverted);
  inputCfg["esc_channel"] = cfg->inputConfig.escChannel;
  inputCfg["invert_esc"] = BoolToString(cfg->inputConfig.escInverted);
  inputCfg["trigger_channel"] = cfg->inputConfig.enableChannel;
  inputCfg["level_channel"] = cfg->inputConfig.levelChannel;
  return inputCfg;
}

JsonDocument LevelConfigToJson(Config *cfg, int levelNum){
  JsonDocument levelCfg;
  levelCfg["level_num"] = levelNum+1;
  levelCfg["level_leftTurn"] = BoolToString(cfg->levelConfigs[levelNum].roles.leftTurn);
  levelCfg["level_rightTurn"] = BoolToString(cfg->levelConfigs[levelNum].roles.rightTurn);
  levelCfg["level_brake"] = BoolToString(cfg->levelConfigs[levelNum].roles.brake);
  levelCfg["level_tail"] = BoolToString(cfg->levelConfigs[levelNum].roles.tail);
  levelCfg["level_head"] = BoolToString(cfg->levelConfigs[levelNum].roles.head);
  levelCfg["level_reverse"] = BoolToString(cfg->levelConfigs[levelNum].roles.reverse);
  levelCfg["level_hazard"] = BoolToString(cfg->levelConfigs[levelNum].roles.hazard);
  levelCfg["level_running"] = BoolToString(cfg->levelConfigs[levelNum].roles.running);
  levelCfg["level_aux1"] = BoolToString(cfg->levelConfigs[levelNum].roles.aux1);
  levelCfg["level_aux2"] = BoolToString(cfg->levelConfigs[levelNum].roles.aux2);
  levelCfg["level_underglow"] = BoolToString(cfg->levelConfigs[levelNum].roles.underglow);
  levelCfg["level_throttle_light"] = BoolToString(cfg->levelConfigs[levelNum].roles.throttleBrake);
  levelCfg["level_exhaust"] = BoolToString(cfg->levelConfigs[levelNum].roles.exhaust);
  levelCfg["level_emergency"] = BoolToString(cfg->levelConfigs[levelNum].roles.emergency);
  return levelCfg;
}

// JsonDocument LeftTurnConfigToJson(Config *cfg, int outNum){
//   JsonDocument ltCfg;
//   ltCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].leftTurnConfig.enabled);
//   ltCfg["type"] = "blink"; // Only one type for now
//   ltCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].leftTurnConfig.primaryColor);
//   ltCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].leftTurnConfig.secondaryColor);
//   ltCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].leftTurnConfig.firstLed;
//   ltCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].leftTurnConfig.numLeds;
//   return ltCfg;
// }

// JsonDocument RightTurnConfigToJson(Config *cfg, int outNum){
//   JsonDocument rtCfg;
//   rtCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].rightTurnConfig.enabled);
//   rtCfg["type"] = "blink"; // Only one type for now
//   rtCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].rightTurnConfig.primaryColor);
//   rtCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].rightTurnConfig.secondaryColor);
//   rtCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].rightTurnConfig.firstLed;
//   rtCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].rightTurnConfig.numLeds;
//   return rtCfg;
// }

// JsonDocument BrakeConfigToJson(Config *cfg, int outNum){
//   JsonDocument brakeCfg;
//   brakeCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].brakeConfig.enabled);
//   brakeCfg["type"] = "solid";
//   brakeCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].brakeConfig.primaryColor);
//   brakeCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].brakeConfig.secondaryColor);
//   brakeCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].brakeConfig.firstLed;
//   brakeCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].brakeConfig.numLeds;
//   return brakeCfg;
// }

// JsonDocument TailConfigToJson(Config *cfg, int outNum){
//   JsonDocument tailCfg;
//   tailCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].tailConfig.enabled);
//   tailCfg["type"] = "solid";
//   tailCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].tailConfig.primaryColor);
//   tailCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].tailConfig.secondaryColor);
//   tailCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].tailConfig.firstLed;
//   tailCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].tailConfig.numLeds;
//   return tailCfg;
// }

// JsonDocument HeadConfigToJson(Config *cfg, int outNum){
//   JsonDocument headCfg;
//   headCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].headConfig.enabled);
//   headCfg["type"] = "solid";
//   headCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].headConfig.primaryColor);
//   headCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].headConfig.secondaryColor);
//   headCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].headConfig.firstLed;
//   headCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].headConfig.numLeds;
//   return headCfg;
// }

// JsonDocument ReverseConfigToJson(Config *cfg, int outNum){
//   JsonDocument revCfg;
//   revCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].reverseConfig.enabled);
//   revCfg["type"] = "solid";
//   revCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].reverseConfig.primaryColor);
//   revCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].reverseConfig.secondaryColor);
//   revCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].reverseConfig.firstLed;
//   revCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].reverseConfig.numLeds;
//   return revCfg;
// }

// JsonDocument HazardConfigToJson(Config *cfg, int outNum){
//   JsonDocument hazCfg;
//   hazCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].hazardConfig.enabled);
//   hazCfg["type"] = "blink"; // Only one type for now
//   hazCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].hazardConfig.primaryColor);
//   hazCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].hazardConfig.secondaryColor);
//   hazCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].hazardConfig.firstLed;
//   hazCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].hazardConfig.numLeds;
//   return hazCfg;
// }

// JsonDocument RunningConfigToJson(Config *cfg, int outNum){
//   JsonDocument runCfg;
//   runCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].runningConfig.enabled);
//   runCfg["type"] = "solid";
//   runCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].runningConfig.primaryColor);
//   runCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].runningConfig.secondaryColor);
//   runCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].runningConfig.firstLed;
//   runCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].runningConfig.numLeds;
//   return runCfg;
// }

// JsonDocument Aux1ConfigToJson(Config *cfg, int outNum){
//   JsonDocument aux1Cfg;
//   aux1Cfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].aux1Config.enabled);
//   aux1Cfg["type"] = "solid";
//   aux1Cfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].aux1Config.primaryColor);
//   aux1Cfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].aux1Config.secondaryColor);
//   aux1Cfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].aux1Config.firstLed;
//   aux1Cfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].aux1Config.numLeds;
//   return aux1Cfg;
// }

// JsonDocument Aux2ConfigToJson(Config *cfg, int outNum){
//   JsonDocument aux2Cfg;
//   aux2Cfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].aux2Config.enabled);
//   aux2Cfg["type"] = "solid";
//   aux2Cfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].aux2Config.primaryColor);
//   aux2Cfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].aux2Config.secondaryColor);
//   aux2Cfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].aux2Config.firstLed;
//   aux2Cfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].aux2Config.numLeds;
//   return aux2Cfg;
// }

JsonDocument ExhaustConfigToJson(Config *cfg, int outNum){
  JsonDocument exhaustCfg;
  exhaustCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].exhaustConfig.enabled);
  exhaustCfg["type"] = "flame"; // Only one type for now
  exhaustCfg["palette"] = FlamePaletteToString(cfg->outputConfig.channelConfigs[outNum].exhaustConfig.palette);
  exhaustCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].exhaustConfig.firstLed;
  exhaustCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].exhaustConfig.numLeds;
  return exhaustCfg;
}

JsonDocument ThrottleBrakeConfigToJson(Config *cfg, int outNum){
  JsonDocument tbCfg;
  tbCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].throttleBrakeConfig.enabled);
  tbCfg["type"] = ThrottleBrakeTypeToString(cfg->outputConfig.channelConfigs[outNum].throttleBrakeConfig.type);
  tbCfg["throttle_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].throttleBrakeConfig.throttleColor);
  tbCfg["brake_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].throttleBrakeConfig.brakeColor);
  tbCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].throttleBrakeConfig.firstLed;
  tbCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].throttleBrakeConfig.numLeds;
  return tbCfg;
}

JsonDocument UnderglowConfigToJson(Config *cfg, int outNum){
  JsonDocument ugCfg;
  ugCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].underglowConfig.enabled);
  ugCfg["type"] = UnderGlowTypeToString(cfg->outputConfig.channelConfigs[outNum].underglowConfig.type);
  ugCfg["palette"] = UnderGlowPaletteToString(cfg->outputConfig.channelConfigs[outNum].underglowConfig.palette);
  ugCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].underglowConfig.primaryColor);
  ugCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].underglowConfig.secondaryColor);
  ugCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].underglowConfig.firstLed;
  ugCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].underglowConfig.numLeds;
  return ugCfg;
}

JsonDocument EmergencyConfigToJson(Config *cfg, int outNum){
  JsonDocument emCfg;
  emCfg["enabled"] = BoolToString(cfg->outputConfig.channelConfigs[outNum].emergencyConfig.enabled);
  emCfg["type"] = cfg->outputConfig.channelConfigs[outNum].emergencyConfig.type == EMERGENCY_WRAP ? "wrap" : "solid";
  emCfg["primary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].emergencyConfig.primaryColor);
  emCfg["secondary_color"] = ColorToHexString(cfg->outputConfig.channelConfigs[outNum].emergencyConfig.secondaryColor);
  emCfg["strobe_pos"] = cfg->outputConfig.channelConfigs[outNum].emergencyConfig.strobePos;
  emCfg["first_led"] = cfg->outputConfig.channelConfigs[outNum].emergencyConfig.firstLed;
  emCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].emergencyConfig.numLeds;
  return emCfg;
}

JsonDocument OutConfigToJson(Config *cfg, int outNum){
  JsonDocument outCfg;

  outCfg["idx"] = outNum+1;
  outCfg["type"] = cfg->outputConfig.channelConfigs[outNum].type == SINGLE_LED ? "single" : "strip";
  outCfg["order"] = String(ColorOrderToString(cfg->outputConfig.channelConfigs[outNum].colorOrder));
  outCfg["num_leds"] = cfg->outputConfig.channelConfigs[outNum].stripLedCount;

  // outCfg["left_turn"] = LeftTurnConfigToJson(cfg, outNum);
  // outCfg["right_turn"] = RightTurnConfigToJson(cfg, outNum);
  // outCfg["brake"] = BrakeConfigToJson(cfg, outNum);
  // outCfg["tail"] = TailConfigToJson(cfg, outNum);
  // outCfg["head"] = HeadConfigToJson(cfg, outNum);
  // outCfg["reverse"] = ReverseConfigToJson(cfg, outNum);
  // outCfg["hazard"] = HazardConfigToJson(cfg, outNum);
  // outCfg["running"] = RunningConfigToJson(cfg, outNum);
  // outCfg["aux1"] = Aux1ConfigToJson(cfg, outNum);
  // outCfg["aux2"] = Aux2ConfigToJson(cfg, outNum);
  outCfg["exhaust"] = ExhaustConfigToJson(cfg, outNum);
  outCfg["throttle_brake"] = ThrottleBrakeConfigToJson(cfg, outNum);
  outCfg["underglow"] = UnderglowConfigToJson(cfg, outNum);
  outCfg["emergency"] = EmergencyConfigToJson(cfg, outNum);
  return outCfg;
}