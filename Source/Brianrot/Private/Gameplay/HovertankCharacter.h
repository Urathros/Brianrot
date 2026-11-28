// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HovertankCharacter.generated.h"

class BRIANROT_API ABulletActor;
class USpringArmComponent;
class UCameraComponent;
class BRIANROT_API UHovertankMovementComponent;
class BRIANROT_API UTurretMoveComponent;


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDeath);

UCLASS()
class AHovertankCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AHovertankCharacter(const FObjectInitializer& ObjectInitializer);

	void OnConstruction(const FTransform& Transform) override;
	void NotifyControllerChanged() override;

private:

	void SpawnBullet(TObjectPtr < USceneComponent> MuzzlePoint);
public:

#pragma region InputCallbacks
	UFUNCTION(BlueprintCallable, Category = "Input")
		void HandleMovingRight(const float Value);

		
	UFUNCTION(BlueprintCallable, Category = "Input")
		void HandleMovingLeft(const float Value);

	UFUNCTION(BlueprintCallable, Category = "Input")
		void HandleJumpStarting();

	UFUNCTION(BlueprintCallable, Category = "Input")
		void HandleJumpStopping();


		UFUNCTION(BlueprintCallable, Category = "Input")
		void HandleShooting();

	UFUNCTION(BlueprintCallable, Category = "Collision")
		void HandleCollision( UPrimitiveComponent* OverlappedComponent,
							  AActor* OtherActor,
							  UPrimitiveComponent* OtherComp,
							  int32 OtherBodyIndex,
							  bool bFromSweep,
							  const FHitResult& SweepResult );
#pragma endregion

	UHovertankMovementComponent* GetHoverMovementComponent() const;

	UFUNCTION(BlueprintCallable)
		const int GetHealth() const;

	UFUNCTION(BlueprintCallable)
		void SetHealth(const int a_Health);

	

	UFUNCTION(BlueprintCallable)
		void AddHealth(const int a_Health);

	UFUNCTION(BlueprintCallable)
		void RemoveHealth(const int a_Health);

	UFUNCTION(BlueprintCallable)
		void GameOver();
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

private:
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Bullet", Category = "Asset", AllowPrivateAccess = "true" ) )
		TSubclassOf<ABulletActor> BulletAsset = nullptr;

	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Player Controller", Category = "System", AllowPrivateAccess = "true" ) )
		TObjectPtr<APlayerController> PC = nullptr;

	UPROPERTY( EditAnywhere, BlueprintReadWrite, 
			   meta = ( DisplayName = "HUD", AllowPrivateAccess = "true" ) )
		class AInGameHUD* HUD = nullptr;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Turret Mesh", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<UStaticMeshComponent> TurretMeshComp = nullptr;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Camera Boom", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<USpringArmComponent> CameraBoom = nullptr;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Follow Camera", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<UCameraComponent> FollowCamera = nullptr;

		

	UPROPERTY( EditAnywhere, BlueprintReadWrite,
			   meta = ( DisplayName = "Collision", Category = "Components", AllowPrivateAccess= true ) )
		class USphereComponent* Collision = nullptr;
		
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Chassis Movement", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<UHovertankMovementComponent> ChassisMoveComp = nullptr;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = (DisplayName = "Turret Movement", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<UTurretMoveComponent> TurretMoveComp = nullptr;


	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = (DisplayName = "Left Muzzle Point", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr < USceneComponent> LeftMuzzlePoint = nullptr;

	
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = (DisplayName = "Right Muzzle Point", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr < USceneComponent> RightMuzzlePoint = nullptr;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
		   meta = ( DisplayName = "Steer", Category = "Input", AllowPrivateAccess = "true" ) )
	float Steer = 0.f;

	UPROPERTY( BlueprintReadWrite, EditAnywhere,
			   meta = (DisplayName = "Health", Category = "Stats", ClampMin = "0", ClampMax = "3", AllowPrivateAccess = "true"))
	int Health = 0;

	FVector MuzzleLocalBarrelDir = FVector::UpVector;


	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnPlayerDeath OnDeath;
};
