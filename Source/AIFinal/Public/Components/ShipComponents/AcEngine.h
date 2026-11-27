// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "AcEngine.generated.h"


/**
 * This class's purpose is to add force in its relative +Z direction based on the amount of thrust and its relative health
 *
 * It should be destroyable
 */
UCLASS(Abstract,BlueprintType,Blueprintable,ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AIFINAL_API UAcEngine : public USceneComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UAcEngine();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere,Category="Force")
	FVector CurrentForce = FVector::Zero();
	
	//How force should change depending on current throttle from ship
	UPROPERTY(EditDefaultsOnly,Category="Thrust")
	UCurveFloat* ThrustForceFloat;
public:

	//Will recalculate how much force it should apply
	virtual void ThrustAdjusted(float NewThrust);

	//should apply force at itself
	virtual void ApplyForce(UStaticMeshComponent* PhysicsAppliedMeshComp);
	
};
