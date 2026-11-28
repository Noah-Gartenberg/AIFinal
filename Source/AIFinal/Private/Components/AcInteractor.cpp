// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/AcInteractor.h"


// Sets default values for this component's properties
UAcInteractor::UAcInteractor()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAcInteractor::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAcInteractor::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
	
	//Right now, this needs to spherecast in look direction a distance outwards, and check to see if any hit components are tagged as interactable
}

