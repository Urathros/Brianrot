// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BulletActor.generated.h"

class USphereComponent;

UCLASS()
class BRIANROT_API ABulletActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABulletActor();

	UFUNCTION(BlueprintCallable, Category = "Collision")
		void HandleCollision( UPrimitiveComponent* OverlappedComponent,
							  AActor* OtherActor,
							  UPrimitiveComponent* OtherComp,
							  int32 OtherBodyIndex,
							  bool bFromSweep,
							  const FHitResult& SweepResult );

	

	UFUNCTION(BlueprintCallable)
		void SetDirection(FVector a_Dir);

		
	UFUNCTION(BlueprintCallable)
		void SetSpeed(float a_Speed);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	static const FString COLLISION_NAME;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Root", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr< USceneComponent> Root = nullptr;

	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "Collision", Category = "Component", AllowPrivateAccess = "true" ) )
		TObjectPtr<USphereComponent> Collision = nullptr;

	UPROPERTY( BlueprintReadWrite, EditAnywhere,
			   meta = (DisplayName = "Direction", Category = "Movement", AllowPrivateAccess = "true"))
		FVector Direction = FVector::ZeroVector;

	UPROPERTY( BlueprintReadWrite, EditAnywhere,
			   meta = (DisplayName = "Speed", Category = "Movement", ClampMin = "0", ClampMax = "3", AllowPrivateAccess = "true"))
		float Speed = 0.0f;
};
