// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ACControlsAddOnPossess.generated.h"
class UInputMappingContext;


/**
 * @author Noah Gartenberg
 * Date created: @date 11/20/2026
 * Date modified: @date 11/20/2026
 *
 * This class provides an actor component that has an Input mapping context.
 * Upon being possessed, the pawn should bind to its variable mapping context,
 * and unbind from it when it becomes unpossessed
 *
 * The goal is to ensure that I can switch the base classes of each object,
 * because the player could be a character, and the ship a pawn, for example
 */
UCLASS(Blueprintable,BlueprintType,ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AIFINAL_API UAcControlsAddOnPossess : public UActorComponent
{
	GENERATED_BODY()

protected:
	// the priority with which this classes' input should be added
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category = "Input")
	int InputPriority = 0;
	
	//the controls used to control this pawn
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category = "Input")
	TSoftObjectPtr<UInputMappingContext> InputMapping;

	//This is the tooltip ui to display to the screen for that object --- generic type for right now
	// UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category = "Input")
	// TSoftClassPtr<UUserWidget> ControlsDisplay;

	// UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Input")
	// TObjectPtr<UUserWidget> ControlsDisplayRef;
public:
	// Sets default values for this component's properties
	UAcControlsAddOnPossess();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	//Adds input mapping
	UFUNCTION(BlueprintCallable,Category="Input")
	virtual void SetUpControls(AController* Controller, class UInputComponent* PlayerInputComponent);

	//removes input mapping
	UFUNCTION(BlueprintCallable,Category="Input")
	virtual void RemoveControls(AController* Controller, class UInputComponent* PlayerInputComponent);
};
