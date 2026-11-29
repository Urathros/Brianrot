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
#include "Gameplay/TurretMoveComponent.h"
#include "Components/SphereComponent.h"
#include "Components/CapsuleComponent.h"
#include "Gameplay/EnemyActor.h"
#include "System/InGameHUD.h"


const FString AHovertankCharacter::TURRET_MESH_COMP_NAME = FString(TEXT("Turret Mesh"));

// Sets default values
AHovertankCharacter::AHovertankCharacter(const FObjectInitializer& ObjectInitializer)
	: Super( ObjectInitializer.SetDefaultSubobjectClass< UHovertankMovementComponent>(AHovertankCharacter::CharacterMovementComponentName) )

{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->SetCapsuleSize(
		50.0f,  // Radius
		50.0f  // Half Height
	);


	ChassisMoveComp = GetHoverMovementComponent();
	if (!ChassisMoveComp) return;
	

    // Don't rotate character automatically
    bUseControllerRotationYaw = false;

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

	LeftMuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("Left Muzzle Point"));


	if (!LeftMuzzlePoint)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Left Muzzle Point Component couldn't load!"));
		return;
	}

	LeftMuzzlePoint->SetupAttachment(TurretMeshComp);

	RightMuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("Right Muzzle Point"));


	if (!RightMuzzlePoint)
	{
		UE_LOG(LogTemp, Error,
			TEXT("Right Muzzle Point Component couldn't load!"));
		return;
	}

	RightMuzzlePoint->SetupAttachment(TurretMeshComp);

	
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

	if (!TurretMoveComp) TurretMoveComp = CreateDefaultSubobject<UTurretMoveComponent>(TEXT("Turret Movement"));
	if (!TurretMoveComp)
	{
		UE_LOG(LogTemp, Error, TEXT("Turret Movement Component couldn't load!"));
		return;
	}
	TurretMoveComp->SetRootComponent(RootComponent);

	if (!Collision) Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	if(!Collision)
	{
		UE_LOG(LogTemp, Error, TEXT("Collider couldn't load!"));
		return;
	}
	Collision->SetupAttachment(RootComponent);
	Collision->SetSphereRadius(50.0f);
	Collision->OnComponentBeginOverlap.AddDynamic(this, &AHovertankCharacter::HandleCollision);
}

void AHovertankCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	auto ChassisMeshComp = GetMesh();

	if (ChassisMeshAsset && ChassisMeshComp) ChassisMeshComp->SetSkeletalMesh(ChassisMeshAsset);

	if (TurretMeshAsset && TurretMeshComp) TurretMeshComp->SetStaticMesh(TurretMeshAsset);

	if (TurretMoveComp && TurretMeshComp) TurretMoveComp->SetMeshComponent(TurretMeshComp);
}

void AHovertankCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (!PC) PC = GetController<APlayerController>();
	if (TurretMoveComp && PC) TurretMoveComp->SetPlayerController(PC);
}


void AHovertankCharacter::SpawnBullet(TObjectPtr < USceneComponent> MuzzlePoint)
{
	auto Dir = MuzzlePoint->GetComponentQuat().RotateVector(MuzzleLocalBarrelDir);
	Dir.X = 0.0f;
	Dir = Dir.GetSafeNormal();

	auto SpawnParams = FActorSpawnParameters();
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;

	auto SpawnTransform = MuzzlePoint->GetComponentTransform();
	const auto RollFix = FQuat(FVector::ForwardVector, FMath::DegreesToRadians(90.0f));
	SpawnTransform.SetRotation(SpawnTransform.GetRotation() * RollFix);
	SpawnTransform.SetScale3D(FVector::OneVector);

	if (auto* Bullet = GetWorld()->SpawnActor<ABulletActor>(BulletAsset, SpawnTransform, SpawnParams))
	{
		Bullet->SetDirection(Dir);
		Bullet->SetSpeed(1000.0f);

		UE_LOG(LogTemp, Warning, TEXT("Dir: %s"), *Dir.ToString());
	}
}

void AHovertankCharacter::HandleMovingRight(const float Value)
{
	AddMovementInput(FVector::RightVector, Value);
}

void AHovertankCharacter::HandleMovingLeft(const float Value)
{
	HandleMovingRight(-Value);
}

void AHovertankCharacter::HandleJumpStarting()
{
	Jump();
}

void AHovertankCharacter::HandleJumpStopping()
{
	StopJumping();
}


void AHovertankCharacter::HandleShooting()
{
	if (!GetWorld() || !BulletAsset || !LeftMuzzlePoint)
		return;

	SpawnBullet(LeftMuzzlePoint);
	SpawnBullet(RightMuzzlePoint);
}


void AHovertankCharacter::HandleCollision(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->IsA<AEnemyActor>())
		if (auto* enemy = Cast<AEnemyActor>(OtherActor); enemy) RemoveHealth(enemy->GetCollisionDamage());
}


UHovertankMovementComponent* AHovertankCharacter::GetHoverMovementComponent() const
{
	auto* moveComp = GetCharacterMovement();
	return (moveComp->IsA<UHovertankMovementComponent>()) ? Cast<UHovertankMovementComponent>(moveComp): nullptr;
}

const int AHovertankCharacter::GetHealth() const
{
	return Health;
}

void AHovertankCharacter::SetHealth(const int a_Health)
{
	Health = a_Health;
	if (Health <= 0) GameOver();
	else if (Health >= 3) HUD->SetLifeFull();
	else if (Health >= 2) HUD->SetLifeHalf();
	else if (Health >= 1) HUD->SetLifeLow();
}

void AHovertankCharacter::AddHealth(const int a_Health)
{
	Health += a_Health;
	if (Health <= 0) GameOver();
	else if (Health >= 3) HUD->SetLifeFull();
	else if (Health >= 2) HUD->SetLifeHalf();
	else if (Health >= 1) HUD->SetLifeLow();
}

void AHovertankCharacter::RemoveHealth(const int a_Health)
{
	Health -= a_Health;
	if (Health <= 0) GameOver();
	else if (Health >= 3) HUD->SetLifeFull();
	else if (Health >= 2) HUD->SetLifeHalf();
	else if (Health >= 1) HUD->SetLifeLow();
}

void AHovertankCharacter::GameOver()
{
	UE_LOG(LogTemp, Warning, TEXT("Game Over!"));
	OnDeath.Broadcast();
	// Physics Collision Local
}


// Called when the game starts or when spawned
void AHovertankCharacter::BeginPlay()
{
	Super::BeginPlay();


	if (const auto gameHUD = UGameplayStatics::GetPlayerController(this, 0)->GetHUD(); !HUD && gameHUD->IsA<AInGameHUD>()) HUD = Cast<AInGameHUD>(gameHUD);

	if (LeftMuzzlePoint)
	{
		MuzzleLocalBarrelDir = LeftMuzzlePoint->GetComponentQuat().UnrotateVector(FVector::UpVector);
	}

	SetHealth(3);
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

	PlayerInputComponent->BindKey(EKeys::LeftMouseButton, IE_Released, this, &AHovertankCharacter::HandleShooting);

}

