// Fill out your copyright notice in the Description page of Project Settings.


#include "Gameplay/HovertankMovementComponent.h"
#include "Gameplay/TurretMoveComponent.h"

UHovertankMovementComponent::UHovertankMovementComponent()
{
    MaxWalkSpeed = MoveSpeed;

    JumpZVelocity = 900.0f;
    GravityScale = 2.0f;

    AirControl = AirControlStrength;

    GroundFriction = 8.0f;
    BrakingDecelerationWalking = BrakingRate;


    bConstrainToPlane = true;

    SetPlaneConstraintNormal( FVector::ForwardVector );
    //SetPlaneConstraintOrigin(FVector::ZeroVector);

    bOrientRotationToMovement = false;
}

void UHovertankMovementComponent::ConstrainHorizontal()
{
    if (!UpdatedComponent) return;

    FVector Location = UpdatedComponent->GetComponentLocation();

    Location.X = 0.0f;

    UpdatedComponent->SetWorldLocation( Location, false, nullptr, ETeleportType::TeleportPhysics );

    Velocity.X = 0.0f;
}

void UHovertankMovementComponent::PhysWalking(float DeltaTime, int32 Iterations)
{
    MaxWalkSpeed = MoveSpeed;

    Super::PhysWalking(DeltaTime, Iterations);

    ConstrainHorizontal();
}

void UHovertankMovementComponent::PhysFalling(float DeltaTime, int32 Iterations)
{
    Super::PhysFalling(DeltaTime, Iterations);

    ConstrainHorizontal();
}

void UHovertankMovementComponent::OnMovementUpdated(float DeltaSeconds, const FVector& OldLocation, const FVector& OldVelocity)
{
    Super::OnMovementUpdated( DeltaSeconds, OldLocation, OldVelocity );

    ConstrainHorizontal();
}
