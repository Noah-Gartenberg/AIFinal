// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerSpaceship.h"

#include "AIFinal.h"
#include "DetachableController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Objects/Ship/ShipStateBase.h"
#include "ControllerPawnInitializable.h"
#include "Structs/ShipStateFactoryRow.h"


// Sets default values
APlayerSpaceship::APlayerSpaceship()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Engines = TArray<UActorComponent*>();
	
	Movement = CreateDefaultSubobject<UFloatingPawnMovement>("ShipMovement");
	PhysicsAppliedMeshComp = CreateDefaultSubobject<UStaticMeshComponent>("PhysicsAppliedMesh");
	SetRootComponent(PhysicsAppliedMeshComp);

	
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

void APlayerSpaceship::SetThrottle(float NewThrottle)
{
	//out of bounds check
	if (NewThrottle > ShipDataAsset->MaxThrottle)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("Max throttle value is %f."),ShipDataAsset->MaxThrottle);
		NewThrottle = ShipDataAsset->MaxThrottle;
	}
	else if (NewThrottle < 0)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("Min throttle value is %f."),0.0f);
		NewThrottle = 0;
	}
	
	//Will not set current throttle as the throttle needs to appraoch the value
	if (NewThrottle == CurrentThrottle && NewThrottle !=  GoalThrottle)
	{
		GoalThrottle = NewThrottle;
	}
	else if (NewThrottle == GoalThrottle)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("Throttle set to %f already"),GoalThrottle);
		return;
	}
	
	if (CurrentState != -1 && ShipStateList[CurrentState]->GetMinThrottleAmount() > NewThrottle)
	{
		ShipStateList[CurrentState]->ThrottleInput(NewThrottle/ShipDataAsset->MaxThrottle);
	}

}

void APlayerSpaceship::ThrottleInput(const FInputActionValue& Value)
{
	float ThrottlePercentage = Value.Get<float>();
	//update throttle
	CurrentThrottle += ThrottlePercentage * ShipDataAsset->ThrottleChangeStep;
	CurrentThrottle = FMath::Clamp(CurrentThrottle,0,ShipDataAsset->MaxThrottle);

	//update throttle in state
	float NormalizedPercentage = ThrottlePercentage + 1;
	ShipStateList[CurrentState]->ThrottleInput(NormalizedPercentage);
}

void APlayerSpaceship::RollInput(const FInputActionValue& Value)
{
	float RollPercentage = Value.Get<float>();
	float NormalizedPercentage = RollPercentage + 1;
	float RollAmount = ShipStateList[CurrentState]->GetRollAmount(NormalizedPercentage);
	//Apply torque --- axis of rotation should be forward vector
	FVector RollTorque = RollAmount * GetActorForwardVector();

	PhysicsAppliedMeshComp->AddTorqueInDegrees(RollTorque,NAME_None,true);
}

void APlayerSpaceship::SteerInput(const FInputActionValue& Value)
{
	//x is pitch, y is yaw
	FVector2D SteerPercent = Value.Get<FVector2D>();
	FVector2D SteerNormalized = FVector2D(SteerPercent.X,SteerPercent.Y);

	FVector2D Torque = ShipStateList[CurrentState]->GetSteeringMultiplier(SteerNormalized.X,SteerNormalized.Y);
	//right vector is theoretically the axis of rotation... right?
	FVector UpDownTorque = Torque.X * GetActorRightVector();
	//Up vector for yaw....?
	FVector LeftRightTorque = Torque.Y * GetActorUpVector();
	
	PhysicsAppliedMeshComp->AddTorqueInDegrees(UpDownTorque,NAME_None,true);
	PhysicsAppliedMeshComp->AddTorqueInDegrees(LeftRightTorque,NAME_None,true);
	//do I need characterMovement
}

int APlayerSpaceship::FindNextStateIndex(EStateTransitionCause TransitionCause)
{
	int NextStateIndex = -1;
	FName NextStateName = FName();

	switch (TransitionCause)
	{
		case EStateTransitionCause::StateExpired:
			NextStateName = ShipStateList[CurrentState]->GetButtonPressStateTransition();
		break;
		case EStateTransitionCause::ButtonPress:
			NextStateName = ShipStateList[CurrentState]->GetExpirationStateTransition();
		break;
		default:
		break;
	}
	
	int index = 0;
	bool FoundNextState = false;
	while (!FoundNextState && index < ShipStateList.Num())
	{
		if (index != CurrentState && ShipStateList[index]->GetShipName() == NextStateName)
		{
			NextStateIndex = index;
			FoundNextState = true;
		}
		index++;
	}
	return NextStateIndex;
}

void APlayerSpaceship::StateChangePressed()
{
	int NextStateIndex = FindNextStateIndex(EStateTransitionCause::ButtonPress);

	SetShipState(NextStateIndex);
}

void APlayerSpaceship::ChargeLasers()
{
	//TODO: Call in component
}

void APlayerSpaceship::TryReleaseLasers()
{
	//TODO: Call in component
}

void APlayerSpaceship::SetShipState(int NewShipStateIndex)
{
	//if state isn't null, then do exit conditions
	if (NewShipStateIndex < 0 || NewShipStateIndex >= ShipStateList.Num())
	{
		UE_LOG(LogAIFinal,Warning,TEXT("ShipState index out of range: %d/%d indices"),NewShipStateIndex,ShipStateList.Num());
		return;
	}

	if (NewShipStateIndex == CurrentState)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("ShipState is already %s"), *ShipStateList[CurrentState]->GetName());
	}
	
	if (CurrentState != -1)
	{
		ShipStateList[CurrentState]->OnStateExit_Implementation(Movement,Engines);
	}

	CurrentState = NewShipStateIndex;

	//doing enter conditions
	ShipStateList[CurrentState]->OnStateEnter_Implementation(Movement,Engines);
	
	//Check min throttle and set throttle and then goal speed
	if (CurrentThrottle < ShipStateList[CurrentState]->GetMinThrottleAmount())
	{
		SetThrottle(ShipStateList[CurrentState]->GetMinThrottleAmount());
	}
}

void APlayerSpaceship::TogglePower()
{
	SetPowerStatus(PowerActive == EShipPowerStatus::Activated ? EShipPowerStatus::Deactivated : EShipPowerStatus::Activated);
}

void APlayerSpaceship::SetBoost(float NewBoost)
{
	if (NewBoost < 0 || NewBoost > ShipDataAsset->MaxBoost)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("Boost can not be below %d or higher than %f; you tried to set boost to %f"),0,ShipDataAsset->MaxBoost,NewBoost);
		return;
	}

	CurrentBoost = NewBoost;
}

void APlayerSpaceship::AdjustBoost(float DeltaBoost)
{
	CurrentBoost += DeltaBoost;
	//clamp since this is just adjusting it
	CurrentBoost = FMath::Clamp(CurrentBoost,0,ShipDataAsset->MaxBoost);
}

void APlayerSpaceship::SetCurrentThrottleImmediate(float NewThrottle)
{
	if (NewThrottle < 0 || NewThrottle > ShipDataAsset->MaxThrottle)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("NewThrottle %f was more than MaxThrottle %f or less than MinThrottle of %f"),NewThrottle,ShipDataAsset->MaxThrottle,0.0);
		return;
	}
	CurrentThrottle = NewThrottle;
}

void APlayerSpaceship::SetGoalThrottle(float NewGoalThrottle)
{
	if (NewGoalThrottle < 0 || NewGoalThrottle > ShipDataAsset->MaxThrottle)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("NewGoalThrottle %f was more than MaxThrottle %f or less than MinThrottle of %f"),NewGoalThrottle,ShipDataAsset->MaxThrottle,0.0f);
		return;
	}
	GoalThrottle = NewGoalThrottle;
}

void APlayerSpaceship::ThrustForceStep()
{
	if (CurrentEngineThrust == GoalThrust)
	{
		return;
	}

	float ForceChangeDirection = FMath::Sign(GoalThrust-CurrentEngineThrust);

	CurrentEngineThrust += ForceChangeDirection * ShipDataAsset->ThrustChangeStep;

	CurrentEngineThrust = FMath::Clamp(CurrentEngineThrust,ShipStateList[CurrentState]->GetMinThrust(),ShipStateList[CurrentState]->GetMaxThrust());

}

void APlayerSpaceship::ThrottleStep()
{
	if (CurrentState < 0)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("Can not do throttle step with out a state"));
		return;
	}

	//no need to step if current throttle is goal
	if (CurrentThrottle == GoalThrottle)
	{
		return;
	}
	float Direction = FMath::Sign(GoalThrottle - CurrentThrottle);
	float NewThrottle = CurrentThrottle + Direction * ShipDataAsset->ThrottleChangeStep;
	NewThrottle = FMath::Clamp(NewThrottle,0,ShipDataAsset->MaxThrottle);
	SetCurrentThrottleImmediate(NewThrottle);
}

void APlayerSpaceship::SetUpStates()
{
	if (ShipDataAsset->StateTypeDataTable == nullptr)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("Ship State table is not filled"));
		return;
	}

	TArray<FShipStateFactoryRow*> States;
	ShipDataAsset->StateTypeDataTable->GetAllRows(FString(),States);

	//Filling the list up to do away with the actual manual setting things
	//TODO: Make Object factory
	for (FShipStateFactoryRow* row : States)
	{
		TSubclassOf<UShipStateBase> RowClass = row->ShipStateClass;
		TObjectPtr<UDa_ShipStateData> Data = row->ShipStateDataAsset;
		//FName SubobjectFName, UClass* ReturnType, UClass* ClassToCreateByDefault, bool bIsRequired, bool bIsTransient
		UShipStateBase* Obj = Cast<UShipStateBase>(CreateDefaultSubobject(FName(Data->ShipStateName),UShipStateBase::StaticClass(),RowClass,true,true));
		Obj->SetDataAsset(Data);
		ShipStateList.Add(Obj);
	}
}

// Called when the game starts or when spawned
void APlayerSpaceship::BeginPlay()
{
	Super::BeginPlay();

	SetUpStates();

	Engines = K2_GetComponentsByClass(TSubclassOf<UAcEngine>());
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
	RemoveMappingContext(TheLocalPlayer,ShipDataAsset->InputMapping);
}

void APlayerSpaceship::AddMappings(ULocalPlayer* TheLocalPlayer)
{
	AddMappingContext(TheLocalPlayer,ShipDataAsset->InputMapping,0);
}

// uint32 APlayerSpaceship::BindInputAction(const UInputAction* InputAction, ETriggerEvent EventTrigger,
// 								  TScriptInterface<IControllerPawnInitializable>& Object, TDelegate<void(const FInputActionInstance&)>::TMethodPtr<IControllerPawnInitializable> BoundMethod)
// {
// 	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
// 	{
// 		return EnhancedInputComponent->BindAction(InputAction,ETriggerEvent::Triggered,Object.GetInterface(),BoundMethod).GetHandle();
// 	}
// 	return UINT32_MAX;
// }

void APlayerSpaceship::UnbindInputAction(const uint32 BindingIndex)
{
	//check to ensure it was valid
	if (BindingIndex == -1)
	{
		return;
	}
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->RemoveActionEventBinding(BindingIndex);
	}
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

	//early return if not powered
	if (PowerActive == EShipPowerStatus::Deactivated)
	{
		return;
	}
	
	//handling ship state stuff
	if (CurrentState >= 0)
	{
		if (ShipStateList[CurrentState]->CheckForStateExpired(CurrentBoost))
		{
			//sets ship state, and also handles any throttle changes
			SetShipState(FindNextStateIndex(EStateTransitionCause::StateExpired));
		}
		AdjustBoost(ShipStateList[CurrentState]->GetBoostResourceChangePerTick());
		ThrottleStep();
		ThrustForceStep();

		
		//update engines
		for (UActorComponent* Engine : Engines)
		{
			Cast<UAcEngine>(Engine)->ThrustAdjusted(CurrentEngineThrust);
		}
		
		//Getting drag
		FVector LinearDrag = ShipStateList[CurrentState]->GetBackwardsDrag();
		//FVector AngularDrag = ShipStateList[CurrentState]->GetAngularDrag();
		
		PhysicsAppliedMeshComp->AddForce(LinearDrag * GetActorForwardVector() * -1);
		for (UActorComponent* Engine : Engines)
		{
			Cast<UAcEngine>(Engine)->ApplyForce(PhysicsAppliedMeshComp);
		}
	}
}

// Called to bind functionality to input
void APlayerSpaceship::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//float -- throttle
		EnhancedInputComponent->BindAction(ShipDataAsset->ThrottleAction,ETriggerEvent::Triggered,this,&APlayerSpaceship::ThrottleInput);

		//float -- roll
		EnhancedInputComponent->BindAction(ShipDataAsset->RollAction,ETriggerEvent::Triggered,this,&APlayerSpaceship::RollInput);

		//2d vector --- steering (x is pitch, y is yaw)
		EnhancedInputComponent->BindAction(ShipDataAsset->SteerAction,ETriggerEvent::Triggered,this,&APlayerSpaceship::SteerInput);

		//boolean boost action
		EnhancedInputComponent->BindAction(ShipDataAsset->BoostAction,ETriggerEvent::Started,this,&APlayerSpaceship::StateChangePressed);

		//boolean drift input
		EnhancedInputComponent->BindAction(ShipDataAsset->DriftAction,ETriggerEvent::Started,this, &APlayerSpaceship::StateChangePressed);

		//Charging lasers input --- boolean
		EnhancedInputComponent->BindAction(ShipDataAsset->LasersAction,ETriggerEvent::Started,this,&APlayerSpaceship::ChargeLasers);
		EnhancedInputComponent->BindAction(ShipDataAsset->LasersAction,ETriggerEvent::Canceled,this,&APlayerSpaceship::TryReleaseLasers);

		//switching power --- toggle
		EnhancedInputComponent->BindAction(ShipDataAsset->PowerSwitchAction,ETriggerEvent::Triggered,this,&APlayerSpaceship::TogglePower);
		
		
	}
}

