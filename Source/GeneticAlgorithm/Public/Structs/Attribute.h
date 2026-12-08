// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enums/NumericValueType.h"
#include "UObject/Class.h"
#include "Attribute.generated.h"

/**
 * This class will describe the basics of an attribute (a character, in a grammar) that will make up a chromosome to implement
 * the genetic algorithm parts.
 *
 * I still want to figure out a way to differentiate behavioral evolution vs genetic evolution, and how to handle physical improvement too
 * What I'd like to do is make it actually evolve, in a scientific meaning, rather than in the eugenecist meaning where things just "evolve" to be "better" towards the goals
 *
 * There is no natural selection, only pure dumb luck and weighting the luck; selection does not happen, things just survive.
 *
 * This class will be implemented mainly in a data table to serve as a factory of attributes
 *
 * Each attribute has a numeric value associated, and an FGuid GUID associated. This ensures that
 * a) The name and guid ensures that the value's meaning is not dependent on the index in the chromosome that it's at
 * b) The GUID means that the name can change without breaking things
 *
 * The value itself needs three values:
 * A Minimum value (inclusive)
 * A Maximum value (inclusive)
 * A value (inclusive)
 *
 * It will also need a setter that can clamp the value when it's changed to this value
 *
 * Because I can't be bothered to figure out generic types, I'm going to store everything as a double, and just cast
 * Yes this is a bad choice, but I can't find any documentation for doing template classes, and UE5 apparently has some kind of unique functionality in it for them
 * so I don't want to mess things up (source: https://dev.epicgames.com/documentation/unreal-engine/epic-cplusplus-coding-standard-for-unreal-engine#naming-conventions --- scroll down to the one about templates)
 *
 * What info I was planning to use came from:
 * - https://stackoverflow.com/questions/67010387/how-to-use-concept-to-restrict-typename-to-numeric-c20-features
 * - https://stackoverflow.com/questions/14294267/class-template-for-numeric-types
 */
//template<class T> concept Numeric = std::is_arithmetic_v<T>;
USTRUCT(BlueprintType)
struct FAttribute
{
	GENERATED_BODY()

//protected:
public: //for display purposes
	FGuid Guid;
	FText AttributeName;
	ENumericValueType Type;

	//Lower inclusive value can not be set
	double LowerInclusiveValue;
	double UpperInclusiveValue;
	double Value;
	//the maximum amount that the variable is allowed to change each time it is changed some random amount
	double MinChangeAmount;
	//the minimum amount that the variable is allowed to change each time it is changed some random amount
	double MaxChangeAmount;

protected:
	// --- These classes ensure that the lower inclusive value is not greater than the upper inclusive one and vice versa ---
	
	bool ValidateLowerInclusiveValue(double NewLowerInclusiveValue) const;
	bool ValidateUpperInclusiveValue(double NewUpperInclusiveValue) const;
public:

	FAttribute();

	FAttribute(FGuid NewGuid,FText NewName,ENumericValueType NewType, double NewLowerInclusiveValue, double NewUpperInclusiveValue, double NewValue,double MinimumChangeAmount, double MaximumChangeAmount);
	
public:
	FGuid GetGuid() const;
	FText GetName() const;
	ENumericValueType GetType() const;
	double GetLowerInclusiveValue() const;
	double GetUpperInclusiveValue() const;
	double GetValue() const;
	double GetMinChangeAmount() const;
	double GetMaxChangeAmount() const;

	/**
	 * This class needs to clamp the new value between the lower and higher values, and then cast it to the type of variable
	 * @param NewValue 
	 */
	void SetValue(double NewValue);
	/**
	 * Makes up random delta value and adds it to the current value
	 */
	void AddRandomDeltaValue(int Direction, double Multiplier);

	bool operator==(const FGuid& OtherGuid) const
	{
		return Guid == OtherGuid;
	}
	
	bool operator==(const FAttribute& Other) const
	{
		return Equals(Other);
	}

	bool Equals(const FAttribute& Other) const
	{
		return Guid == Other.Guid;
	}
};

FORCEINLINE uint32 GetTypeHash(const FAttribute& TheAttribute)
{
	//hash should be based on guid so attributes with same guid don't collide
	return GetTypeHash(TheAttribute.GetGuid());
}