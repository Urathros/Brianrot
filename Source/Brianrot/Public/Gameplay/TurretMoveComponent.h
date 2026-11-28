// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TurretMoveComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BRIANROT_API UTurretMoveComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTurretMoveComponent();

	auto SetPlayerController(TObjectPtr<APlayerController> a_PC) -> UTurretMoveComponent&;
	auto SetRootComponent(TObjectPtr<USceneComponent> a_RootComp) -> UTurretMoveComponent&;
	auto SetMeshComponent(TObjectPtr<UStaticMeshComponent> a_TurretMeshComp) -> UTurretMoveComponent&;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Player Controller", Category = "System", AllowPrivateAccess = "true" ) )
		TObjectPtr<APlayerController> PC = nullptr;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Turret Mesh", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<UStaticMeshComponent> TurretMeshComp = nullptr;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Root", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<USceneComponent> RootComp = nullptr;
	
	FVector MouseWorldLocation;
	FVector MouseWorldDirection;
	FVector AimDirection;
	FRotator AimRotation;

	UPROPERTY(EditAnywhere, Category = "Turret")
	float FixedYawDeg = 90.0f;
	 
	UPROPERTY(EditAnywhere, Category = "Turret")
	float FixedPitchDeg = 0.0f;
	 
	private:
	float SmoothedRollDeg = 0.0f;
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Last Mouse Position", Category = "Computing", AllowPrivateAccess = "true" ) )
	FVector2D LastMousePosition = FVector2D::ZeroVector;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Has Last Mouse Position", Category = "Computing", AllowPrivateAccess = "true" ) )
		bool bHasLastMousePosition = false;

	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Current Roll Degree", Category = "Computing", AllowPrivateAccess = "true" ) )
		float CurrentRollDeg = 0.0f;
	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Mouse X", Category = "Computing", AllowPrivateAccess = "true" ) )
		float MouseX = 0.0f; 
	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Mouse Y", Category = "Computing", AllowPrivateAccess = "true" ) )
		float MouseY = 0.0f;
	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Interpreter Speed", Category = "Computing", AllowPrivateAccess = "true" ) )
		float InterpSpeed = 2.0f;
	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Rotation Speed", Category = "Computing", AllowPrivateAccess = "true" ) )
		float RotationSpeed = 0.2f;
	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Min Rotation Limit", Category = "Computing", AllowPrivateAccess = "true" ) )
		float MinRotaLimit = -75.0f;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = (DisplayName = "Max Rotation Limit", Category = "Computing", AllowPrivateAccess = "true" ) )
		float MaxRotaLimit = 75.0f;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Aim Rotation Offset", Category = "Computing", AllowPrivateAccess = "true" ) )
		float AimRotationOffset = 0.0f;
};
