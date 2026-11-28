// Fill out your copyright notice in the Description page of Project Settings.


#include "System/InGameMode.h"
#include "System/InGameHUD.h"
#include "Gameplay/HovertankCharacter.h"

const FString AInGameMode::HOVER_TANK_CHARA_PATH = FString(TEXT("Blueprint'/Game/Characters/Hovertank/BP_InGameHovertankCharacter'"));

AInGameMode::AInGameMode()
{
	static ConstructorHelpers::FClassFinder<AHovertankCharacter> characterBP(*HOVER_TANK_CHARA_PATH);

	HUDClass = AInGameHUD::StaticClass();
	if (characterBP.Class) DefaultPawnClass = characterBP.Class;
}
