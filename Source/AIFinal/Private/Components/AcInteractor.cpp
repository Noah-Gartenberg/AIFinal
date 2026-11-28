// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/AcInteractor.h"

#include "Interactable.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values for this component's properties
UAcInteractor::UAcInteractor()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	
}

void UAcInteractor::TryInteractWithFocusedComponent()
{
	APawn* Parent = Cast<APawn>(GetOwner());
	AController* Controller = Parent->GetController();
	if (FocusedComponent != nullptr && FocusedComponent->GetOwner()->Implements<IInteractable::UClassType>())
	{
		//should not be able to get here if it doesn't
		Cast<IInteractable>(FocusedComponent->GetOwner())->StartInteract(Controller,Parent,FocusedComponent,OnInteractComplete);
		Cast<IInteractable>(FocusedComponent->GetOwner())->StopFocusInteract(Controller,Parent,FocusedComponent);
	}
}


// Called when the game starts
void UAcInteractor::BeginPlay()
{
	Super::BeginPlay();

	// ...
	OnInteractComplete.AddDynamic(this,&UAcInteractor::UnoutlineFocus);
}

void UAcInteractor::UnoutlineFocus()
{
	APawn* Parent = Cast<APawn>(GetOwner());
	AController* Controller = Parent->GetController();
	if (FocusedComponent != nullptr && FocusedComponent->GetOwner()->Implements<IInteractable::UClassType>())
	{
		//should not be able to get here if it doesn't
		Cast<IInteractable>(FocusedComponent->GetOwner())->EndInteract(Controller,Parent,FocusedComponent);
	}

	FocusedComponent = nullptr;
}



// Called every frame
void UAcInteractor::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
	
	//Right now, this needs to spherecast in look direction a distance outwards, and check to see if any hit components are tagged as interactable
	UWorld* World = GetWorld();
	UCameraComponent* Camera = GetOwner()->FindComponentByClass<UCameraComponent>();
	FVector Start = Camera->GetComponentLocation();
	FVector End = Start + Camera->GetForwardVector() * Distance;

	
	TArray<FHitResult> Hits;
	if (UKismetSystemLibrary::SphereTraceMultiForObjects(
		World,
		Start,
		End,
		Radius,
		ObjectTypes,
		false,
		ActorsToIgnore,
		DrawDebugType,
		Hits,
		true,
		TraceColor,
		TraceHitColor,
		DrawTime
		))
	{
		//On hit, check if any hit components are tagged as interactable --- if no
		FHitResult InteractableComponentHit;
		APawn* Parent = Cast<APawn>(GetOwner());
		AController* Controller = Parent->GetController();
		if (!HasInteractableHit(Hits,InteractableComponentHit))
		{
			if (FocusedComponent != nullptr)
			{
				Cast<IInteractable>(FocusedComponent->GetOwner())->StopFocusInteract(Controller,Parent,FocusedComponent);
			}
			return;
		}

		//if so, get the object's parent, and check if it implements the interactable interface --- AND IT SHOULD, so the class will need to remove the tag when it is removed --- TODO: note to self
		if (InteractableComponentHit.GetActor()->Implements<IInteractable::UClassType>())
		{

			//this method call will outline the component if it could be interacted with and display any text and yada yada yada
			if (Cast<IInteractable>(InteractableComponentHit.GetActor())->TryFocusInteract(Controller,Parent,InteractableComponentHit.GetComponent()) && FocusedComponent != nullptr)
			{
				//unoutline previously focused component
				Cast<IInteractable>(FocusedComponent->GetOwner())->StopFocusInteract(Controller,Parent,FocusedComponent);
			}
			FocusedComponent = InteractableComponentHit.GetComponent();
		}
	}
}

bool UAcInteractor::HasInteractableHit(const TArray<FHitResult>& Hits, FHitResult& OutHit) const
{
	for (const FHitResult& HitResult : Hits)
	{
		if (HitResult.GetComponent()->ComponentHasTag(InteractableTag))
		{
			OutHit = HitResult;
			return true;
		}
	}
	return false;
}
