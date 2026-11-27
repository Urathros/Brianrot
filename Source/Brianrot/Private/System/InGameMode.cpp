// Fill out your copyright notice in the Description page of Project Settings.


#include "System/InGameMode.h"
#include "System/InGameHUD.h"

AInGameMode::AInGameMode()
{
	HUDClass = AInGameHUD::StaticClass();
}
