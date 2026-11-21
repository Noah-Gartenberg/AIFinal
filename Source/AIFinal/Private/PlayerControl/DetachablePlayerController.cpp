// Fill out your copyright notice in the Description page of Project Settings.


#include "AIFinal/Public/PlayerControl/DetachablePlayerController.h"

#include "Kismet/GameplayStatics.h"
#include "PlayerControl/ACControlsAddOnPossess.h"


// Sets default values
ADetachablePlayerController::ADetachablePlayerController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ADetachablePlayerController::BeginPlay()
{
	Super::BeginPlay();

	//actually, this should be done in a separate class that also has a reference to this
	//getting a reference to the player pawn -- on begin play, should be possessing already
	//HumanPlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(),0);
}

void ADetachablePlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	//if possessing something not the human... idk do stuff? 
	//add input mapping contexts to ensure that the inputs are all set up before they're possessed?
	if (UAcControlsAddOnPossess* controlled = InPawn->GetComponentByClass<UAcControlsAddOnPossess>())
	{
		controlled->SetUpControls(this,this->InputComponent);
	}
	
	
}

void ADetachablePlayerController::OnUnPossess()
{
	//get what had previously been possessed and tell it to remove its input mapping context before it's unpossessed
	if (UAcControlsAddOnPossess* controlled = GetPawn()->GetComponentByClass<UAcControlsAddOnPossess>())
	{
		controlled->RemoveControls(this,this->InputComponent);
	}
	
	//call this after to ensure does not unpossess till controls dealt with
	Super::OnUnPossess();
}
