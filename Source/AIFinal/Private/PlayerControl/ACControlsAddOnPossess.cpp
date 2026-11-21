// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerControl/ACControlsAddOnPossess.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"


// Sets default values for this component's properties
UAcControlsAddOnPossess::UAcControlsAddOnPossess()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UAcControlsAddOnPossess::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UAcControlsAddOnPossess::SetUpControls(class AController* Controller, class UInputComponent* PlayerInputComponent)
{
	if (!InputMapping)
	{
		return;
	}
	if (auto PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMapping, InputPriority);
		}
	}
}

void UAcControlsAddOnPossess::RemoveControls(AController* Controller, class UInputComponent* PlayerInputComponent)
{
	if (!InputMapping)
	{
		return;
	}
	if (auto PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->RemoveMappingContext(InputMapping);
		}
	}
}

