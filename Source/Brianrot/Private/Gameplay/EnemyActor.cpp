// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/EnemyActor.h"

// Sets default values
AEnemyActor::AEnemyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

int AEnemyActor::GetCollisionDamage(void) const
{
	return CollisionDamage;
}

void AEnemyActor::SetCollisionDamage(const int a_Dmg) 
{
	CollisionDamage = a_Dmg;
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

