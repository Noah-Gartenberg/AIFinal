// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "EvolutionSubsystem.generated.h"

struct FAttributeTableRow;
class UChromosome;
struct FAttribute;
/**
 * Stores references to all chromosomes, conducts evolution, and redistributing the chromosomes
 */
UCLASS(Blueprintable,BlueprintType)
class GENETICALGORITHM_API UEvolutionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
protected:

	/**
	 * This is how many chromosomes will be saved to move to the next generation
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Chromosome|Evolution",meta=(ClampMin="0.0",ClampMax="1.0"))
	float PercentageOfEvolvers;

	/**
	 * This is how many chromosomes will be saved to move to the next generation
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Chromosome|Evolution",meta=(ClampMin="0.0",ClampMax="1.0"))
	float SelectionThreshold;

	/**
	 * The percentage chance a chromosome of an actor will be selected based on health
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Chromosome|Evolution")
	UCurveFloat* SelectionLikelihoodPerHealth;

	/**
	 * How many enemies the player needs to kill in this evolution to make the enemies have a spike in difficulty
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Chromosome|Evolution")
	int EnemiesGetStrongerThreshold;

	
	/**
	 * An array of free floating attributes --- update as they get added or removed, and execute evolution
	 */
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Chromosome|Genetics")
	TArray<FAttribute> MutationAttributeGrabBag;


	//because selection is evaluated based on health and the player having died, I need to be able to pass that information back to here, associated with the actual actors who died --- um actually...
	//what if I didn't? What if I just tracked if the player recently died & how many enemies they killed?
public:
	
	/**
	 * Executes all steps of the genetic algorithm, with variance for if the player is alive or not ---
	 * should be executed each ime the player dies and every so often when an enemy is killed
	 * Selection
	 * Crossover
	 * Mutation
	 * @param Chromosomes
	 * @param CurrentHealthValues
	 * @param MaxHealthValues
	 * @param bPlayerDead 
	 * @param NumEnemiesKilledSinceLastDamage 
	 */
	UFUNCTION(BlueprintCallable)
	void ExecuteEvolution(TArray<UChromosome*>& Chromosomes, TArray<double>& CurrentHealthValues, TArray<double>& MaxHealthValues, bool
	                      bPlayerDead, int NumEnemiesKilledSinceLastDamage);

	
	//called when enemies are killed
	void OnChromosomeDestroyed(UChromosome* Killed);


	/**
	 * 
	 * @return a chromosome instance with a random smattering of attributes of a certain amount
	 */
	TObjectPtr<UChromosome> CreateRandomChromosomeInstance(int NumAttributesInChromosome);
private:
	/**
	 * Does the selection process by iterating through all of the enemy health components, and the closer the enemy is to death --- without being dead --- the more likely they are to be selected
	 * Will select a specific subset of the population based on a fraction of the max number of enemies
	 */
	TArray<int> Selection(TArray<UChromosome*>& Chromosomes, TArray<double>& CurrentHealthValues, TArray<double>& MaxHealthValues);


	/**
	 * Singular crossover point selection, randomly decided
	 */
	void Crossover(TArray<UChromosome*>& Chromosomes, TArray<int> indices);

	/**
	 * This function allows for weighting the chromosomes randomly in a given direction depending on current game events
	 */
	void WeightChromosomes(TArray<UChromosome*>& Chromosomes, bool bPlayerDead, int NumEnemiesKilledSinceLastDamage);

	/**
	 * If "grab bag" has traits inside, pull a random number of traits from it, otherwise, generate randomly
	 */
	void Mutation(TArray<UChromosome*>& Chromosomes);
	

private:
	// --- Error related functions ---
	static void NoAttributeTableReaderSubsystem();
};
