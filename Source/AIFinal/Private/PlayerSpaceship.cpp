// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerSpaceship.h"

#include "AIFinal.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Objects/Ship/ShipStateBase.h"
#include "Structs/ShipStateFactoryRow.h"


// Sets default values
APlayerSpaceship::APlayerSpaceship()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Movement = CreateDefaultSubobject<UPawnMovementComponent>("ShipMovement");
}


void APlayerSpaceship::ActivatePower()
{
	PowerActive = EShipPowerStatus::Activated;
}

void APlayerSpaceship::DeactivatePower()
{
	PowerActive = EShipPowerStatus::Deactivated;
}

void APlayerSpaceship::SetPowerStatus(EShipPowerStatus newStatus)
{
	if (newStatus == PowerActive)
	{
		UE_LOG(LogTemp,Warning,TEXT("Ship power was already %s"),*UEnum::GetValueAsString(newStatus));
		return;
	}

	switch (newStatus)
	{
		case EShipPowerStatus::Activated:
			ActivatePower();
		break;
		case EShipPowerStatus::Deactivated:
			DeactivatePower();
		break;
	default:
		UE_LOG(LogAIFinal,Warning,TEXT("ShipPowerCase %s has not yet been implemented in the switch case statement for power changing"),
			*UEnum::GetValueAsString(newStatus));
		break;
	}
}

void APlayerSpaceship::ThrottleInput(const FInputActionValue& Value)
{
	float ThrottlePercentage = Value.Get<float>();
	//update throttle
	CurrentThrottle += ThrottlePercentage * ThrottleChangeStep;
	CurrentThrottle = FMath::Clamp(CurrentThrottle,0,MaxThrottle);

	//update throttle in state
	float NormalizedPercentage = ThrottlePercentage + 1;
	CurrentState->ThrottleInput(NormalizedPercentage);
}

void APlayerSpaceship::RollInput(const FInputActionValue& Value)
{
	float RollPercentage = Value.Get<float>();
	float NormalizedPercentage = RollPercentage + 1;
	float RollAmount = CurrentState->GetRollAmount(NormalizedPercentage);
	//TODO ApplyTorque
	//do I need a character movement
}

void APlayerSpaceship::SteerInput(const FInputActionValue& Value)
{
	//x is pitch, y is yaw
	FVector2D SteerPercent = Value.Get<FVector2D>();
	FVector2D SteerNormalized = FVector2D(SteerPercent.X,SteerPercent.Y);

	FVector2D Torque = CurrentState->GetSteeringMultiplier(SteerNormalized.X,SteerNormalized.Y);
	//TODO Apply Torque
	//do I need characterMovement
}

void APlayerSpaceship::StateChangePressed()
{
	//if current state is normal --> boost
	// if state is boost --> drift
	//if state is drift --> boost
	//TODO: SetShipState();
}

void APlayerSpaceship::SetShipState(TSubclassOf<UShipStateBase> NewState)
{
	//TODO: if a state expired --> do exit conditions
	//TODO: if current state was nullptr, then don't
	//TODO: do enter conditions of new state
	//Check min throttle and set throttle and goal speed
}

void APlayerSpaceship::TogglePower()
{
	SetPowerStatus(PowerActive == EShipPowerStatus::Activated ? EShipPowerStatus::Deactivated : EShipPowerStatus::Activated);
}

void APlayerSpaceship::SetUpStates()
{
	if (ShipStateTable == nullptr)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("Ship State table is not filled"));
		return;
	}

	//TODO: Make it so I can get the class types from the data table for each data set --- object factory this sucker
	TArray<FShipStateFactoryRow> States;
	StateTypeDataTable->GetAllRows(FString(),States);

	//how to fill
}

// Called when the game starts or when spawned
void APlayerSpaceship::BeginPlay()
{
	Super::BeginPlay();
	
}

void APlayerSpaceship::AddMappingContext(ULocalPlayer* TheLocalPlayer, UInputMappingContext* Context, int Priority)
{
	if (ErrorCheck(Context) || ErrorCheck(Priority))
	{
		UE_LOG(LogAIFinal, Error, TEXT("ADetachableController::AddMappingContext --- either context was null/invalid, or priority of %d was bad"), Priority);
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(TheLocalPlayer))
	{
		Subsystem->AddMappingContext(Context,Priority);
	}
}

void APlayerSpaceship::RemoveMappingContext(ULocalPlayer* TheLocalPlayer, UInputMappingContext* Context)
{
	if (ErrorCheck(Context))
	{
		UE_LOG(LogAIFinal, Error, TEXT("ADetachableController::AddMappingContext ---  context was null/invalid"));
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(TheLocalPlayer))
	{
		Subsystem->RemoveMappingContext(Context);
	}
}

void APlayerSpaceship::RemoveMappings(ULocalPlayer* TheLocalPlayer)
{
	RemoveMappingContext(TheLocalPlayer,InputMapping);
}

void APlayerSpaceship::AddMappings(ULocalPlayer* TheLocalPlayer)
{
	AddMappingContext(TheLocalPlayer,InputMapping,0);
}

// Called every frame
void APlayerSpaceship::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//based on throttle,updates the goal forwards force percentage amounts
	//so the lag behind amount is trying to hit goal
	//okay new thought, rather than that, this system knows how many newtons of force should be applied at max and min
	//and it's trying to step the amount up to that.
	//should clamp to like max 85%, and then when boosting be set to 100%
	//UpdateGoalForwardsForcePercentage();

	//calculates drag (constant amount, remove when drifting, but add centripetal force calculated from )
	//CalculateBackwardsForce();

	//applies forces but no torque
	//ApplyForce();

	//TODO: Check if state needs changing --- if so, change (boost to drift, drift to boost, drift to normal, boost to normal)
	
	//TODO: do throttle step
	//TODO: do speed step to get closer to goal speed.
	//TODO: Calculate forces and momentum and drag
	//TODO: Add forwards force and drag forces
}

// Called to bind functionality to input
void APlayerSpaceship::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//float -- throttle
		EnhancedInputComponent->BindAction(ThrottleAction,ETriggerEvent::Triggered,this,&APlayerSpaceship::ThrottleInput);

		//float -- roll
		EnhancedInputComponent->BindAction(RollAction,ETriggerEvent::Triggered,this,&APlayerSpaceship::RollInput);

		//2d vector --- steering (x is pitch, y is yaw)
		EnhancedInputComponent->BindAction(SteerAction,ETriggerEvent::Triggered,this,&APlayerSpaceship::SteerInput);

		//boolean boost action
		EnhancedInputComponent->BindAction(BoostAction,ETriggerEvent::Started,this,&APlayerSpaceship::StateChangePressed);

		//boolean drift input
		EnhancedInputComponent->BindAction(DriftAction,ETriggerEvent::Started,this, &APlayerSpaceship::StateChangePressed);

		//Charging lasers input --- boolean
		EnhancedInputComponent->BindAction(LasersAction,ETriggerEvent::Started,this,&APlayerSpaceship::ChargeLasers);
		EnhancedInputComponent->BindAction(LasersAction,ETriggerEvent::Canceled,this,&APlayerSpaceship::TryReleaseLasers);

		//switching power --- toggle
		EnhancedInputComponent->BindAction(PowerSwitchAction,ETriggerEvent::Triggered,this,&APlayerSpaceship::TogglePower);
		
		
	}
}

