// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/TurretMoveComponent.h"

// Sets default values for this component's properties
UTurretMoveComponent::UTurretMoveComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

auto UTurretMoveComponent::SetPlayerController(TObjectPtr<APlayerController> a_PC) -> UTurretMoveComponent&
{
	if (!a_PC) return  *this;
	PC = a_PC;
	return *this;
}

auto UTurretMoveComponent::SetRootComponent(TObjectPtr<USceneComponent> a_RootComp) -> UTurretMoveComponent&
{
	if (!a_RootComp) return  *this;
	RootComp = a_RootComp;
	return *this;
}

auto UTurretMoveComponent::SetMeshComponent(TObjectPtr<UStaticMeshComponent> a_TurretMeshComp) -> UTurretMoveComponent&
{
	if (!a_TurretMeshComp) return  *this;
	TurretMeshComp = a_TurretMeshComp;
	return *this;
}


// Called when the game starts
void UTurretMoveComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UTurretMoveComponent::TickComponent( float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction )
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!PC || !TurretMeshComp || !RootComp) return;


    if (!PC->GetMousePosition(MouseX, MouseY)) return;

    const auto CurrentMousePosition = FVector2D(MouseX, MouseY);

    if (!bHasLastMousePosition)
    {
        LastMousePosition = CurrentMousePosition;
        bHasLastMousePosition = true;
        return;
    }

    const auto MouseDelta = CurrentMousePosition - LastMousePosition;

    LastMousePosition = CurrentMousePosition;

    CurrentRollDeg += MouseDelta.X * RotationSpeed;

    CurrentRollDeg = FMath::Clamp(
        CurrentRollDeg,
        MinRotaLimit,
        MaxRotaLimit
    );

	const float TargetRollDeg = CurrentRollDeg + AimRotationOffset;

	SmoothedRollDeg = FMath::FInterpTo(
		SmoothedRollDeg,
		TargetRollDeg,
		DeltaTime,
		InterpSpeed
	);

	AimRotation = FRotator(00.0f, 0.0f, SmoothedRollDeg);

	TurretMeshComp->SetWorldRotation(AimRotation);

}