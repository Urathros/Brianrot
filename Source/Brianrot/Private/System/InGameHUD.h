// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "InGameHUD.generated.h"

UENUM(meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EWidgetVisibility : uint8
{
	None = 0 UMETA(Hidden),
	Hud = 1 << 0,
	Death = 1 << 1,
	Pause = 1 << 2,
};
ENUM_CLASS_FLAGS(EWidgetVisibility);

/**
 * 
 */
UCLASS()
class AInGameHUD : public AHUD
{
	GENERATED_BODY()
public:
	AInGameHUD();

	UFUNCTION(BlueprintCallable, Category = "GUI")
	void SetWidgetVisibility( UPARAM(meta = (Bitmask, BitmaskEnum = "EWidgetVisibility"))
							  int32 Flags );


	void SetLifeFull();
	void SetLifeHalf();
	void SetLifeLow();

	virtual void BeginPlay() override;

private:
	static const FString HUD_WIDGET_PATH;
	static const FString DEATH_WIDGET_PATH;
	static const FString PAUSE_WIDGET_PATH;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly,
		meta = (DisplayName = "HUD Class", Category = "GUI", AllowPrivateAccess = "true"))
	TSubclassOf<class UUserWidget> HUDClass = nullptr;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly,
		meta = (DisplayName = "Death Class", Category = "GUI", AllowPrivateAccess = "true"))
	TSubclassOf<class UUserWidget> DeathClass = nullptr;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly,
		meta = (DisplayName = "Pause Class", Category = "GUI", AllowPrivateAccess = "true"))
	TSubclassOf<class UUserWidget> PauseClass = nullptr;


	class BRIANROT_API UHUDWidget* HUDWidget = nullptr;
	class BRIANROT_API UDeathWidget* DeathWidget = nullptr;
	class BRIANROT_API UPauseMenuWidget* PauseWidget = nullptr;
	
};
