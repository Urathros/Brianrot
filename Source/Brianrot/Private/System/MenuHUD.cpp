// Fill out your copyright notice in the Description page of Project Settings.


#include "System/MenuHUD.h"
#include "UI/MainMenuWidget.h"

const FString AMenuHUD::MENU_WIDGET_PATH = FString(TEXT("WidgetBlueprint'/Game/BlueprintsTanja/Widgets/WBP_MainMenu'"));

AMenuHUD::AMenuHUD()
{
	if (!MenuClass) MenuClass = ConstructorHelpers::FClassFinder<UUserWidget>(*MENU_WIDGET_PATH).Class;
}

void AMenuHUD::BeginPlay()
{
	if (MenuClass)
	{
		if (MenuWidget = CreateWidget<UMainMenuWidget>(GetWorld(), MenuClass); MenuWidget)
		{
			MenuWidget->AddToViewport();
		}
	}
}
