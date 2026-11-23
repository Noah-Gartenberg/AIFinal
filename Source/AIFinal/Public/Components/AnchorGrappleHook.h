// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AnchorGrappleHook.generated.h"


/**
 * This class represents the anchor and grapple ability for the player
 * The player can anchor on anything they want, and they will maintain their distance from the object unless actively moving away from it
 *		So listen for the anchor event and the move event to do this
 *
 *	The player can press and hold the anchor button to grapple out if they are not already out to any distance, or to reel themselves in
 *
 *	The player can tap grapple/anchor again to ungrapple/untap
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AIFINAL_API UAnchorGrappleHook : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UAnchorGrappleHook();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
