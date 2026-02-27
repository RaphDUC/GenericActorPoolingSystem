// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PoolableInterface.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UPoolableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface that allows actors to react when they enter or leave the pool.
 * Implement this interface in your Blueprints (Projectiles, Enemies) to reset their state.
 */
class GENERICACTORPOOLINGSYSTEM_API IPoolableInterface
{
	GENERATED_BODY()
public:
	/**
	 * Called when the actor is taken out of the pool (Spawned/Reused).
	 * Use this to reset variables: set HP to max, reset velocity, restart particle systems.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Pooling")
	void OnActivateFromPool();

	/**
	 * Called when the actor is returned to the pool (Despawned).
	 * Use this to cleanup: stop audio, clear timers, reset material parameters.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Pooling")
	void OnDeactivateToPool();
};
