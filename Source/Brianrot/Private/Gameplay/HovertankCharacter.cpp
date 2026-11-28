// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/HovertankCharacter.h"
#include "BulletActor.h"
#include <Kismet/GameplayStatics.h>
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Gameplay/HovertankMovementComponent.h"


const FString AHovertankCharacter::TURRET_MESH_COMP_NAME = FString(TEXT("Turret Mesh"));

// Sets default values
AHovertankCharacter::AHovertankCharacter(const FObjectInitializer& ObjectInitializer)
	: Super( ObjectInitializer.SetDefaultSubobjectClass< UHovertankMovementComponent>(AHovertankCharacter::CharacterMovementComponentName) )

{
	PrimaryActorTick.bCanEverTick = true;

	auto* moveComp = GetHoverMovementComponent();
	if (!moveComp) return;
	// 2D Side Scroller Constraint
	moveComp->bConstrainToPlane = true;

    // Constrain movement to X/Z plane
	moveComp->SetPlaneConstraintNormal(
        FVector(0.0f, 1.0f, 0.0f)
    );

    // Don't rotate character automatically
    bUseControllerRotationYaw = false;

	moveComp->bOrientRotationToMovement = false;
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	//PrimaryActorTick.bCanEverTick = true;

	if (!TurretMeshComp) TurretMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(*TURRET_MESH_COMP_NAME);

	if (!TurretMeshComp)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Turret Mesh Component couldn't load!"));
		return;
	}

	TurretMeshComp->SetupAttachment(GetMesh());

	
	if(!CameraBoom) CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	if (!CameraBoom)
	{
		UE_LOG(LogTemp, Error, TEXT("Camera Boom Component couldn't load!"));
		return;
	}
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->SocketOffset = FVector::ZeroVector;
	CameraBoom->TargetOffset = FVector::ZeroVector;


	if (!FollowCamera) FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));

	if (!FollowCamera)
	{
		UE_LOG(LogTemp, Error, TEXT("Follow Camera Component couldn't load!"));
		return;
	}
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

}

void AHovertankCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	auto ChassisMeshComp = GetMesh();

	if (ChassisMeshAsset && ChassisMeshComp) ChassisMeshComp->SetSkeletalMesh(ChassisMeshAsset);

	if (TurretMeshAsset && TurretMeshComp) TurretMeshComp->SetStaticMesh(TurretMeshAsset);
}

void AHovertankCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (!PC) PC = GetController<APlayerController>();
}

void AHovertankCharacter::HandleMovingRight(const float Value)
{
	UE_LOG(LogTemp, Warning, TEXT("Hovertank moves right! %f"), Value);
}

void AHovertankCharacter::HandleMovingLeft(const float Value)
{
	UE_LOG(LogTemp, Warning, TEXT("Hovertank moves left! %f"), Value);
	HandleMovingRight(-Value);
}

void AHovertankCharacter::HandleJumpStarting()
{
	UE_LOG(LogTemp, Warning, TEXT("Hovertank start jumping!"));
}

void AHovertankCharacter::HandleJumpStopping()
{
	UE_LOG(LogTemp, Warning, TEXT("Hovertank ends jumping!"));
}

UHovertankMovementComponent* AHovertankCharacter::GetHoverMovementComponent() const
{
	auto* moveComp = GetCharacterMovement();
	return (moveComp->IsA<UHovertankMovementComponent>()) ? Cast<UHovertankMovementComponent>(moveComp): nullptr;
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

	if (!PC) return;

	 Steer = 0.f;
	if (PC->IsInputKeyDown(EKeys::D) || PC->IsInputKeyDown(EKeys::Right)) Steer += 1.f;
	if (PC->IsInputKeyDown(EKeys::A) || PC->IsInputKeyDown(EKeys::Left))  Steer -= 1.f;

	if (!FMath::IsNearlyZero(Steer))    HandleMovingRight(Steer);
}

// Called to bind functionality to input
void AHovertankCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (!PlayerInputComponent) return;
	PlayerInputComponent->BindKey(EKeys::SpaceBar, IE_Pressed, this, &AHovertankCharacter::HandleJumpStarting);
	PlayerInputComponent->BindKey(EKeys::W, IE_Pressed, this, &AHovertankCharacter::HandleJumpStarting);
	PlayerInputComponent->BindKey(EKeys::Up, IE_Pressed, this, &AHovertankCharacter::HandleJumpStarting);

	PlayerInputComponent->BindKey(EKeys::SpaceBar, IE_Released, this, &AHovertankCharacter::HandleJumpStopping);
	PlayerInputComponent->BindKey(EKeys::W, IE_Released, this, &AHovertankCharacter::HandleJumpStopping);
	PlayerInputComponent->BindKey(EKeys::Up, IE_Released, this, &AHovertankCharacter::HandleJumpStopping);

}

