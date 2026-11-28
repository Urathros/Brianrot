// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemyActor.generated.h"

UCLASS()
class BRIANROT_API AEnemyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemyActor();

	UFUNCTION(BlueprintCallable, Category = "Stats")
		int GetCollisionDamage() const;

	UFUNCTION(BlueprintCallable, Category="Stats")
		void SetCollisionDamage(const int a_Dmg);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
			   meta = ( DisplayName = "CollisionDamage", Category = "Stats", AllowPrivateAccess = "true" ) )
	int CollisionDamage = 0;
};
