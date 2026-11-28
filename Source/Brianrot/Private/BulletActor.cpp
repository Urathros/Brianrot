// Fill out your copyright notice in the Description page of Project Settings.


#include "BulletActor.h"
#include <Components/SphereComponent.h>
#include "Gameplay/HovertankCharacter.h"
#include "Gameplay/EnemyActor.h"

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

	Collision->OnComponentBeginOverlap.AddDynamic(this, &ABulletActor::HandleCollision);

}


void ABulletActor::HandleCollision(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->IsA<AEnemyActor>())
	{
		if (auto* enemy = Cast<AEnemyActor>(OtherActor); enemy) enemy->RemoveHealth(1);
	}
	else if (!OtherActor->IsA<AHovertankCharacter>() && !OtherActor->IsA<ABulletActor>())
	{
		Destroy();
	}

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

