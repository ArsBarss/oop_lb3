#pragma once

#include <cstddef>

namespace game {

	constexpr int kMapWidth = 12;
	constexpr int kMapHeight = 12;
	constexpr int kMinFieldSize = 8;
	constexpr int kMaxFieldSize = 30;

	constexpr int kPlayerEnergyRestorePerTurn = 1;
	constexpr int kEnemyEnergyRestorePerTurn = 3;
	constexpr int kMoveEnergyCost = 3;

	constexpr int kMinAttack = 1;
	constexpr int kMinMaxHealth = 1;
	constexpr int kMinMaxEnergy = 1;
	constexpr int kMinSpeed = 1;
	constexpr int kMaxSpeed = 10;
	constexpr int kMinVision = 1;
	constexpr int kMaxVision = 10;

	constexpr int kExperienceForKill = 20;

	constexpr int kMaxHealthBonusPerRank = 10;
	constexpr int kMaxEnergyBonusPerRank = 5;
	constexpr int kAttackBonusPerRank = 2;
	constexpr int kRequiredExperienceStep = 10;

	constexpr int kHealBaseAmount = 6;
	constexpr int kHealRankBonus = 2;
	constexpr int kHealRankOffset = 4;

	constexpr unsigned int kFieldGenerationSeed = 12345;
	constexpr int kWallSpawnDenominator = 6;
	constexpr int kMinCellDifficulty = 1;
	constexpr int kMaxCellDifficulty = 4;

	constexpr int kPlayerStartRow = 1;
	constexpr int kPlayerStartCol = 1;
	constexpr int kPlayerMaxHealth = 100;
	constexpr int kPlayerAttack = 12;
	constexpr int kPlayerMaxEnergy = 50;
	constexpr int kPlayerRequiredExperience = 30;
	constexpr int kPlayerVision = 4;
	constexpr int kPlayerSpeed = 5;

	constexpr int kEnemiesPerLevel = 3;
	constexpr int kEnemyMinSpawnDistance = kPlayerVision + 2;
	constexpr int kMaxEnemiesOnField = 8;
	constexpr int kEnemyMaxHealth = 40;
	constexpr int kEnemyAttack = 6;
	constexpr int kEnemyMaxEnergy = 30;
	constexpr int kEnemyRequiredExperience = 20;
	constexpr int kEnemyVision = 2;
	constexpr int kEnemySpeed = kMaxCellDifficulty;

	constexpr std::size_t kCombatLogSize = 10;

	constexpr int kFactorySize = 2;
	constexpr int kFactorySpawnInterval = 8;

	constexpr int kAreaStrikeDamage = 10;
	constexpr int kAreaStrikeRadius = 1;
	constexpr int kAreaStrikeMaxRadius = 3;
	constexpr int kAreaStrikeEnergyCost = 12;

	constexpr int kRangedStrikeDamage = 14;
	constexpr int kRangedStrikeMaxDamage = 32;
	constexpr int kRangedStrikeDamageUpgrade = 6;
	constexpr int kRangedStrikeRange = 3;
	constexpr int kRangedStrikeEnergyCost = 10;

	constexpr int kHealAbilityAmount = 15;
	constexpr int kHealAbilityMaxAmount = 30;
	constexpr int kHealAbilityUpgrade = 5;
	constexpr int kHealAbilityEnergyCost = 8;

	constexpr int kTeleportRange = 5;
	constexpr int kTeleportEnergyCost = 10;
	constexpr int kTeleportMinEnergyCost = 4;
	constexpr int kTeleportCostReduction = 2;

	constexpr int kAbilityKindCount = 4;
	constexpr int kCellStatusKindCount = 5;
	constexpr int kItemKindCount = 3;
	constexpr int kRenderModeCount = 4;

	constexpr int kEnemyTeleportMinDistance = 5;

	constexpr int kSlowTurns = 1;
	constexpr int kBurningTurns = 3;
	constexpr int kBurningDamage = 3;
	constexpr int kShieldAmount = 10;
	constexpr int kAttackBoostTurns = 3;
	constexpr int kAttackBoostAmount = 5;

	constexpr int kHealItemAmount = 30;
	constexpr int kEnergyItemAmount = 20;

	constexpr int kCellNoStatusPercent = 60;
	constexpr int kCellOneStatusPercent = 30;
	constexpr int kMaxCellStatuses = 2;
	constexpr unsigned int kCellStatusSeedOffset = 2;
	constexpr unsigned int kGameRandomSeedOffset = 3;

}
