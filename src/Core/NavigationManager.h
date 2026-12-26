#pragma once
#include <TFT_eSPI.h>
#include "../Screens/HomeScreen.h"
#include "../Screens/MainMenuScreen.h"
#include "../Screens/TrainMenuScreen.h"
#include "../Screens/TrainingScreen.h"
#include "../Screens/BattleScreen.h"
#include "../Screens/BattleRecordScreen.h"
#include "../Utils/SaveManager.h"
#include "../Utils/BattleManager.h"
#include "../Utils/StageManager.h"          
#include "../Monsters/PlayableMonsterManager.h"
#include "../Monsters/MapMonsterManager.h"
#include "../Monsters/BossMonsterManager.h"
#include "../Config/GameConfig.h"
#include "../Utils/PowerManager.h"
#include "../Utils/RemoteManager.h"
#include "../Screens/RemoteScreen.h"

enum AppState {
    STATE_HOME,
    STATE_MAIN_MENU,
    STATE_TRAIN_MENU,
    STATE_TRAINING,
    STATE_BATTLE,
    STATE_BATTLE_RECORD,
    STATE_REMOTE
};

enum ButtonType {
    BTN_SELECT,
    BTN_CONFIRM,
    BTN_EXIT
};

class NavigationManager
{
private:
    AppState currentState;
    HomeScreen* homeScreen;
    MainMenuScreen* mainMenuScreen;
    TrainMenuScreen* trainMenuScreen;
    TrainingScreen* trainingScreen;
    BattleScreen* battleScreen;
    BattleRecordScreen* recordScreen;
    SaveManager* saveMgr;
    BattleManager battleMgr;
    StageManager stageMgr;     

    RemoteScreen* remoteScreen;
    RemoteManager* remoteMgr;             

    unsigned long lastDebounceTime = 0;
    const unsigned long debounceDelay = 200;

    void dispatchButton(ButtonType btn) {
        switch (currentState) {
            case STATE_HOME:          handleHomeButtons(btn); break;
            case STATE_MAIN_MENU:     handleMainMenuButtons(btn); break;
            case STATE_TRAIN_MENU:    handleTrainMenuButtons(btn); break;
            case STATE_TRAINING:      handleTrainingButtons(btn); break;
            case STATE_BATTLE:        handleBattleButtons(btn); break;
            case STATE_BATTLE_RECORD: handleRecordButtons(btn); break;
            case STATE_REMOTE:        handleRemoteButtons(btn); break;
        }
    }

    void handleHomeButtons(ButtonType btn) {
        if (btn == BTN_SELECT) {
            homeScreen->nextMonster();
        } 
        else if (btn == BTN_CONFIRM) {
            currentState = STATE_MAIN_MENU;
            mainMenuScreen->begin();
        } 
        else if (btn == BTN_EXIT) {
            homeScreen->resetToDefaultMonster();
            homeScreen->begin(); 
        }
    }

    void handleMainMenuButtons(ButtonType btn) {
        if (btn == BTN_SELECT) {
            mainMenuScreen->nextOption();
        } 
        else if (btn == BTN_CONFIRM) {
            MainMenuOption opt = mainMenuScreen->getSelectedOption();
            int currentIdx = homeScreen->getCurrentMonsterIndex();
            Monster& playerMonster = PlayableMonsterManager::getMonster(currentIdx);

            if (opt == MAIN_TRAIN) {
                currentState = STATE_TRAIN_MENU;
                trainMenuScreen->begin();
            } 
            else if (opt == MAIN_MAP) {
                int currentStage = stageMgr.getCurrentStage();
                Monster wildEnemy = MapMonsterManager::getRandomScaledMapMonster(currentStage);
                battleMgr.beginBattle(wildEnemy, false);
                
                currentState = STATE_BATTLE;
                battleScreen->begin(playerMonster, battleMgr.getEnemy(), MODE_NORMAL_BATTLE, currentStage);
            }
            else if (opt == MAIN_BOSS) {
                int currentStage = stageMgr.getCurrentStage();
                Monster bossEnemy = BossMonsterManager::getRandomScaledBoss(currentStage);
                battleMgr.beginBattle(bossEnemy, true);
                
                currentState = STATE_BATTLE;
                battleScreen->begin(playerMonster, bossEnemy, MODE_BOSS_CHALLENGE, currentStage);
            }
            else if (opt == MAIN_RECORD) {
                currentState = STATE_BATTLE_RECORD;
                recordScreen->begin(playerMonster);
            }
            else if (opt == MAIN_REMOTE) {
                currentState = STATE_REMOTE;
                remoteScreen->begin();
            }
        } 
        else if (btn == BTN_EXIT) {
            currentState = STATE_HOME;
            homeScreen->begin();
        }
    }

    void handleTrainMenuButtons(ButtonType btn) {
        if (btn == BTN_SELECT) {
            trainMenuScreen->nextOption();
        } 
        else if (btn == BTN_CONFIRM) {
            currentState = STATE_TRAINING;
            trainingScreen->begin(homeScreen->getCurrentMonsterIndex(), trainMenuScreen->getSelectedStat());
        } 
        else if (btn == BTN_EXIT) {
            currentState = STATE_MAIN_MENU;
            mainMenuScreen->begin();
        }
    }

    void handleTrainingButtons(ButtonType btn) {
        if (btn == BTN_SELECT) {
            // 预留
        } 
        else if (btn == BTN_CONFIRM) {
            trainingScreen->triggerHit(BUTTON_HIT_WEIGHT); 
        } 
        else if (btn == BTN_EXIT) {
            trainingScreen->applyTrainingRewards();
            trainingScreen->showRewardScreen();
            delay(2000);

            int currentIdx = homeScreen->getCurrentMonsterIndex();
            saveMgr->saveMonster(PlayableMonsterManager::getMonster(currentIdx));

            currentState = STATE_TRAIN_MENU;
            trainMenuScreen->begin();
        }
    }

    void handleBattleButtons(ButtonType btn) {
        int currentIdx = homeScreen->getCurrentMonsterIndex();
        Monster& playerMonster = PlayableMonsterManager::getMonster(currentIdx);

        if (btn == BTN_SELECT) {
            
        } 
        else if (btn == BTN_CONFIRM) {
            if (!battleMgr.isBattleEnded()) {
                battleMgr.executeTurn(playerMonster);
                
                if (battleMgr.isBattleEnded() && playerMonster.hp > 0 && battleScreen->getBattleMode() == MODE_BOSS_CHALLENGE) {
                    int currentStage = stageMgr.getCurrentStage();
                    if (currentStage > playerMonster.maxBossStage) {
                        playerMonster.maxBossStage = currentStage; 
                    }
                    stageMgr.advanceStage(); 
                }

                battleScreen->triggerAttackAction();
                battleScreen->begin(
                    playerMonster,
                    battleMgr.getEnemy(),
                    battleScreen->getBattleMode(),
                    stageMgr.getCurrentStage()
                );
            } 
            else if (battleMgr.isBattleEnded() && battleScreen->getBattleMode() == MODE_NORMAL_BATTLE && playerMonster.hp > 0) {
                int currentStage = stageMgr.getCurrentStage();
                Monster wildEnemy = MapMonsterManager::getRandomScaledMapMonster(currentStage);
                battleMgr.beginBattle(wildEnemy, false);
                
                battleScreen->begin(
                    playerMonster,
                    wildEnemy,
                    MODE_NORMAL_BATTLE,
                    currentStage
                );
            }
            else if (battleScreen->getBattleMode() == MODE_BOSS_CHALLENGE && playerMonster.hp > 0) {
                int nextStage = stageMgr.getCurrentStage();
                Monster nextBoss = BossMonsterManager::getRandomScaledBoss(nextStage);
                battleMgr.beginBattle(nextBoss, true);
                
                battleScreen->begin(playerMonster, nextBoss, MODE_BOSS_CHALLENGE, nextStage);
            }
        } 
        else if (btn == BTN_EXIT) {
            if (battleMgr.isBattleEnded() && playerMonster.hp > 0 && battleScreen->getBattleMode() == MODE_BOSS_CHALLENGE) {
                int currentStage = stageMgr.getCurrentStage() - 1;
                if (currentStage > playerMonster.maxBossStage) {
                    playerMonster.maxBossStage = currentStage;
                }
            }

            playerMonster.hp = playerMonster.maxHp; 
            saveMgr->saveMonster(playerMonster);

            currentState = STATE_MAIN_MENU;
            mainMenuScreen->begin();
        }
    }

    void handleRecordButtons(ButtonType btn) {
        int currentIdx = homeScreen->getCurrentMonsterIndex();
        Monster& playerMonster = PlayableMonsterManager::getMonster(currentIdx);

        if (btn == BTN_SELECT) {
            stageMgr.reset();
            playerMonster.hp = playerMonster.maxHp;
            saveMgr->saveMonster(playerMonster);
            
            Serial.println("[Stage System] Progress reset to Level 1! Monster fully healed.");
            recordScreen->begin(playerMonster);
        }
        else if (btn == BTN_EXIT || btn == BTN_CONFIRM) {
            currentState = STATE_MAIN_MENU;
            mainMenuScreen->begin();
        }
    }

    void handleRemoteButtons(ButtonType btn) {
        if (btn == BTN_SELECT) {
            remoteMgr->pageUp();
        }
        else if (btn == BTN_CONFIRM) {
            remoteMgr->pageDown();
        }
        else if (btn == BTN_EXIT) {
            currentState = STATE_MAIN_MENU;
            mainMenuScreen->begin();
        }
    }

public:
    NavigationManager(
        HomeScreen* home,
        MainMenuScreen* mainMenu,
        TrainMenuScreen* trainMenu,
        TrainingScreen* training,
        BattleScreen* battle,
        BattleRecordScreen* record,
        RemoteScreen* remote,
        RemoteManager* remoteControl,
        SaveManager* save
    ) {
        homeScreen = home;
        mainMenuScreen = mainMenu;
        trainMenuScreen = trainMenu;
        trainingScreen = training;
        battleScreen = battle;
        recordScreen = record;
        remoteScreen = remote;
        remoteMgr = remoteControl;
        saveMgr = save;
        currentState = STATE_HOME;
    }

    void update() {
        switch (currentState) {
            case STATE_HOME:
                if (homeScreen != nullptr) homeScreen->update();
                break;
            case STATE_TRAINING:
                if (trainingScreen != nullptr) trainingScreen->update();
                break;
            case STATE_BATTLE:
                if (battleScreen != nullptr) battleScreen->update();
                break;
            case STATE_REMOTE:
                break;
            default:
                break;
        }
    }

    void begin() {
        currentState = STATE_HOME;
        homeScreen->begin();
    }

    AppState getState() const {
        return currentState;
    }

    void handleButtons(int btnSelectPin, int btnConfirmPin, int btnExitPin) {
        if (millis() - lastDebounceTime <= debounceDelay) return;

        if (digitalRead(btnSelectPin) == LOW) {
            lastDebounceTime = millis();
            powerMgr.registerActivity();
            dispatchButton(BTN_SELECT);
        }
        else if (digitalRead(btnConfirmPin) == LOW) {
            lastDebounceTime = millis();
            powerMgr.registerActivity();
            dispatchButton(BTN_CONFIRM);
        }
        else if (digitalRead(btnExitPin) == LOW) {
            lastDebounceTime = millis();
            powerMgr.registerActivity();
            dispatchButton(BTN_EXIT);
        }
    }
};