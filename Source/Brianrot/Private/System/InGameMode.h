// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "InGameMode.generated.h"

/**
 * 
 */
UCLASS()
class AInGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AInGameMode();

private:
	static const FString HOVER_TANK_CHARA_PATH;
};
