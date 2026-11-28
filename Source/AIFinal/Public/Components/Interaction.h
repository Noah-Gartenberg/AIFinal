// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interaction.generated.h"

/**
 * This class will provide the basic functionality to allow the player to interact with things
 *
 * This class will handle executing a raycast from the player/camera out. Whatever component it hits --- if interactable --- will be passed into the object and queried if the
 * component is interactable. If so, the component will be outlined so long as the player's gaze is on it, and the player can interact with it then.
 *
 * This way, interaction and interactable capabilities can be tied to component(s), without sacrificing the capability to have interactable components on actors
 *
 * So basically,
 * UACInteractioonChecker --> Raycast --> Hit! --> "Hey, hit actor, was this component of yours interactable?"
 * -- "hmm let me check with my interaction map (maps components to specific interactions [all components have to be UPrimitives that inherit from Interaction]" -- "yes!"
 * -- "Oh it's glowing now, so I can interact with it. and there's text above it that says what its interaction is."
 * -- "Okay! Here's my information. Do the interaction(s)" --- can have a list of interactions, and each interaction can require more or fewer things
 * -- "Doing the interaction"
 * -- 
 *	Core interactions will include:
 *	-- Possession
 *	-- Add to inventory
 *	-- Use (single/quick thing happens that executes functionality not directly tied to the player)
 *	-- Remove item from inventory and then (but don't if doesn't have item)...
 *
 *
 *	Each Interaction component can also be enabled and disabled too
 *
 * Therefore, each interaction method call requires as inputs: 
 * - Reference to Interactor
 * - Reference to Interactor's inventory component if applicable (reference to interactor would provide)
 * - Reference to the component being interacted with
 * 
 *
 *	Abilities are not interactions --- but they also take from the inventory, so the inventory should probably have methods in place for this stuff
 *
 * There will need to be a corresponding ability/component on interactable objects to respond to such method calls 
 */
UCLASS(Blueprintable,ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AIFINAL_API UAcInteractionChecker : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UAcInteractionChecker();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
