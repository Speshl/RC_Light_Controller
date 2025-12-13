#include <Arduino.h>
#include <SPIFFS.h>
#include <CrsfSerial.h>
#include "config/config.h"
#include "input/input.h"
// #include "web/web.h"
#include "output/output.h"
#include "animation/animation.h"

unsigned long  lastMillis;

State state;

bool lightsPaused = false;
bool recentlyNegative = false;
bool lastZero = false;
bool inReverse = false;

void taskSetup();
void taskLoop();
void SetupInitialStartState(State *state);
void ApplyInputToState(State *state, InputValues input);
bool UpdatePauseState(bool currentPauseState);
void PrintState(State *state);
void ApplyDemoInput(State *state);
void SetInitialInput(State *state);
Config LoadConfig();

void mainTask(void *pvParameters) {
    taskSetup();
    for (;;) {
        taskLoop();
        // yield to other tasks
        vTaskDelay(1);
    }
}

void setup() {
    Serial.begin(460800);
    Serial.println("starting up ...");

    // create our own task with big stack
    xTaskCreatePinnedToCore(
        mainTask,
        "mainTask",
        32768 ,          // stack size in words (~128 KB)
        nullptr,
        1,
        nullptr,
#if CONFIG_FREERTOS_UNICORE
        0
#else
        APP_CPU_NUM
#endif
    );
}

void loop() {
    vTaskDelay(1000 / portTICK_PERIOD_MS);
}

void taskSetup(){
    randomSeed(analogRead(0));

    Serial.begin(460800);
    // while(!Serial){
    //   ;
    // }
    Serial.println("starting up ...");

    // setup initial start state
    SetupInitialStartState(&state);
    // setup RC input (CRSF/SBUS)
    SetupInput(&state.config);
    // setup wifi/web server
    //SetupWifi(state.config);
    // setup led outputs
    SetupOutput(state.config);

    SetInitialInput(&state);

    Serial.println("start up complete");
}

void taskLoop(){
    lightsPaused = UpdatePauseState(lightsPaused);

    if (!lightsPaused){
        // check for new RC input
        InputValues newInput = GetLatestInput();

        // sync new input to state
        ApplyInputToState(&state, newInput);

        // calculate shared animation states
        CalculateAnimations(&state);

        // apply state to outputs
        ShowState(&state);
    }

    // check for new wifi input
    //ProcessWifi(); // this will cause device to reset if config is updated
}

bool checkReverse(int escValue){
    if (inReverse && escValue > INPUT_MID){ // if in reverse and start going forward (deadzone has already been applied to esvValue)
        inReverse = false;
    }

    if (!inReverse){ // if not in reverse, maybe we should be?
        if (escValue > INPUT_MID){ // nope, going forward
            recentlyNegative = false;
            lastZero = false;
        }else if (escValue < INPUT_MID){ // maybe, but could just be breaks
            if (recentlyNegative && lastZero){ // really was reverse
                inReverse = true;
                return inReverse;
            }
            recentlyNegative = true;
            lastZero = false;
        }else{ // just idle
            lastZero = true;
        }
    }
    return inReverse;
}

bool UpdatePauseState(bool currentPauseState){
    if (currentPauseState){
        return currentPauseState;
    }

    // if (IsActiveWebClient()){
    //     Serial.println("Web Client Active, Pausing Lights");
    //     return true;
    // }
    return currentPauseState;
}

void SetupInitialStartState(State *state){
    Serial.println("Setting up initial state...");
    state->config = LoadConfig();
    PrintConfig(state->config);
    
    // if (state->config.sysConfig.forcedShutdown){
    //     Serial.println("Forced Shutdown Detected, Pausing Lights");
    //     lightsPaused = true;
    //     state->config.sysConfig.forcedShutdown = false;
    //     SaveConfigToFile(&state->config, CONFIG_FILE_PATH);
    // }
    return;
}

int DetermineLevelFromInput(int levelInput){
    if (levelInput < INPUT_MID - LEVEL_THRESHOLD){
        return 0;
    }else if (levelInput > INPUT_MID + LEVEL_THRESHOLD){
        Serial.println("Level 2 Selected");
        return 2;
    }else{
        return 1;
    }
}

void ApplyInputToState(State *state, InputValues input){
    unsigned long currentTime = millis();
    if (ENABLE_DEMO_MODE && (currentTime - input.lastUpdate) > TIME_TIL_DEMO){
        state->inputState.hazards = false;
        ApplyDemoInput(state);
        input = state->demoState.inputValues;
    }else{
        bool updateFound = false;
        // check if different from current state
        if (input.steer != state->inputValues.steer){
            updateFound = true;
        }
        else if (input.esc != state->inputValues.esc){
            updateFound = true;
        }else if (input.level != state->inputValues.level){
            updateFound = true;
        }else if (input.enabled != state->inputValues.enabled){
            updateFound = true;
        }

        if (!updateFound){
            if (currentTime - state->inputValues.lastUpdate > TIME_TIL_FLASH){
                state->inputState.hazards = true;
            }
            return;
        }

        // PrintInput(input);
        state->inputValues.lastUpdate = input.lastUpdate;
        state->inputState.hazards = false;
    }

    state->inputValues.steer = input.steer;
    state->inputValues.esc = input.esc;
    state->inputValues.level = input.level;
    state->inputValues.enabled = input.enabled;

    state->inputState.enabled = input.enabled > INPUT_MID + LEVEL_THRESHOLD;
    state->inputState.level = DetermineLevelFromInput(input.level);
    state->inputState.leftTurn = input.steer < INPUT_MID - TURN_THRESHOLD;
    state->inputState.rightTurn = input.steer > INPUT_MID + TURN_THRESHOLD;
    state->inputState.reverse = checkReverse(input.esc);
    state->inputState.brakes = (input.esc < INPUT_MID - INPUT_THRESHOLD) && !state->inputState.reverse;

    // PrintState(state);
    return;
}

Config LoadConfig(){
    Serial.println("Loading config from file...");
    if (!SPIFFS.begin(true)) {
        Serial.println("an error has occurred while mounting SPIFFS");
        return GetBaseConfig();
    }

    File file;
    if (SPIFFS.exists(FORCE_FILE_PATH) && ENABLE_FORCE_CONFIG){
        Serial.println("Config file forced");
        file = SPIFFS.open(FORCE_FILE_PATH, "r");
        if (!file) {
            Serial.println("Failed to open config file");
            return GetBaseConfig();
        }
    }else{
        if (!SPIFFS.exists(CONFIG_FILE_PATH)) {
            Serial.println("Config file not found, creating from defaults");
            file = SPIFFS.open(DEFAULT_CONFIG_FILE_PATH, "r");
            if (!file) {
                Serial.println("Failed to open default config file");
                return GetBaseConfig();
            }
        }else{
            Serial.println("Config file found");
            file = SPIFFS.open(CONFIG_FILE_PATH, "r");
            if (!file) {
                Serial.println("Failed to open config file");
                return GetBaseConfig();
            }
        }
    }

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, file);
    if (error) {
        Serial.println("Failed to parse config file");
        file.close();
        return GetBaseConfig(); // Return default config or handle error as needed
    }
    file.close();

    return ParseConfig(doc);
}

void SetInitialInput(State *state){
    state->inputValues.steer = INPUT_MID;
    state->inputValues.esc = INPUT_MID;
    state->inputValues.level = 0;
    state->inputValues.enabled = INPUT_HIGH;
    state->inputValues.lastUpdate = millis();

    state->demoState.inputValues.steer = INPUT_MID;
    state->demoState.inputValues.esc = INPUT_MID;
    state->demoState.inputValues.level = 0;
    state->demoState.inputValues.enabled = INPUT_HIGH;
    state->demoState.inputValues.lastUpdate = millis();
    return;
}

void PrintState(State *state){
    Serial.println("State: ");
    Serial.print("Enabled: ");
    Serial.println(state->inputState.enabled);
    Serial.print("Level: ");
    Serial.println(state->inputState.level);
    Serial.print("Left Turn: ");
    Serial.println(state->inputState.leftTurn);
    Serial.print("Right Turn: ");
    Serial.println(state->inputState.rightTurn);
    Serial.print("Hazards: ");
    Serial.println(state->inputState.hazards);
    Serial.print("Brakes: ");
    Serial.println(state->inputState.brakes);
    Serial.print("Reverse: ");
    Serial.println(state->inputState.reverse);
    return;
}

void ApplyDemoInput(State *state){
    switch (state->demoState.step){
        case 0:
            state->demoState.inputValues.enabled = 1000;
            state->demoState.inputValues.level = 0;
            state->demoState.inputValues.steer = INPUT_MID;
            state->demoState.inputValues.esc = INPUT_MID;
            state->demoState.step++;
            break;

        case 1:
            Serial.print("level: ");
            Serial.println(state->demoState.inputValues.level);
        case 6:
        case 11:
            state->demoState.inputValues.steer+=5;
            if (state->demoState.inputValues.steer >= INPUT_HIGH){
                state->demoState.inputValues.steer = INPUT_HIGH;
                state->demoState.step++;
            }
            break;
        case 2:
        case 7:
        case 12:
            state->demoState.inputValues.steer-=5;
            if (state->demoState.inputValues.steer <= INPUT_LOW){
                state->demoState.inputValues.steer = INPUT_LOW;
                state->demoState.step++;
            }
            break;
        case 3:
        case 8:
        case 13:
            state->demoState.inputValues.esc+=5;
            if (state->demoState.inputValues.esc >= INPUT_HIGH){
                state->demoState.inputValues.esc = INPUT_HIGH;
                state->demoState.step++;
            }
            break;
        case 4:
        case 9:
        case 14:
            state->demoState.inputValues.esc-=5;
            if (state->demoState.inputValues.esc <= INPUT_LOW){
                state->demoState.inputValues.esc = INPUT_LOW;
                state->demoState.step++;
            }
            break;
        case 5:
        case 10:
        case 15:
            state->demoState.inputValues.esc += 5;
            if (state->demoState.inputValues.esc >= INPUT_MID){
                state->demoState.inputValues.esc = INPUT_MID;
                state->demoState.inputValues.steer = INPUT_MID;

                if(state->demoState.step == 15){
                    state->demoState.step = 0;
                    if(DetermineLevelFromInput(state->demoState.inputValues.level) >= 2){ //reset levels
                        state->demoState.inputValues.level = 0;
                        Serial.println("Demo complete");
                    }else{
                        state->demoState.inputValues.level += INPUT_MID;
                        Serial.println("Level Complete");
                    }
                }
                state->demoState.step++;
            }
            break;
    }
}
