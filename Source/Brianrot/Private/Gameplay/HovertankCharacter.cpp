// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/HovertankCharacter.h"

// Sets default values
AHovertankCharacter::AHovertankCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void AHovertankCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (ChassisMeshAsset) GetMesh()->SetSkeletalMesh(ChassisMeshAsset);
}

// Called when the game starts or when spawned
void AHovertankCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHovertankCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AHovertankCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

