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
	 * A data table containing a list of the basic attributes that the 
	 */
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Chromosome")
	TObjectPtr<UDataTable> ChromosomeAttributeTable;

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
	 * An array of references to all active chromosomes --- update as they get added or removed, and execute evolution
	 */
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Chromosome|Genetics")
	TArray<TObjectPtr<UChromosome>> AllActiveChromosomes;

	/**
	 * An array of free floating attributes --- update as they get added or removed, and execute evolution
	 */
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Chromosome|Genetics")
	TArray<FAttribute> AttributeGrabBag;

	

	//because selection is evaluated based on health and the player having died, I need to be able to pass that information back to here, associated with the actual actors who died --- um actually...
	//what if I didn't? What if I just tracked if the player recently died & how many enemies they killed?
public:
	
	/**
	 * Executes all steps of the genetic algorithm, with variance for if the player is alive or not ---
	 * should be executed each ime the player dies and every so often when an enemy is killed
	 * Selection
	 * Crossover
	 * Mutation
	 * @param bPlayerDead 
	 * @param NumEnemiesKilled
	 * @param EnemyHealthSurvivalCurve
	 * @param HealthComponents 
	 */
	UFUNCTION(BlueprintCallable)
	void ExecuteEvolution(bool bPlayerDead, int NumEnemiesKilled, UCurveFloat* EnemyHealthSurvivalCurve, TArray<UActorComponent*> HealthComponents);


	// --- Methods for birth and death

	//called when enemies are born/created
	void AddChromosome(UChromosome* NewChromosome);

	//called when enemies are killed
	void OnChromosomeDestroyed(UChromosome* Killed);
private:
	/**
	 * Does the selection process by iterating through all of the enemy health components, and the closer the enemy is to death --- without being dead --- the more likely they are to be selected
	 * Will select a specific subset of the population based on a fraction of the max number of enemies
	 */
	TArray<int> Selection();

	TArray<FAttribute> GenerateNRandomAttributes(int NumAttributes, bool bWeightStronger, bool bWeightWeaker);

	/**
	 * 
	 * @return a chromosome instance with a random smattering of attributes of a certain amount
	 */
	TObjectPtr<UChromosome> CreateRandomChromosomeInstance(int NumAttributesInChromosome);

	/**
	 * Singular crossover point selection, randomly decided
	 */
	void Crossover(TArray<int> indices);

	/**
	 * If "grab bag" has traits inside, pull a random number of traits from it, otherwise, generate randomly
	 */
	void Mutation();

	/**
	 * Generates a ranom attribute
	 * @param NumAttributesInRandAttribute 
	 * @param AttributeTableRows
	 * @param bWeightStronger
	 * @param bWeightWeaker 
	 * @return 
	 */
	FAttribute GenerateRandomAttribute(int NumAttributesInRandAttribute, TArray<FAttributeTableRow*> AttributeTableRows,
	                                   bool bWeightStronger, bool
	                                   bWeightWeaker);
	
public:
	/**
	 * Validates an inputted attribute
	 * @return True if the inputted attribute guid exists in the ChromosomeAttributeTable, and false otherwise 
	 */
	bool AttributeIsValid(const FAttribute& Attribute) const;
};
