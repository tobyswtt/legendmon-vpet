#pragma once
#include <Arduino.h>

class StageManager
{
private:
    int currentStage;       // Current stage (starts at stage 1)
    int maxStageUnlocked;   // Highest stage unlocked by the player

public:
    StageManager()
    {
        currentStage = 1;
        maxStageUnlocked = 1;
    }

    // Get current stage
    int getCurrentStage() const 
    { 
        return currentStage; 
    }

    // Get highest unlocked stage
    int getMaxStageUnlocked() const 
    { 
        return maxStageUnlocked; 
    }

    // Set current stage (used when loading save data)
    void setStage(int stage) 
    {
        currentStage = stage;
        if (currentStage > maxStageUnlocked) {
            maxStageUnlocked = currentStage;
        }
    }

    // Advance to the next stage after victory
    void advanceStage() 
    {
        currentStage++;
        if (currentStage > maxStageUnlocked) {
            maxStageUnlocked = currentStage;
        }
    }

    // Calculate stat multiplier for regular map monsters
    float getMapMonsterMultiplier() const 
    {
        return 1.0f + (currentStage - 1) * 0.15f; // Increase by 15% per stage
    }

    // Calculate stat multiplier for boss monsters
    float getBossMultiplier() const 
    {
        return 1.5f + (currentStage - 1) * 0.3f;  // Higher base multiplier and steeper scaling for bosses
    }

    // Reset stage progression
    void reset() 
    {
        currentStage = 1;
    }
};