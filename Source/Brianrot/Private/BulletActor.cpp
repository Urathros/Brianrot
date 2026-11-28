// Fill out your copyright notice in the Description page of Project Settings.


#include "BulletActor.h"
#include <Components/SphereComponent.h>

const FString ABulletActor::COLLISION_NAME = FString(TEXT("Collision"));

// Sets default values
ABulletActor::ABulletActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	if (!Collision) Collision = CreateDefaultSubobject<USphereComponent>(*COLLISION_NAME);
	if (!Collision)
	{
		UE_LOG(LogTemp, Error, TEXT("Bullet Collision Component couldn't load!"));
		return;
	}

	Collision->SetupAttachment(Root);

}

void ABulletActor::SetDirection(FVector a_Dir)
{
	a_Dir.X = 0.0f;
	Direction = a_Dir.GetSafeNormal();
}

void ABulletActor::SetSpeed(float a_Speed)
{
	Speed = a_Speed;
}

// Called when the game starts or when spawned
void ABulletActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABulletActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SetActorLocation(GetActorLocation() + (Direction * Speed * DeltaTime));
}

