// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ControllerPawnInitializable.h"
#include "InputMappingContext.h"
#include "DetachableController.generated.h"

struct FHealthChangeEventArgs;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FTriggerRespawnPlayer, bool, RespawnShip, bool, PlayerShouldSpawnInShip,bool,PlayerShouldControlShip);
//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUnpossessPawn,APawn*, UnpossessedObject);
/**
 * The goal for this class is to provide a class
 * that can detach from its current pawn and then reattach
 * to the human controller class
 *
 * I couldn't figure out how to do my input mapping context component
 * in a way that would provably work, so we're back to hardcoding things
 *
 * Beyond that, this is really just a standard player controller,
 * specifically based on the simple AI Controller
 *
 * It should manage input mappings,
 * respawn the player when the pawn is destroyed
 *
 * This class also needs to know to respawn the player even if they aren't possessing the ship or the human if they die, even if not currently possessed
 *
 * Now no longer implementing IPawnHasIMC since this is not a pawn and because all input must be initialized in the pawn, which means I'm adding yet more methods to the interface that this class doesn't need
 */
UCLASS(Abstract,Config="Game")
class AIFINAL_API ADetachableController : public APlayerController,public IControllerPawnInitializable
{
	GENERATED_BODY()

public:
	// --- Important Player pawns, first is automatically possessed --- NOPE THIS GOES IN THE GAME MODE
	//Put this in the game mode, along with a method to select from all bindable pawns
	//UPROPERTY(BlueprintAssignable)
	//FPossessOtherPawn PawnPossessed;
	//UPROPERTY(BlueprintAssignable)
	//FUnpossessPawn UnpossessedPawn;
protected:
	uint32 ReturnToHumanControlBindingIndex = UINT32_MAX;
protected:
	/** Universal input mapping contexts for this player */
	/** pausing, etc... */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, Category="Input|Input Actions")
	TObjectPtr<UInputAction> ReturnToHumanControlAction;
	
	/** Base Character class to respawn when the possessed pawn is destroyed */
	UPROPERTY(EditAnywhere, Category="Character")
	TSubclassOf<ACharacter> CharacterClass;

	//Class of ship to respawn with character when respawned --- if applicable
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Player|Character Class")
	TSubclassOf<APawn> ShipClass;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Player|Character Class")
	bool ShouldPossessShipOnSpawn = false;
protected:
	virtual void AddMappingContext(const UInputMappingContext* MappingContext, int Priority) override;
	/** Gameplay Initialization */
	virtual void BeginPlay() override;
protected:
	/** Handling possession */
	//tells its possessed pawn to add its mappings
	virtual void OnPossess(APawn* InPawn) override;

	//tells possessed pawn to remove its mappings
	virtual void OnUnPossess() override;

	/** Called if the possessed pawn is destroyed */
	UFUNCTION()
	void OnPawnDestroyed(AActor* Killed, AActor* Killer, FHealthChangeEventArgs Args);

	/** Called when the possessed pawn has its health changed */
	UFUNCTION()
	void OnPawnHealthChanged(AActor* Changed, AActor* Changer, FHealthChangeEventArgs Args);
	//this function will automatically unbind the player from whatever they're doing --- when called --- and return the player to human form
	UFUNCTION()
	virtual void ReturnToHumanControl(const FInputActionInstance& Value) override;


	void TrySubscribeToHealthMethods(APawn* InPawn);
	void TryUnsubscribeFromHealthMethods(APawn* InPawn);

	//will also bind and unbind from the input action too
	void AddPawnsMappings(APawn* InPawn);
	void RemovePawnsMappings(APawn* LostPawn) const;
protected:
	//for resetting the player on death
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Death")
	float DeathTimer;
	FTimerHandle PlayerDeathTimerHandle;
public:
	UPROPERTY(BlueprintAssignable)
	FTriggerRespawnPlayer OnPlayerRespawnTriggered;

	
	/** Called when the player character or the ship are destroyed */
	//should trigger an event to tell the game manager to reset, but after a delay to let the player wallow on it for a little bit
	UFUNCTION()
	void OnVitalPawnDestroyed(bool RespawnShip, bool WasInsideShip, bool WasPilotingShip);
};
