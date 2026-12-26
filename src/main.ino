#include <TFT_eSPI.h>
#include "Utils/TimeManager.h"
#include "Utils/SaveManager.h"
#include "Utils/NetworkManager.h" 
#include "Hardware/VibrationSensor.h"
#include "Screens/HomeScreen.h"
#include "Screens/MainMenuScreen.h"
#include "Screens/TrainMenuScreen.h"
#include "Screens/TrainingScreen.h"
#include "Screens/BattleScreen.h"    
#include "Screens/BattleRecordScreen.h" 
#include "Core/NavigationManager.h"
#include "Monsters/MonsterManager.h"
#include "Utils/PowerManager.h"
#include "Screens/RemoteScreen.h"
#include "Utils/RemoteManager.h"


TFT_eSPI tft = TFT_eSPI();
TimeManager timeMgr;    // Shared time manager instance
SaveManager saveMgr;    // Shared save manager instance
PowerManager powerMgr(32, 34); // Backlight pin: 32, Battery detection pin: 34 (VDET_1)


WiFiHelper netMgr("WIFI name", "WIFI password", "pool.ntp.org", 36000, 0);
VibrationSensor vibrationSensor(27); 

RemoteManager remoteMgr;

// Instantiate application screens
HomeScreen homeScreen(&tft, &timeMgr, &saveMgr);
MainMenuScreen mainMenuScreen(&tft);
TrainMenuScreen trainMenuScreen(&tft);
TrainingScreen trainingScreen(&tft);
BattleScreen battleScreen(&tft);
BattleRecordScreen recordScreen(&tft);
RemoteScreen remoteScreen(
    &tft
);


NavigationManager navManager(
    &homeScreen,
    &mainMenuScreen,
    &trainMenuScreen,
    &trainingScreen,
    &battleScreen,
    &recordScreen,
    &remoteScreen,
    &remoteMgr,
    &saveMgr
);

const int PIN_BTN_SELECT = 14;
const int PIN_BTN_CONFIRM = 12;
const int PIN_BTN_EXIT = 13;

void setup() {
    Serial.begin(115200);
    


saveMgr.begin();

saveMgr.moveCurrentToLastRuntime();

saveMgr.incrementBootCount();

Serial.print("[System] Boot Count: ");
Serial.println(
    saveMgr.getBootCount()
);

Serial.print(
    "[System] Last Runtime: "
);

Serial.print(
    saveMgr.loadLastRuntime()
);

Serial.println(
    " minutes"
);

for (int i = 0; i < PlayableMonsterManager::getCount(); i++) {
        saveMgr.loadMonster(i, PlayableMonsterManager::getMonster(i)); 
    }
    netMgr.initNTP(timeMgr);

    pinMode(PIN_BTN_SELECT, INPUT_PULLUP);
    pinMode(PIN_BTN_CONFIRM, INPUT_PULLUP);
    pinMode(PIN_BTN_EXIT, INPUT_PULLUP);
    vibrationSensor.begin();

    tft.init();
    tft.setRotation(0); 
    navManager.begin();
    
    powerMgr.begin();

// remoteMgr.begin();

    Serial.println("\n=== System Ready ===");
    Serial.println("Type 'EXPORT' to get save string, 'IMPORT:<data>' to restore.");
    Serial.println("'RESET' to reset data, 'STUDY:<val>' to add study points.");
}

// Global Bluetooth remote state flag
static bool remoteActive = false;

void loop() {

    powerMgr.update();

    navManager.update();

    if (Serial.available() > 0) {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        
        if (cmd == "EXPORT") {
            Serial.println("--- EXPORTED SAVE DATA ---");
            Serial.println(saveMgr.exportSaveData());
            Serial.println("--------------------------");
        } 
        else if (cmd.startsWith("IMPORT:")) {
            saveMgr.importSaveData(cmd.substring(7));
            for (int i = 0; i < getMonsterCount(); i++) {
                saveMgr.loadMonster(i, getMonster(i));
            }
            navManager.begin();
            Serial.println("Data imported! Screen refreshed.");
        }
        else if (cmd == "RESET") {
            saveMgr.resetAllSaves();
            Serial.println("All data reset! Please reboot ESP32.");
        }
        else if (cmd.startsWith("STUDY:")) {
            int addVal = cmd.substring(6).toInt();
            int currentIdx = homeScreen.getCurrentMonsterIndex();
            Monster& m = PlayableMonsterManager::getMonster(currentIdx);
            m.study += addVal;
            saveMgr.saveMonster(currentIdx, m);
            Serial.printf("[Study System] Monster ID:%d (%s) Study increased by %d! Current Study: %d\n", 
                          m.id, m.name.c_str(), addVal, m.study);
        }
        // Power management test command
else if (cmd == "TESTOFF") {
    powerMgr.turnOff();
    Serial.println("Forced screen OFF - SUCCESS!");
}
    }

    if (navManager.getState() == STATE_HOME) {
        homeScreen.update();
    } 
    else if (navManager.getState() == STATE_TRAINING) {
        trainingScreen.update();

        if (vibrationSensor.isTriggered()) {
            trainingScreen.triggerHit(SHAKE_HIT_WEIGHT);
        }
    }
    else if (navManager.getState() == STATE_BATTLE) {
        battleScreen.update();
    }

    navManager.handleButtons(PIN_BTN_SELECT, PIN_BTN_CONFIRM, PIN_BTN_EXIT);

//auto save runtime

static unsigned long lastRuntimeSave = 0;

if (
    millis() - lastRuntimeSave >
    60000UL
)
{
    saveMgr.saveCurrentRuntime(
        millis() / 60000UL
    );

    lastRuntimeSave = millis();
}
// Enable or disable Bluetooth based on current screen state

    bool shouldBeInRemote = (navManager.getState() == STATE_REMOTE);

    if (shouldBeInRemote && !remoteActive) {
        remoteMgr.begin(); // Enable Bluetooth when entering remote mode
        remoteActive = true;
        Serial.println("[Remote] Bluetooth ON");
    } 
    else if (!shouldBeInRemote && remoteActive) {
        remoteMgr.end();   // Disable Bluetooth when leaving remote mode
        remoteActive = false;
        Serial.println("[Remote] Bluetooth OFF");
    }

}