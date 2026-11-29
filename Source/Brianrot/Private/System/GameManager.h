// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameManager.generated.h"

UENUM()
enum class GamePhase : uint8
{
	None = 0,
	Phase1,
	Phase2,
	Phase3,
	Count UMETA(Hidden)
};


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnScoreChanged);

/**
 * 
 */
UCLASS()
class UGameManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	static auto GetGameInstance(const UObject& a_target) -> UGameInstance* const;
public:

	// Get the Game Manager with this
	static auto Instantiate(const UObject& a_target) -> UGameManager* const;
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize();


	// Check if the Game is Paused
	auto GetPause(void) const -> const bool;

	// (Un)set the Game paused.
	auto SetPause(const bool a_bPause) -> UGameManager&;

	auto GetScore(void) const -> const uint64;

	auto SetScore(const uint64 a_Score) -> UGameManager&;

	auto AddScore(const uint64 a_value) -> UGameManager&;
	auto RemoveScore(const uint64 a_value) -> UGameManager&;



	auto GetPhase(void) const -> const GamePhase;

	auto SetPhase(const GamePhase a_phase) -> UGameManager&;


private:
	// Controlls if the game is paused.
	bool bPause = false;
	uint64 Score = static_cast<uint64>(0);
	GamePhase Phase = GamePhase::None;


	UPROPERTY(BlueprintAssignable, Category = "Events")
		FOnScoreChanged OnScoreChanged;
	
};
