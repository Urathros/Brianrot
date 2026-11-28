// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HovertankCharacter.generated.h"

class BRIANROT_API ABulletActor;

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
	static const FString TURRET_MESH_COMP_NAME;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Chassis Mesh", Category = "Asset", AllowPrivateAccess = "true" ) )
		TObjectPtr<USkeletalMesh> ChassisMeshAsset = nullptr;

	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Turret Mesh", Category = "Asset", AllowPrivateAccess = "true" ) )
		TObjectPtr<UStaticMesh> TurretMeshAsset = nullptr;

		
	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Bullet", Category = "Asset", AllowPrivateAccess = "true" ) )
		TSubclassOf<ABulletActor> BulletAsset = nullptr;

	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Turret Mesh", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<UStaticMeshComponent> TurretMeshComp = nullptr;
};
