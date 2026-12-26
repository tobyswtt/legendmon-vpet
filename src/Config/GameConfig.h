#pragma once

// =====================================================
// TRAINING SYSTEM
// =====================================================
//
// Purpose
// -------
// Encourage physical activity (shake training)
// while rewarding monsters with higher Study.
//
// Training Progress Formula
// -------------------------
//
// studyMultiplier
//     = 1.0 +
//       (study * STUDY_MULTIPLIER_PER_LEVEL)
//
// gainedValue
//     = (hitCount * studyMultiplier)
//       / TRAINING_HITS_PER_POINT
//
// finalGain
//     = floor(gainedValue)
//
// If finalGain <= 0
//     No stat increase
//
// -----------------------------------------------------
// Example 1
//
// hitCount = 100
// study = 0
//
// studyMultiplier
//     = 1.0
//
// gain
//     = (100 * 1.0) / 100
//     = 1
//
// Result:
//     +1 selected stat
//
// -----------------------------------------------------
// Example 2
//
// hitCount = 100
// study = 10
//
// studyMultiplier
//     = 1.0 + (10 * 0.05)
//     = 1.5
//
// gain
//     = (100 * 1.5) / 100
//     = 1.5
//
// finalGain
//     = 1
//
// -----------------------------------------------------
// Example 3
//
// hitCount = 200
// study = 10
//
// gain
//     = (200 * 1.5) / 100
//     = 3
//
// Result:
//     +3 selected stat
//
// =====================================================

// Button input development/testing only.
// Set to 0 to disable button farming.

constexpr int BUTTON_HIT_WEIGHT = 0;

// Exercise reward.
// Used by shake detection.

constexpr int SHAKE_HIT_WEIGHT = 5;

// Number of training points required
// to gain 1 stat before Study bonuses.

constexpr int TRAINING_HITS_PER_POINT = 100;

// Every Study point increases training efficiency.
//
// Study 10:
//   1 + (10 * 0.05)
//   = 1.5x training gain

constexpr float STUDY_MULTIPLIER_PER_LEVEL = 0.05f;


// =====================================================
// BATTLE SYSTEM
// =====================================================
//
// Purpose
// -------
// Simple and predictable battle calculations.
//
// Player Damage Formula
// ---------------------
//
// baseDamage
//     = attack
//       - (enemyDefence / DEFENCE_DIVISOR)
//
// minimum damage:
//     MIN_PLAYER_DAMAGE
//
// studyBonus
//     = study
//       * STUDY_BATTLE_DAMAGE_BONUS
//
// finalDamage
//     = baseDamage + studyBonus
//
// -----------------------------------------------------
// Example
//
// attack = 30
// enemy defence = 10
// study = 10
//
// baseDamage
//     = 30 - (10 / 2)
//     = 25
//
// studyBonus
//     = 10 * 0.5
//     = 5
//
// finalDamage
//     = 30
//
// =====================================================

// Defence effectiveness.
//
// 2 = every 2 DEF blocks 1 damage
// 1 = every DEF blocks 1 damage
// 4 = weaker defence

constexpr int DEFENCE_DIVISOR = 2;

// Minimum player damage.

constexpr int MIN_PLAYER_DAMAGE = 2;

// Study contribution to battle damage.
//
// Study 10:
//     +5 damage
//
// Study 20:
//     +10 damage

constexpr float STUDY_BATTLE_DAMAGE_BONUS = 0.50f;


// =====================================================
// ENEMY DAMAGE
// =====================================================
//
// baseDamage
//     = attack
//       - (playerDefence / DEFENCE_DIVISOR)
//
// minimum damage:
//     MIN_ENEMY_DAMAGE
//
// Boss Battles:
//
// finalDamage
//     = baseDamage
//       * BOSS_DAMAGE_MULTIPLIER
//
// -----------------------------------------------------
// Example
//
// enemy attack = 30
// player defence = 10
//
// baseDamage
//     = 30 - (10 / 2)
//     = 25
//
// boss
//     = 25 * 1.3
//     = 32
//
// =====================================================

constexpr int MIN_ENEMY_DAMAGE = 1;

// Boss difficulty multiplier.
//
// 1.3 = +30% damage
// 1.5 = +50% damage
// 2.0 = +100% damage

constexpr float BOSS_DAMAGE_MULTIPLIER = 1.30f;


// =====================================================
// LIMITS
// =====================================================
//
// Global monster stat caps.
//
// Future:
// May split into:
// MAX_HP
// MAX_ATTACK
// MAX_DEFENCE
// MAX_SPEED
// MAX_STUDY
//
// =====================================================

constexpr int MAX_STAT_VALUE = 999;


// =====================================================
// ANIMATION
// =====================================================

constexpr unsigned long IDLE_ANIMATION_MS = 600;

constexpr unsigned long HIT_ANIMATION_MS = 150;

// =====================================================
// DISPLAY POWER
// =====================================================

// Full brightness
constexpr uint8_t LCD_BRIGHTNESS_ACTIVE = 255;

// Dimmed brightness
constexpr uint8_t LCD_BRIGHTNESS_IDLE = 40;

// Time before dimming
constexpr uint32_t LCD_DIM_TIMEOUT_MS = 30000;

// Backlight PWM pin
constexpr uint8_t LCD_BACKLIGHT_PIN = 32;