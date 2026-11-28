// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HUDWidget.generated.h"

class UImage;

/**
 * 
 */
UCLASS()
class BRIANROT_API UHUDWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UHUDWidget(const FObjectInitializer& ObjectInitializer);

	void SetLifeFull();
	void SetLifeHalf();
	void SetLifeLow();

private:
	UPROPERTY( EditAnywhere, BlueprintReadWrite, 
			   meta = (DisplayName = "Life1", BindWidget, AllowPrivateAccess = "true"))
		TObjectPtr<UImage> Life1 = nullptr;

		
	UPROPERTY( EditAnywhere, BlueprintReadWrite, 
			   meta = (DisplayName = "LifeFull", Category = "Assets", AllowPrivateAccess = "true"))
		TObjectPtr<UTexture2D> LifeFull = nullptr;

		
	UPROPERTY( EditAnywhere, BlueprintReadWrite, 
			   meta = (DisplayName = "LifeFull", Category = "Assets", AllowPrivateAccess = "true"))
		TObjectPtr<UTexture2D> LifeHalf = nullptr;

	
	UPROPERTY( EditAnywhere, BlueprintReadWrite, 
			   meta = (DisplayName = "LifeFull", Category = "Assets", AllowPrivateAccess = "true"))
		TObjectPtr<UTexture2D> LifeLow = nullptr;
};
