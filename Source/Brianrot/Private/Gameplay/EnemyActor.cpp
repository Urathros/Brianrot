// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/EnemyActor.h"

// Sets default values
AEnemyActor::AEnemyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void AEnemyActor::Finalize()
{
	OnDeath.Broadcast();
	Destroy();
}

int AEnemyActor::GetCollisionDamage(void) const
{
	return CollisionDamage;
}

void AEnemyActor::SetCollisionDamage(const int a_Dmg) 
{
	CollisionDamage = a_Dmg;
}

const int AEnemyActor::GetHealth() const
{
	return Health;
}

void AEnemyActor::SetHealth(const int a_Health)
{
	Health = a_Health;
	if (Health <= 0) Finalize();
}

void AEnemyActor::AddHealth(const int a_Health)
{
	Health += a_Health;
}

void AEnemyActor::RemoveHealth(const int a_Health)
{
	Health -= a_Health;
	if (Health <= 0) Finalize();
}

// Called when the game starts or when spawned
void AEnemyActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEnemyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

