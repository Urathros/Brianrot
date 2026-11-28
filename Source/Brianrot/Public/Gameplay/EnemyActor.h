// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemyActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnemyDeath);

UCLASS()
class BRIANROT_API AEnemyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemyActor();

private:
	void Finalize();

public:
	UFUNCTION(BlueprintCallable, Category = "Stats")
		int GetCollisionDamage() const;

	UFUNCTION(BlueprintCallable, Category="Stats")
		void SetCollisionDamage(const int a_Dmg);

	UFUNCTION(BlueprintCallable)
		const int GetHealth() const;

	UFUNCTION(BlueprintCallable)
		void SetHealth(const int a_Health);

	

	UFUNCTION(BlueprintCallable)
		void AddHealth(const int a_Health);

	UFUNCTION(BlueprintCallable)
		void RemoveHealth(const int a_Health);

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

	

	UPROPERTY( BlueprintReadWrite, EditAnywhere,
			   meta = (DisplayName = "Health", Category = "Stats", ClampMin = "0", AllowPrivateAccess = "true"))
	int Health = 0;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnEnemyDeath OnDeath;

};
