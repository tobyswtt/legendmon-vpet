#pragma once

#include <Preferences.h>
#include "../Monsters/MonsterManager.h"

class SaveManager
{
private:
    Preferences preferences;
    const char* storageName = "digimon_save";

public:
    SaveManager() {}

// =====================================================
// System Diagnostics
// =====================================================

void saveLastRuntime(uint32_t minutes)
{
    preferences.putUInt(
        "last_runtime",
        minutes
    );
}



void incrementBootCount()
{
    uint32_t count =
        preferences.getUInt(
            "boot_count",
            0
        );

    count++;

    preferences.putUInt(
        "boot_count",
        count
    );
}

uint32_t getBootCount()
{
    return preferences.getUInt(
        "boot_count",
        0
    );
}


// =====================================================
// Runtime Statistics
// =====================================================

void saveCurrentRuntime(uint32_t minutes)
{
    preferences.putUInt(
        "current_runtime",
        minutes
    );
}

uint32_t loadCurrentRuntime()
{
    return preferences.getUInt(
        "current_runtime",
        0
    );
}

void moveCurrentToLastRuntime()
{
    uint32_t currentRuntime =
        preferences.getUInt(
            "current_runtime",
            0
        );

    preferences.putUInt(
        "last_runtime",
        currentRuntime
    );
}

uint32_t loadLastRuntime()
{
    return preferences.getUInt(
        "last_runtime",
        0
    );
}

    void begin()
    {
        preferences.begin(storageName, false);
    }

 // =====================================================
// Indexed wrapper methods for compatibility with the main application
// =====================================================

    void saveMonster(int index, const Monster& m)
    {
        saveMonster(m);
    }

    void loadMonster(int index, Monster& m)
    {
        loadMonster(m);
    }

// =====================================================
// Core Save Logic
// =====================================================
    void saveMonster(const Monster& m)
    {
        String prefix = "m_" + String(m.id) + "_";

        preferences.putInt((prefix + "hp").c_str(), m.hp);
        preferences.putInt((prefix + "maxhp").c_str(), m.maxHp);
        preferences.putInt((prefix + "atk").c_str(), m.attack);
        preferences.putInt((prefix + "def").c_str(), m.defence);
        preferences.putInt((prefix + "spd").c_str(), m.speed);
        preferences.putInt((prefix + "study").c_str(), m.study);
        preferences.putInt((prefix + "wins").c_str(), m.battlesWon);
        preferences.putInt((prefix + "losses").c_str(), m.battlesLost);
        preferences.putInt((prefix + "maxdmg").c_str(), m.maxDamageDealt);
        preferences.putInt((prefix + "stage").c_str(), m.maxBossStage);

        Serial.println("[SaveManager] Saved Monster ID " + String(m.id));
    }

// =====================================================
// Core Load Logic
// =====================================================
    void loadMonster(Monster& m)
    {
        String prefix = "m_" + String(m.id) + "_";

        if (preferences.isKey((prefix + "hp").c_str()))
        {
            m.hp = preferences.getInt((prefix + "hp").c_str(), m.hp);
            m.maxHp = preferences.getInt((prefix + "maxhp").c_str(), m.maxHp);
            m.attack = preferences.getInt((prefix + "atk").c_str(), m.attack);
            m.defence = preferences.getInt((prefix + "def").c_str(), m.defence);
            m.speed = preferences.getInt((prefix + "spd").c_str(), m.speed);
            m.study = preferences.getInt((prefix + "study").c_str(), m.study);
            m.battlesWon = preferences.getInt((prefix + "wins").c_str(), m.battlesWon);
            m.battlesLost = preferences.getInt((prefix + "losses").c_str(), m.battlesLost);
            m.maxDamageDealt = preferences.getInt((prefix + "maxdmg").c_str(), m.maxDamageDealt);
            m.maxBossStage = preferences.getInt((prefix + "stage").c_str(), m.maxBossStage);

            Serial.println("[SaveManager] Loaded Monster ID " + String(m.id));
        }
        else
        {
            Serial.println("[SaveManager] No save found for Monster ID " + String(m.id));
        }
    }

    void resetAllSaves()
    {
        preferences.clear();
        Serial.println("[SaveManager] All save data cleared.");
    }

    // =====================================================
    // Export Save Data
    // =====================================================
    String exportSaveData()
    {
        String data = "";

        for (int i = 0; i < getMonsterCount(); i++)
        {
            Monster& m = getMonster(i);

            data +=
                "M" + String(m.id) +
                ":HP=" + String(m.hp) +
                ",MAXHP=" + String(m.maxHp) +
                ",ATK=" + String(m.attack) +
                ",DEF=" + String(m.defence) +
                ",SPD=" + String(m.speed) +
                ",STUDY=" + String(m.study) +
                ",WINS=" + String(m.battlesWon) +
                ",LOSSES=" + String(m.battlesLost) +
                ",MAXDMG=" + String(m.maxDamageDealt) +
                ",STAGE=" + String(m.maxBossStage) +
                ";";
        }

        return data;
    }

void importSaveData(String data)
    {
        int startPos = 0;

        while (startPos < (int)data.length())
        {
            int semiPos = data.indexOf(';', startPos);
            String entry = (semiPos == -1) ? data.substring(startPos) : data.substring(startPos, semiPos);
            entry.trim();

            if (entry.startsWith("M"))
            {
                int colonPos = entry.indexOf(':');
                if (colonPos > 1)
                {
                    int targetId = entry.substring(1, colonPos).toInt();
                    String fields = entry.substring(colonPos + 1);

                    // Locate the monster with the matching ID in the global monster list
                    Monster* targetMonster = nullptr;
                    for (int i = 0; i < getMonsterCount(); i++)
                    {
                        Monster& candidate = getMonster(i);
                        if (candidate.id == targetId)
                        {
                            targetMonster = &candidate;
                            break;
                        }
                    }

                    if (targetMonster != nullptr)
                    {
                        int fieldStart = 0;
                        while (fieldStart < (int)fields.length())
                        {
                            int commaPos = fields.indexOf(',', fieldStart);
                            String kv = (commaPos == -1) ? fields.substring(fieldStart) : fields.substring(fieldStart, commaPos);
                            kv.trim();

                            int eqPos = kv.indexOf('=');
                            if (eqPos > 0)
                            {
                                String key = kv.substring(0, eqPos);
                                int val = kv.substring(eqPos + 1).toInt();

                                if (key == "HP") targetMonster->hp = val;
                                else if (key == "MAXHP") targetMonster->maxHp = val;
                                else if (key == "ATK") targetMonster->attack = val;
                                else if (key == "DEF") targetMonster->defence = val;
                                else if (key == "SPD") targetMonster->speed = val;
                                else if (key == "STUDY") targetMonster->study = val;
                                else if (key == "WINS") targetMonster->battlesWon = val;
                                else if (key == "LOSSES") targetMonster->battlesLost = val;
                                else if (key == "MAXDMG") targetMonster->maxDamageDealt = val;
                                else if (key == "STAGE") targetMonster->maxBossStage = val;
                            }

                            if (commaPos == -1) break;
                            fieldStart = commaPos + 1;
                        }

                        saveMonster(*targetMonster);
                        Serial.println("[SaveManager] Imported Monster ID " + String(targetId));
                    }
                    else
                    {
                        Serial.println("[SaveManager] Skipped unknown Monster ID " + String(targetId));
                    }
                }
            }

            if (semiPos == -1) break;
            startPos = semiPos + 1;
        }

        Serial.println("[SaveManager] Import completed.");
    }
};