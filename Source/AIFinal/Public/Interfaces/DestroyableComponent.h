// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Structs/HealthChangeEventArgs.h"
#include "UObject/Interface.h"
#include "DestroyableComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnComponentDamaged,USceneComponent*,DamagedComponent,AActor*,Damager,FHealthChangeEventArgs, HealthChangeArgs);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnComponentRepaired,USceneComponent*,RepairedComponent,AActor*,Repairer,FHealthChangeEventArgs, HealthChangeArgs);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnComponentDestroyed,USceneComponent*,DestroyedComponent,AActor*,Destroyer);
// This class does not need to be modified.
UINTERFACE()
class UDestroyableComponent : public UInterface
{
	GENERATED_BODY()
};

/**
 * This class provides basic methods for giving components health and creating common events when they are destroyed
 */
class AIFINAL_API IDestroyableComponent
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	float GetMaxHealth();
	float GetHealth();
	float GetCurrentHealth();
	
	float Damage(float DamageAmount, AActor* Damager);
	float Repair(float RepairAmount, AActor* Repairer);
};
