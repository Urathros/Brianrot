// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HovertankCharacter.generated.h"

UCLASS()
class AHovertankCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AHovertankCharacter();

	void OnConstruction(const FTransform& Transform) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Chassis Mesh Asset", Category = "Asset", AllowPrivateAccess = "true" ) )
		TObjectPtr<USkeletalMesh> ChassisMeshAsset = nullptr;

	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Turret Mesh Asset", Category = "Asset", AllowPrivateAccess = "true" ) )
		TObjectPtr<UStaticMesh> TurretMeshAsset = nullptr;
};
