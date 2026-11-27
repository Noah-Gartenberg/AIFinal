// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/ShipComponents/Ac_Predictive_Speed_Collision.h"

#include "AIFinal.h"
#include "Components/ShipComponents/AcDamagerList.h"
#include "Engine/DamageEvents.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values for this component's properties
UAc_Predictive_Speed_Collision::UAc_Predictive_Speed_Collision()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	//need physics done calculating to figure out if hit object
	SetTickGroup(ETickingGroup::TG_PostPhysics);
	// ...
	
}


// Called when the game starts
void UAc_Predictive_Speed_Collision::BeginPlay()
{
	Super::BeginPlay();

	// ...
	DamageListerRef = GetOwner()->GetComponentByClass<UAcDamagerList>();
	if (DamageListerRef == nullptr)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("DamageListerRef component was not found in this component's parent's components"));
	}
}

float UAc_Predictive_Speed_Collision::CalculateDamageTaken(const FHighSpeedCollision& Collision)
{
	if (Collision.CollidingActorMass < Collision.CollidedActorMass)
	{
		//if mass of this component's parent is greater than its colliding object's mass, then return 0 --- other should take damage
		return 0;
	}
	//Otherwise
	//... so... average velocity lengths, take like 15% of that, multiply by colliding mass (mass of enemy and put it into the damage curve?
	//this is not actually the force formula, just as close as I want to get right now get
	float Force = ((Collision.CollidedActorVelocity + Collision.CollidingActorVelocity)/2).Length() * .15 * Collision.CollidingActorMass;
	return ForceDamageCurve->GetFloatValue(Force);
}


// Called every frame
void UAc_Predictive_Speed_Collision::TickComponent(float DeltaTime, ELevelTick TickType,
                                                             FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...

	//compare the previous and current acceleration vectors --- subtract & take absolute value
	FVector CurrentVelocity = GetOwner()->GetVelocity();
	FVector CurrentAcceleration = CurrentVelocity - PreviousFrameVelocity;
	FVector NetAcceleration = CurrentAcceleration - PreviousFrameAcceleration;
	if (NetAcceleration.Length() > MinimumAccelerationToTakeDamage && DamageListerRef != nullptr && DamageListerRef->HasCollisions())
	{
		//getting all instances of damage the player would have taken in the past frame (past a certain amount), and dealing that damage
		//for each one
		for (FHighSpeedCollision Collision : DamageListerRef->PopAllCollisionsFromPastFrames(true))
		{
			float damage = CalculateDamageTaken(Collision);
			AActor* CollidingActor = Collision.Colliding.Pin().Get();
			if (CollidingActor != nullptr)
			{
				GetOwner()->TakeDamage(damage,FDamageEvent(),
					Cast<APawn>(CollidingActor) ? Cast<APawn>(CollidingActor)->GetController() : nullptr,
					CollidingActor
					);
				
			}
			
		}
	}


	
	//And now to do the actual spherecast
	TArray<FHitResult> OutHits;

	FCollisionObjectQueryParams CollisionObjectParams;
	for (auto Iter = HitObjectTypes.CreateConstIterator(); Iter; ++Iter)
	{
		const ECollisionChannel& Channel = UCollisionProfile::Get()->ConvertToCollisionChannel(false, *Iter);
		CollisionObjectParams.AddObjectTypesToQuery(Channel);
	}
	
	FVector TraceEnd = GetComponentLocation() +
		CurrentVelocity * DeltaTime * SphereCastVelocityDistanceMultiplierCurve->GetFloatValue(CurrentVelocity.Length())
		+ 2 * CurrentAcceleration * DeltaTime; 
	if (UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(),
		GetComponentLocation(),
		TraceEnd,
		SphereCastRadius,
		HitObjectTypes,
		false,
		ActorsToIgnore,
		DrawDebugType,
		OutHits,
		IgnoreSelf,
		TraceColor,
		TraceHitColor,
		TraceDrawTime
		))
	{
		//if hit, loop through and look for ones that can be collisions
		for (FHitResult HitResult : OutHits)
		{
			//TODO: Apply a momentary impulse force to parent

			
			UAcDamagerList* DamageList = HitResult.GetActor()->GetComponentByClass<UAcDamagerList>();
			//sorry prof von briezen...
			if (DamageList == nullptr) continue;
			
			TArray<USceneComponent*> HitComponents = TArray<USceneComponent*>();
			HitComponents.Add(HitResult.GetComponent());
			DamageList->RecordCollision(FHighSpeedCollision(
				GetOwner(),HitResult.GetActor(),HitComponents,
				GetOwner()->GetVelocity(), HitResult.GetActor()->GetVelocity(),
				/** TODO: Remove magic numbers time */ 100,10)
				);

			//TODO Now apply impulse force

		}
	}
	
}

