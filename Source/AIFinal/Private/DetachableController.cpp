// Fill out your copyright notice in the Description page of Project Settings.


#include "AIFinal/Public/DetachableController.h"

#include "AIFinal.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"

void ADetachableController::BeginPlay()
{
	Super::BeginPlay();
}

void ADetachableController::SetupInputComponent()
{
	Super::SetupInputComponent();

	//adding defualt IMC and telling pawn to do so too

	
}

void ADetachableController::AddMappingContext(ULocalPlayer* TheLocalPlayer, UInputMappingContext* Context, int Priority)
{
	if (ErrorCheck(Context) || ErrorCheck(Priority))
	{
		UE_LOG(LogAIFinal, Error, TEXT("ADetachableController::AddMappingContext --- either context was null/invalid, or priority of %d was bad"), Priority);
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(Context,Priority);
	}
}

void ADetachableController::RemoveMappingContext(ULocalPlayer* TheLocalPlayer, UInputMappingContext* Context)
{
	if (ErrorCheck(Context))
	{
		UE_LOG(LogAIFinal, Error, TEXT("ADetachableController::AddMappingContext ---  context was null/invalid"));
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->RemoveMappingContext(Context);
	}
}

void ADetachableController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// subscribe to the pawn's OnDestroyed delegate
	InPawn->OnDestroyed.AddDynamic(this, &ADetachableController::OnPawnDestroyed);

	// this is the player?
	if (UGameplayStatics::GetPlayerPawn(GetWorld(),0) == InPawn)
	{
		// add the player tag
		InPawn->Tags.Add(PlayerPawnTag);

		//add pawn's IMC
		if (InPawn->GetClass()->ImplementsInterface(UPawnHasIMC::StaticClass()))
		{
			Cast<IPawnHasIMC>(InPawn)->AddMappings(GetLocalPlayer());
		}

		//subscribe to the pawn's delegates
		// ShooterCharacter->OnBulletCountUpdated.AddDynamic(this, &AShooterPlayerController::OnBulletCountUpdated);
		// ShooterCharacter->OnDamaged.AddDynamic(this, &AShooterPlayerController::OnPawnDamaged);

		//force update the life bar
		//ShooterCharacter->OnDamaged.Broadcast(1.0f);
	}
}

void ADetachableController::OnUnPossess()
{
	APawn* lostPawn = GetPawn();
	// subscribe to the pawn's OnDestroyed delegate
	lostPawn->OnDestroyed.RemoveDynamic(this, &ADetachableController::OnPawnDestroyed);

	// this is the player?
	if (lostPawn->Tags.Contains(PlayerPawnTag))
	{
		// add the player tag
		lostPawn->Tags.Remove(PlayerPawnTag);

		//add pawn's IMC
		if (lostPawn->GetClass()->ImplementsInterface(UPawnHasIMC::StaticClass()))
		{
			Cast<IPawnHasIMC>(lostPawn)->RemoveMappings(GetLocalPlayer());
		}

		//unsubscribe from the pawn's delegates
		// ShooterCharacter->OnBulletCountUpdated.AddDynamic(this, &AShooterPlayerController::OnBulletCountUpdated);
		// ShooterCharacter->OnDamaged.AddDynamic(this, &AShooterPlayerController::OnPawnDamaged);

		//force update the life bar
		//ShooterCharacter->OnDamaged.Broadcast(1.0f);
	}
	Super::OnUnPossess();
}

void ADetachableController::OnPawnDestroyed(AActor* DestroyedActor)
{
	//TODO
	return;
}

void ADetachableController::OnPawnDamaged(float LifePercent)
{
	//TODO
	return;
}
