// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/HovertankCharacter.h"
#include "BulletActor.h"

const FString AHovertankCharacter::TURRET_MESH_COMP_NAME = FString(TEXT("Turret Mesh"));

// Sets default values
AHovertankCharacter::AHovertankCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	if (!TurretMeshComp) TurretMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(*TURRET_MESH_COMP_NAME);

	if (!TurretMeshComp)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Turret Mesh Component couldn't load!"));
		return;
	}

	TurretMeshComp->SetupAttachment(GetMesh());

}

void AHovertankCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	auto ChassisMeshComp = GetMesh();

	if (ChassisMeshAsset && ChassisMeshComp) ChassisMeshComp->SetSkeletalMesh(ChassisMeshAsset);

	if (TurretMeshAsset && TurretMeshComp) TurretMeshComp->SetStaticMesh(TurretMeshAsset);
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

