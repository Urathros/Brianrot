// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HovertankMovementComponent.generated.h"

/**
 * 
 */
UCLASS()
class BRIANROT_API UHovertankMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
public:
	UHovertankMovementComponent();

private:
    void ConstrainHorizontal();

public:

    virtual void PhysWalking( float DeltaTime, int32 Iterations ) override;

    virtual void PhysFalling( float DeltaTime, int32 Iterations ) override;

    virtual void OnMovementUpdated( float DeltaSeconds, const FVector& OldLocation, const FVector& OldVelocity ) override;
private:
    UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
		       meta = ( DisplayName = "Speed", Category = "Movement", AllowPrivateAccess = "true" ) )
        float MoveSpeed = 900.0f;
        
    UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
		       meta = ( DisplayName = "Air Control Strength", Category = "Movement", AllowPrivateAccess = "true" ) )
        float AirControlStrength = 0.65f;

    UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
		       meta = ( DisplayName = "Acceleration Rate", Category = "Movement", AllowPrivateAccess = "true" ) )
    float AccelerationRate = 3000.0f;

    UPROPERTY( BlueprintReadWrite, EditDefaultsOnly,
		       meta = ( DisplayName = "Braking Rate", Category = "Movement", AllowPrivateAccess = "true" ) )
    float BrakingRate = 4000.0f;
};
