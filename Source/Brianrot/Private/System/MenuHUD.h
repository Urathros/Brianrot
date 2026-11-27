// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MenuHUD.generated.h"

/**
 * 
 */
UCLASS()
class AMenuHUD : public AHUD
{
	GENERATED_BODY()
public:
	AMenuHUD();
	virtual void BeginPlay() override;

private:
	static const FString MENU_WIDGET_PATH;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly, 
			   meta = (DisplayName = "Menu Class", Category = "GUI", AllowPrivateAccess = "true"))
		TSubclassOf<class UUserWidget> MenuClass = nullptr;
	
		
	class BRIANROT_API UMainMenuWidget* MenuWidget = nullptr;
};
