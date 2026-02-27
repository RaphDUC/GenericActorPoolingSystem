// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PoolManagerComponent.generated.h"

/**
 * Structure containing an array of actors for a specific object pool.
 */
USTRUCT(BlueprintType)
struct FPoolArray
{
	GENERATED_BODY()

	/** The list of inactive actors available for reuse. */
	UPROPERTY()
	TArray<AActor*> Actors;
};

/**
 * Component that manages object pooling to optimize performance.
 * Instead of spawning and destroying actors repeatedly (which is expensive),
 * this system recycles them.
 * 
 * It supports multiple types of pools simultaneously (e.g., Projectiles, Enemies, VFX).
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENERICACTORPOOLINGSYSTEM_API UPoolManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/** 
	 * The default actor class to pool (optional). 
	 * Useful if this manager is dedicated to a single type of object (e.g., a "BulletManager").
	 */
	UPROPERTY(EditAnywhere, Category = "Pooling")
	TSubclassOf<AActor> PooledClass;

	/** 
	 * The number of actors to create initially for the default pool. 
	 * Only used if PooledClass is set.
	 */
	UPROPERTY(EditAnywhere, Category = "Pooling")
	int32 InitialPoolSize = 20;

	/**
	 * Retrieves an actor from the pool.
	 * If the pool is empty, a new actor is created.
	 * 
	 * @param ClassToSpawn - The class of the actor you want.
	 * @param Location - The world location where the actor should appear.
	 * @param Rotation - The world rotation for the actor.
	 * @return A valid actor instance, ready to use.
	 */
	UFUNCTION(BlueprintCallable, Category = "Pooling")
	AActor* AcquireActor(TSubclassOf<AActor> ClassToSpawn, FVector Location, FRotator Rotation);

	/**
	 * Returns an actor to the pool.
	 * The actor will be deactivated, hidden, and stored for future use.
	 * 
	 * @param Actor - The actor to release.
	 */
	UFUNCTION(BlueprintCallable, Category = "Pooling")
	void ReleaseActor(AActor* Actor);

	/**
	 * Manually initializes a pool for a specific class with a given number of instances.
	 * Useful to "warm up" pools for enemies or VFX at the start of a level.
	 * 
	 * @param ClassToPool - The class to pre-spawn.
	 * @param Count - How many instances to create.
	 */
	UFUNCTION(BlueprintCallable, Category = "Pooling")
	void InitializePool(TSubclassOf<AActor> ClassToPool, int32 Count);

protected:
	/** Called when the game starts. Initializes the default pool if configured. */
	virtual void BeginPlay() override;

private:
	/** 
	 * The main storage for all pools. 
	 * Maps an Actor Class -> A list of inactive actors of that class.
	 */
	UPROPERTY()
	TMap<TSubclassOf<AActor>, FPoolArray> MultiPool;
    
	/**
	 * Internal helper to spawn a completely new instance when the pool is empty.
	 * 
	 * @param ClassToSpawn - The class to spawn.
	 * @return The newly spawned actor.
	 */
	AActor* CreateNewInstance(TSubclassOf<AActor> ClassToSpawn);
};
