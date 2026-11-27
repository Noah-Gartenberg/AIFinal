// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/ShipComponents/AcEngine.h"


// Sets default values for this component's properties
UAcEngine::UAcEngine()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UAcEngine::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UAcEngine::ThrustAdjusted(float NewThrust)
{
	CurrentForce = GetUpVector() * ThrustForceFloat->GetFloatValue(NewThrust); /* divide thrust by health*/
}

void UAcEngine::ApplyForce(UStaticMeshComponent* PhysicsAppliedMeshComp)
{
	PhysicsAppliedMeshComp->AddForceAtLocation(CurrentForce, GetComponentLocation());
}
