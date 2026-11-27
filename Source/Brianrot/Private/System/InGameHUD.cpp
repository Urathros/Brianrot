// Fill out your copyright notice in the Description page of Project Settings.


#include "System/InGameHUD.h"
#include "UI/HUDWidget.h"
#include "UI/DeathWidget.h"
#include "UI/PauseMenuWidget.h"

const FString AInGameHUD::HUD_WIDGET_PATH = FString(TEXT("WidgetBlueprint'/Game/Blueprints/Widgets/WBP_HUD'"));
const FString AInGameHUD::DEATH_WIDGET_PATH = FString(TEXT("WidgetBlueprint'/Game/Blueprints/Widgets/WBP_Death'"));
const FString AInGameHUD::PAUSE_WIDGET_PATH = FString(TEXT("WidgetBlueprint'/Game/Blueprints/Widgets/WBP_PauseMenu'"));

AInGameHUD::AInGameHUD()
{
	if (!HUDClass) HUDClass = ConstructorHelpers::FClassFinder<UUserWidget>(*HUD_WIDGET_PATH).Class;
	if (!DeathClass) DeathClass = ConstructorHelpers::FClassFinder<UUserWidget>(*DEATH_WIDGET_PATH).Class;
	if (!PauseClass) PauseClass = ConstructorHelpers::FClassFinder<UUserWidget>(*PAUSE_WIDGET_PATH).Class;
}

void AInGameHUD::SetWidgetVisibility(int32 Flags)
{

	const EWidgetVisibility CharacterFlags =
		static_cast<EWidgetVisibility>(Flags);

	if (EnumHasAnyFlags(CharacterFlags, EWidgetVisibility::Hud))
		if (HUDWidget) HUDWidget->SetVisibility(ESlateVisibility::Visible);
	else if (!EnumHasAnyFlags(CharacterFlags, EWidgetVisibility::Hud))
		if (HUDWidget) HUDWidget->SetVisibility(ESlateVisibility::Hidden);

	
	if (EnumHasAnyFlags(CharacterFlags, EWidgetVisibility::Death))
		if (DeathWidget) DeathWidget->SetVisibility(ESlateVisibility::Visible);
	else if (!EnumHasAnyFlags(CharacterFlags, EWidgetVisibility::Death))
		if (DeathWidget) DeathWidget->SetVisibility(ESlateVisibility::Hidden);
	
	
	if (EnumHasAnyFlags(CharacterFlags, EWidgetVisibility::Pause))
		if (PauseWidget) PauseWidget->SetVisibility(ESlateVisibility::Visible);
	else if (!EnumHasAnyFlags(CharacterFlags, EWidgetVisibility::Pause))
		if (PauseWidget) PauseWidget->SetVisibility(ESlateVisibility::Hidden);
}

void AInGameHUD::BeginPlay()
{
	if (HUDClass)
	{
		if (HUDWidget = CreateWidget<UHUDWidget>(GetWorld(), HUDClass); HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}


	if (DeathClass)
	{
		if (DeathWidget = CreateWidget<UDeathWidget>(GetWorld(), DeathClass); DeathWidget)
		{
			DeathWidget->AddToViewport();
		}
	}


	if (PauseClass)
	{
		if (PauseWidget = CreateWidget<UPauseMenuWidget>(GetWorld(), PauseClass); PauseWidget)
		{
			PauseWidget->AddToViewport();
		}
	}
}
