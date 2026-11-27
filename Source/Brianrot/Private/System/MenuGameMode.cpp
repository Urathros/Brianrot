// Fill out your copyright notice in the Description page of Project Settings.


#include "System/MenuGameMode.h"
#include "System/MenuHUD.h"

AMenuGameMode::AMenuGameMode()
{
	HUDClass = AMenuHUD::StaticClass();
}
