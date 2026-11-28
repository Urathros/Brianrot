// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CoreBlueprintFunctionLibrary.generated.h"

enum class GamePhase : uint8;

/**
 * 
 */
UCLASS()
class BRIANROT_API UCoreBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
		// Get Pause of GameManager
	UFUNCTION( BlueprintCallable, 
			   meta = ( DisplayName = "Get Paused", Category = "System" ) )
		static const bool GetPaused( const UObject* a_GameObject );

	// Set Pause of GameManager
	UFUNCTION( BlueprintCallable, 
			   meta = ( DisplayName = "Set Paused", Category = "System" ) )
		static void SetPaused(  const bool a_bPause, 
								const UObject* a_GameObject );

	
	// Get Score of GameManager
	UFUNCTION( BlueprintCallable, 
			   meta = ( DisplayName = "Get Score", Category = "System" ) )
		static const int GetScore( const UObject* a_GameObject );

	// Set Score of GameManager
	UFUNCTION( BlueprintCallable, 
			   meta = ( DisplayName = "Set Score", Category = "System" ) )
		static void SetScore(  const int a_Score,
							   const UObject* a_GameObject );

	

	// Add Score of GameManager
	UFUNCTION( BlueprintCallable, 
			   meta = ( DisplayName = "Add Score", Category = "System" ) )
		static void AddScore(  const int a_Score,
							   const UObject* a_GameObject );

	
	// Remove Score of GameManager
	UFUNCTION( BlueprintCallable, 
			   meta = ( DisplayName = "Remove Score", Category = "System" ) )
		static void RemoveScore(  const int a_Score,
								  const UObject* a_GameObject );

	
	
	// Get Score of GameManager
	UFUNCTION( BlueprintCallable, 
			   meta = ( DisplayName = "Get Phase", Category = "System" ) )
		static const GamePhase GetPhase( const UObject* a_GameObject );

	// Set Score of GameManager
	UFUNCTION( BlueprintCallable, 
			   meta = ( DisplayName = "Set Phase", Category = "System" ) )
		static void SetPhase(  const GamePhase a_Phase,
							   const UObject* a_GameObject );
	
};
