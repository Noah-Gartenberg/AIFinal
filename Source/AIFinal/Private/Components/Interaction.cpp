// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Interaction.h"


// Sets default values for this component's properties
UAcInteractionChecker::UAcInteractionChecker()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAcInteractionChecker::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAcInteractionChecker::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

