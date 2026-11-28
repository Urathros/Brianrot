// Fill out your copyright notice in the Description page of Project Settings.


#include "System/InGameHUD.h"
#include "UI/HUDWidget.h"
#include "UI/DeathWidget.h"
#include "UI/PauseMenuWidget.h"

const FString AInGameHUD::HUD_WIDGET_PATH = FString(TEXT("WidgetBlueprint'/Game/BlueprintsTanja/Widgets/WBP_HUD'"));
const FString AInGameHUD::DEATH_WIDGET_PATH = FString(TEXT("WidgetBlueprint'/Game/BlueprintsTanja/Widgets/WBP_Death'"));
const FString AInGameHUD::PAUSE_WIDGET_PATH = FString(TEXT("WidgetBlueprint'/Game/BlueprintsTanja/Widgets/WBP_PauseMenu'"));

AInGameHUD::AInGameHUD()
{
	if (!HUDClass) HUDClass = ConstructorHelpers::FClassFinder<UUserWidget>(*HUD_WIDGET_PATH).Class;
	if (!DeathClass) DeathClass = ConstructorHelpers::FClassFinder<UUserWidget>(*DEATH_WIDGET_PATH).Class;
	if (!PauseClass) PauseClass = ConstructorHelpers::FClassFinder<UUserWidget>(*PAUSE_WIDGET_PATH).Class;
}

void AInGameHUD::SetLifeFull()
{
	if (HUDWidget) HUDWidget->SetLifeFull();
}

void AInGameHUD::SetLifeHalf()
{
	if (HUDWidget) HUDWidget->SetLifeHalf();
}

void AInGameHUD::SetLifeLow()
{
	if (HUDWidget) HUDWidget->SetLifeLow();
}

void AInGameHUD::SetWidgetVisibility(int32 Flags)
{
	const EWidgetVisibility VisFlags = static_cast<EWidgetVisibility>(Flags);

	auto Apply = [VisFlags](UUserWidget* Widget, EWidgetVisibility Flag)
		{
			if (Widget)
				Widget->SetVisibility(EnumHasAnyFlags(VisFlags, Flag)
					? ESlateVisibility::Visible
					: ESlateVisibility::Hidden);
		};

	Apply(HUDWidget, EWidgetVisibility::Hud);
	Apply(DeathWidget, EWidgetVisibility::Death);
	Apply(PauseWidget, EWidgetVisibility::Pause);
}


void AInGameHUD::BeginPlay()
{
	if (HUDClass)
	{
		if (HUDWidget = CreateWidget<UHUDWidget>(GetWorld(), HUDClass); HUDWidget)
		{
			HUDWidget->AddToViewport();
			HUDWidget->SetVisibility(ESlateVisibility::Hidden);

		}
	}


	if (DeathClass)
	{
		if (DeathWidget = CreateWidget<UDeathWidget>(GetWorld(), DeathClass); DeathWidget)
		{
			DeathWidget->AddToViewport();
			DeathWidget->SetVisibility(ESlateVisibility::Hidden);
		}
	}


	if (PauseClass)
	{
		if (PauseWidget = CreateWidget<UPauseMenuWidget>(GetWorld(), PauseClass); PauseWidget)
		{
			PauseWidget->AddToViewport();
			PauseWidget->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}
