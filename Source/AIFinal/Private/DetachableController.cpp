// Fill out your copyright notice in the Description page of Project Settings.


#include "AIFinal/Public/DetachableController.h"
#include "Structs/HealthChangeEventArgs.h"
#include "EnhancedInputSubsystems.h"
#include "HealthDelegates.h"
#include "PawnHasIMC.h"

void ADetachableController::AddMappingContext(const UInputMappingContext* MappingContext, const int Priority)
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(MappingContext,Priority);
	}
}

void ADetachableController::BeginPlay()
{
	Super::BeginPlay();
	
	//adds mapping context of the default mapping as being lower priority (is priority zero higher in value or lower?) so that when the player presses a button as the ship or an interactable it will exit
	AddMappingContext(DefaultMappingContext,10);
}


void ADetachableController::TrySubscribeToHealthMethods(APawn* InPawn)
{
	if (!InPawn->Implements<UHealthDelegates>())
	{
		return;
	}
	TScriptInterface<IHealthDelegates> PawnDelegates = TScriptInterface<IHealthDelegates>(InPawn);
	PawnDelegates.GetInterface()->GetOnHealthChanged().AddDynamic(this,&ADetachableController::OnPawnHealthChanged);
	PawnDelegates.GetInterface()->GetOnKilled().AddDynamic(this,&ADetachableController::OnPawnDestroyed);
}

void ADetachableController::TryUnsubscribeFromHealthMethods(APawn* InPawn)
{
	if (!InPawn->Implements<UHealthDelegates>())
	{
		return;
	}
	TScriptInterface<IHealthDelegates> PawnDelegates = TScriptInterface<IHealthDelegates>(InPawn);
	PawnDelegates.GetInterface()->GetOnHealthChanged().RemoveDynamic(this,&ADetachableController::OnPawnHealthChanged);
	PawnDelegates.GetInterface()->GetOnKilled().RemoveDynamic(this,&ADetachableController::OnPawnDestroyed);
}

void ADetachableController::AddPawnsMappings(APawn* InPawn)
{
	if (InPawn->Implements<UPawnHasImc>())
	{
		// const TScriptInterface<IPawnHasImc> ThePawn = InPawn;
		// ThePawn->AddMappings(GetLocalPlayer());
		// TScriptInterface<IControllerPawnInitializable> Script;
		// Script.SetInterface(Cast<IControllerPawnInitializable>(this));
		//ReturnToHumanControlBindingIndex = ThePawn->BindInputAction(ReturnToHumanControlAction,ETriggerEvent::Triggered,Script,&IControllerPawnInitializable::ReturnToHumanControl);
		Cast<UEnhancedInputComponent>(InPawn->InputComponent)->BindAction(ReturnToHumanControlAction,ETriggerEvent::Triggered,this,&ADetachableController::ReturnToHumanControl);
	}
}

void ADetachableController::RemovePawnsMappings(APawn* LostPawn) const
{
	if (LostPawn->Implements<IPawnHasImc::UClassType>())
	{
		TScriptInterface<IPawnHasImc> ThePawn;
		ThePawn.SetObject(LostPawn);
		ThePawn->RemoveMappings(GetLocalPlayer());
		ThePawn->UnbindInputAction(ReturnToHumanControlBindingIndex);
	}
}

void ADetachableController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	//not all pawns will have health delegates
	TrySubscribeToHealthMethods(InPawn);

	//add pawn's input mapping context
	AddPawnsMappings(InPawn);
}


void ADetachableController::OnUnPossess()
{
	APawn* lostPawn = GetPawn();
	// subscribe to the pawn's OnDestroyed delegate
	TryUnsubscribeFromHealthMethods(lostPawn);
	RemovePawnsMappings(lostPawn);
	Super::OnUnPossess();
	//if (UnpossessedPawn.IsBound())
	//{
	//	UnpossessedPawn.Broadcast(lostPawn);
	//	
	//}
}

void ADetachableController::OnPawnDestroyed(AActor* Killed, AActor* Killer, FHealthChangeEventArgs Args)
{
	
	
	return;
}

void ADetachableController::OnPawnHealthChanged(AActor* Changed, AActor* Changer, FHealthChangeEventArgs Args)
{
	//TODO
	return;
}

void ADetachableController::ReturnToHumanControl(const FInputActionInstance& Value)
{
	//TODO
}

void ADetachableController::OnVitalPawnDestroyed(bool RespawnShip, bool WasInsideShip,bool WasPilotingShip)
{
	GetWorld()->GetTimerManager().SetTimer(
		PlayerDeathTimerHandle,
		[this, &RespawnShip, &WasInsideShip, &WasPilotingShip]()
		{
			if (OnPlayerRespawnTriggered.IsBound())
			{
				OnPlayerRespawnTriggered.Broadcast(RespawnShip,WasInsideShip,WasPilotingShip);
			}
		},
		DeathTimer,
		false
		);
}
