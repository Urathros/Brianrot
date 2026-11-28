// Fill out your copyright notice in the Description page of Project Settings.


#include "System/CoreBlueprintFunctionLibrary.h"
#include "System/GameManager.h"

const bool UCoreBlueprintFunctionLibrary::GetPaused(const UObject* a_GameObject)
{
	/*-----------------------------------------------------------------------*/
	// nullptr exception
	/*-----------------------------------------------------------------------*/
	if (a_GameObject == nullptr)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Game Object of Get Paused was a Nullptr Exception."));

		return false;
	}
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// connect to GM
	/*-----------------------------------------------------------------------*/
	auto* pGameManager = UGameManager::Instantiate(*a_GameObject);
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// Get Pause
	/*-----------------------------------------------------------------------*/
	return pGameManager->GetPause();
	/*-----------------------------------------------------------------------*/
}


void UCoreBlueprintFunctionLibrary::SetPaused(const bool a_bPause, const UObject* a_GameObject)
{
	/*-----------------------------------------------------------------------*/
	// nullptr exception
	/*-----------------------------------------------------------------------*/
	if (a_GameObject == nullptr)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Game Object of Set Paused was a Nullptr Exception."));

		return;
	}
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// connect to GM
	/*-----------------------------------------------------------------------*/
	UGameManager* pGameManager = UGameManager::Instantiate(*a_GameObject);
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// Set Pause
	/*-----------------------------------------------------------------------*/
	pGameManager->SetPause(a_bPause);
	/*-----------------------------------------------------------------------*/
}

const int UCoreBlueprintFunctionLibrary::GetScore(const UObject* a_GameObject)
{
	/*-----------------------------------------------------------------------*/
	// nullptr exception
	/*-----------------------------------------------------------------------*/
	if (a_GameObject == nullptr)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Game Object of Get Score was a Nullptr Exception."));

		return false;
	}
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// connect to GM
	/*-----------------------------------------------------------------------*/
	auto* pGameManager = UGameManager::Instantiate(*a_GameObject);
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// Get Score
	/*-----------------------------------------------------------------------*/
	return pGameManager->GetScore();
	/*-----------------------------------------------------------------------*/
}

void UCoreBlueprintFunctionLibrary::SetScore(const int a_Score, const UObject* a_GameObject)
{
	/*-----------------------------------------------------------------------*/
	// nullptr exception
	/*-----------------------------------------------------------------------*/
	if (a_GameObject == nullptr)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Game Object of Set Score was a Nullptr Exception."));

		return;
	}
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// connect to GM
	/*-----------------------------------------------------------------------*/
	UGameManager* pGameManager = UGameManager::Instantiate(*a_GameObject);
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// Set Score
	/*-----------------------------------------------------------------------*/
	pGameManager->SetScore(static_cast<uint64>((a_Score > 0) ? 0 : a_Score));
	/*-----------------------------------------------------------------------*/
}

void UCoreBlueprintFunctionLibrary::AddScore(const int a_Score, const UObject* a_GameObject)
{
	/*-----------------------------------------------------------------------*/
	// nullptr exception
	/*-----------------------------------------------------------------------*/
	if (a_GameObject == nullptr)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Game Object of Add Score was a Nullptr Exception."));

		return;
	}
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// connect to GM
	/*-----------------------------------------------------------------------*/
	UGameManager* pGameManager = UGameManager::Instantiate(*a_GameObject);
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// Add Score
	/*-----------------------------------------------------------------------*/
	pGameManager->AddScore(static_cast<uint64>((a_Score > 0) ? 0 : a_Score));
	/*-----------------------------------------------------------------------*/
}

void UCoreBlueprintFunctionLibrary::RemoveScore(const int a_Score, const UObject* a_GameObject)
{
	/*-----------------------------------------------------------------------*/
	// nullptr exception
	/*-----------------------------------------------------------------------*/
	if (a_GameObject == nullptr)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Game Object of Remove Score was a Nullptr Exception."));

		return;
	}
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// connect to GM
	/*-----------------------------------------------------------------------*/
	UGameManager* pGameManager = UGameManager::Instantiate(*a_GameObject);
	/*-----------------------------------------------------------------------*/



	/*-----------------------------------------------------------------------*/
	// Remove Score
	/*-----------------------------------------------------------------------*/
	pGameManager->RemoveScore(static_cast<uint64>((a_Score > 0) ? 0 : a_Score));
	/*-----------------------------------------------------------------------*/
}
