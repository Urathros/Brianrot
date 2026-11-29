// Fill out your copyright notice in the Description page of Project Settings.


#include "System/GameManager.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Engine/GameInstance.h"

auto UGameManager::GetGameInstance(const UObject& a_target) -> UGameInstance* const
{
	if (a_target.GetWorld() && a_target.GetWorld()->GetGameInstance())
	{
		return UGameplayStatics::GetGameInstance(a_target.GetWorld());
	}
	else if (a_target.IsA(AActor::StaticClass()))
	{
		if (Cast<AActor>(&a_target)->GetGameInstance()) return GEngine->GetWorld()->GetGameInstance();
	}
	return nullptr;
}

auto UGameManager::Instantiate(const UObject& a_target) -> UGameManager* const
{
	auto instance = GetGameInstance(a_target);
	if (instance) return instance->GetSubsystem<UGameManager>();

	return nullptr;
}

void UGameManager::Initialize(FSubsystemCollectionBase& Collection)
{
	UE_LOG(LogTemp, Display, TEXT("Game Manager initialized."));
}

void UGameManager::Deinitialize()
{
	UE_LOG(LogTemp, Display, TEXT("Game Manager finalized."));
}

auto UGameManager::GetPause(void) const -> const bool
{
	return bPause;
}

auto UGameManager::SetPause(const bool a_bPause) -> UGameManager&
{

	auto* gameInstance = UGameInstanceSubsystem::GetGameInstance();
	auto* pc = gameInstance ? gameInstance->GetFirstLocalPlayerController() : nullptr;

	if (!pc)
	{
		UE_LOG(LogTemp, Warning, TEXT("GameManager: No local player found."));
		return *this;
	}

	pc->SetPause(a_bPause);

	bPause = UGameplayStatics::IsGamePaused(pc);

	pc->SetShowMouseCursor(bPause);

	if (bPause)
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		pc->SetInputMode(InputMode);
	}
	else
	{
		pc->SetInputMode(FInputModeGameOnly());
	}

	return *this;
}


auto UGameManager::GetScore(void) const -> const uint64
{
	return Score;
}

auto UGameManager::SetScore(const uint64 a_Score) -> UGameManager&
{
	Score = a_Score;
	OnScoreChanged.Broadcast();
	return *this;
}

auto UGameManager::AddScore(const uint64 a_value) -> UGameManager&
{
	Score += a_value;
	return *this;
}

auto UGameManager::RemoveScore(const uint64 a_value) -> UGameManager&
{
	Score -= a_value;
	return *this;
}


auto UGameManager::GetPhase(void) const -> const GamePhase
{
	return Phase;
}

auto UGameManager::SetPhase(const GamePhase a_phase) -> UGameManager&
{
	Phase = a_phase;
	return *this;
}