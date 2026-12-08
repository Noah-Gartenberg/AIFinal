// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Structs/Attribute.h"
#include "UObject/Object.h"
#include "Chromosome.generated.h"

struct FAttribute;
/**
 * This class stores a list of attributes locally per actor and a reference to this chromosome in the evolution subsystem.
 * It will also expose methods for evaluating attributes and for mutating and for peeling off a set amount
 */
UCLASS(Blueprintable,BlueprintType)
class GENETICALGORITHM_API UChromosome : public UObject
{
	GENERATED_BODY()
public: //For display purposes
	/**
	 * Disallow duplicate attributes
	 * Stores list of attributes per a chromosome
	 * If a specific attribute can not be found, then use its default value from the table
	 * and if that can't be found, use zero
	 */
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Attributes", meta=(AllowPrivateAccess=true,ShowOnlyInnerProperties))
	TArray<FAttribute> AttributeList;

protected:
	/**
	 * The likelihood of traits to be passed on
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Attributes",meta=(ClampMax=1,ClampMin=0))
	float AttributeReplicationLikelihood;

public:
	// --- Set of methods for adding or removing Attributes ---

	/**
	 * Will try to add an attribute to the Attribute Set
	 * @param Attribute 
	 * @return Returns true if successful and false otherwise
	 */
	bool TryAddAttribute(FAttribute& Attribute);

	/**
	 * Will try to remove an attribute from the attribute set
	 * @param Attribute 
	 * @return true if successful and false otherwise
	 */
	void TryRemoveAttribute(FAttribute& Attribute);
	
	/**
	 * Will try to remove an attribute from the attribute set
	 * @param AttributeGuid
	 * @return true if successful and false otherwise
	 */
	void TryRemoveAttribute(FGuid AttributeGuid);
	

	// --- Set of methods for modifying attributes for mutation and other things ---
	
	/**
	 * This method will not add the In attribute if the attribute is not already in the list;
	 * it will modify (re: add the value of the in attribute to the value of that attribute otherwise)
	 * @param InAttribute 
	 */
	void ModifyAttribute(FAttribute& InAttribute);

	/**
	 * This method will add the In attribute if the attribute is not already in the list
	 * or it will modify (re: add the value of the in attribute to the value of that attribute otherwise)
	 * @param InAttribute 
	 */
	void ModifyOrAddAttributeAtIndex(FAttribute& InAttribute,int index);


	/**
	 * This method can be used to override each attribute in the Attribute Set
	 * Yes this is a terrible idea for a method, but I'm ignoring that
	 * @param Attributes 
	 */
	void SetAttributes(TArray<FAttribute>& Attributes);
public:
	/**
	 * Checks if an attribute exists with the Guid of the inputted attribute in the big attribute table,
	 * and then if so, checks if the attribute is actually contained in the AttributeSet --- 
	 * @param Attribute 
	 * @return Returns true if the attribute could exist in the attribute set AND actually is in this attribute set
	 */
	//removed to maintain proper separation of data
	//Maybe move to a function library
	//bool ContainsAttributeThorough(const FAttribute& Attribute) const;

	/**
	 * Checks only if an attribute exists in the attribute set and not in the overall table
	 * @param Attribute 
	 * @return true if the attribute exists in the attribute set, false otherwise
	 */
	bool ContainsAttributeLazy(FAttribute& Attribute) const;
	 /**
	 * Checks only if an attribute with a guid of attribute guid exists in the attribute set and not in the overall table
	 * @param AttributeGuid
	 * @return true if the attribute exists in the attribute set, false otherwise
	 */
	bool ContainsAttributeLazy(const FGuid& AttributeGuid) const;

	int GetAttributesNum() const {return AttributeList.Num();}
	
	/**
	 * The set of attributes that will randomply be picked to be added to the "grab bag" when this chromosome dies
	 * @return 
	 */
	TArray<FAttribute> GetReplicatedAttributes();

public:
	// --- methods used in mutation ---

	/**
	 * Removes attributes during crossover for genetic function
	 * @param bRemoveBackHalfOfAttributes if true, removes back half of attributes, if false, removes front half
	 * @param index the index to do the cutting at
	 */
	void RemoveAttributesCrossover(bool bRemoveBackHalfOfAttributes, int index);

	/**
	 * 
	 * @param bRemoveBackHalfOfAttributes if true, removes back half of attributes, if false, removes front half
	 * @param index the index to do the cutting at
	 * @return Returns a list of attributes based on how the crossover functions so that the variables are saved
	 */
	TArray<FAttribute> GetCrossoverAttributes(bool bRemoveBackHalfOfAttributes, int index);

	/**
	 * Adds (or attempts to add) the attributes in the list Attributes to add --- should actually call modify method
	 * @param bRemoveBackHalfOfAttributes if true, removes back half of attributes, if false, removes front half
	 * @param index the index to do the cutting at
	 * @param AttributesToAdd 
	 */
	void TryAddAttributesCrossover(bool bRemoveBackHalfOfAttributes, int index, TArray<FAttribute>& AttributesToAdd);

	/**
	 * This function will add a random delta value to each attribute based on the direction, where (see below)
	 *  Less dangerous <=== (-1) direction (+1) ===> more dangerous
	 *
	 *  Each attribute will figure out for itself how much to vary itself by
	 * @param Direction
	 * @param Multiplier 
	 */
	void AddDirectedRandomDeltaToAttributeValues(int Direction, double Multiplier);
	

protected:
	/**
	 * Function that actually finds the value of the attribute --- if it doesn't exist, then go and check with the Attribute table reader subsystem
	 * @param AttributeGuid 
	 * @return 
	 */
	UFUNCTION()
	double GetAttributeValueThorough(const FGuid& AttributeGuid) const;
public:
	/**
	 * Verifies the attribute guid exists in the set, and then returns its value, or 0 ---- should have checked if it existed first
	 * @param Attribute
	 * @return 
	 */
	double GetAttributeValueLazy(const FAttribute& Attribute) const;
	/**
	 * Verifies the attribute guid exists in the set, and then returns its value, or 0 ---- should have checked if it existed first
	 * @param AttributeGuid 
	 * @return 
	 */
	double GetAttributeValueLazy(const FGuid& AttributeGuid) const;
};
