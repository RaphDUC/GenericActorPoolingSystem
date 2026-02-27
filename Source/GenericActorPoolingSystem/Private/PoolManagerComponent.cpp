// Fill out your copyright notice in the Description page of Project Settings.


#include "PoolManagerComponent.h"
#include "PoolableInterface.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Called when the game starts
void UPoolManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	// Initialize the default pool if a class is set in the editor (Backward Compatibility / Simple Mode)
	if (PooledClass)
	{
		InitializePool(PooledClass, InitialPoolSize);
	}
}

// Pre-fills the pool with a specific number of actors
void UPoolManagerComponent::InitializePool(TSubclassOf<AActor> ClassToPool, int32 Count)
{
	if (!ClassToPool) return;

	// Ensure the dictionary entry exists
	if (!MultiPool.Contains(ClassToPool))
	{
		MultiPool.Add(ClassToPool, FPoolArray());
	}

	// Spawn the requested number of actors and immediately release them into the pool
	for (int32 i = 0; i < Count; i++)
	{
		AActor* NewActor = CreateNewInstance(ClassToPool);
		if (NewActor)
		{
			ReleaseActor(NewActor);
		}
	}
}

// Internal function to spawn a new actor
AActor* UPoolManagerComponent::CreateNewInstance(TSubclassOf<AActor> ClassToSpawn)
{
	if (!ClassToSpawn || !GetWorld()) return nullptr;

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* NewActor = GetWorld()->SpawnActor<AActor>(ClassToSpawn, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
	
	// Attach to the manager to keep the World Outliner clean
	if (NewActor)
	{
		NewActor->AttachToActor(GetOwner(), FAttachmentTransformRules::KeepWorldTransform);
	}

	return NewActor;
}

// Retrieves an actor from the pool or creates a new one
AActor* UPoolManagerComponent::AcquireActor(TSubclassOf<AActor> ClassToSpawn, FVector Location, FRotator Rotation)
{
	if (!ClassToSpawn) return nullptr;

	AActor* ActorToReturn = nullptr;

	// Check if a pool exists and has available actors
	if (MultiPool.Contains(ClassToSpawn) && MultiPool[ClassToSpawn].Actors.Num() > 0)
	{
		// Pop the last actor from the array (LIFO - Last In First Out is generally faster for arrays)
		ActorToReturn = MultiPool[ClassToSpawn].Actors.Pop();
	}
	else
	{
		// Pool is empty or doesn't exist, create a new one on the fly (Expandable Pool)
		ActorToReturn = CreateNewInstance(ClassToSpawn);
	}

	if (ActorToReturn)
	{
		// 1. Teleport to the desired location
		ActorToReturn->SetActorLocationAndRotation(Location, Rotation);
		
		// 2. Detach from the manager so it can move freely
		ActorToReturn->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

		// 3. Reactivate Physics/Collision/Visibility
		ActorToReturn->SetActorHiddenInGame(false);
		ActorToReturn->SetActorEnableCollision(true);
		ActorToReturn->SetActorTickEnabled(true);

		// 4. Notify the actor via Interface
		if (ActorToReturn->Implements<UPoolableInterface>())
		{
			IPoolableInterface::Execute_OnActivateFromPool(ActorToReturn);
		}
	}

	return ActorToReturn;
}

// Returns an actor to the pool
void UPoolManagerComponent::ReleaseActor(AActor* Actor)
{
	if (!Actor) return;

	// Prevent double release (safety check)
	// Finding the class entry
	UClass* ActorClass = Actor->GetClass();
	if (!MultiPool.Contains(ActorClass))
	{
		MultiPool.Add(ActorClass, FPoolArray());
	}

	// Double release check is O(N) but necessary for safety in a Jam context
	if (MultiPool[ActorClass].Actors.Contains(Actor)) return;

	// 1. Notify the actor (Stop logic, timers, etc.)
	if (Actor->Implements<UPoolableInterface>())
	{
		IPoolableInterface::Execute_OnDeactivateToPool(Actor);
	}

	// 2. Disable Gameplay features
	Actor->SetActorHiddenInGame(true);
	Actor->SetActorEnableCollision(false);
	Actor->SetActorTickEnabled(false);

	// 3. Stop Movement (Important for Projectiles!)
	if (UProjectileMovementComponent* PMC = Actor->FindComponentByClass<UProjectileMovementComponent>())
	{
		PMC->StopMovementImmediately();
        PMC->Velocity = FVector::ZeroVector;
	}
	if (UPrimitiveComponent* RootPrim = Cast<UPrimitiveComponent>(Actor->GetRootComponent()))
	{
		RootPrim->SetPhysicsLinearVelocity(FVector::ZeroVector);
		RootPrim->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	}

	// 4. Attach back to manager to clean up the hierarchy
	Actor->AttachToActor(GetOwner(), FAttachmentTransformRules::KeepWorldTransform);

	// 5. Add back to the pool
	MultiPool[ActorClass].Actors.Push(Actor);
}
