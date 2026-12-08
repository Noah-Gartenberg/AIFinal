// Fill out your copyright notice in the Description page of Project Settings.


#include "Structs/Attribute.h"

#include "GeneticAlgorithm.h"

bool FAttribute::ValidateLowerInclusiveValue(double NewLowerInclusiveValue) const
{
	return NewLowerInclusiveValue <= UpperInclusiveValue;
}

bool FAttribute::ValidateUpperInclusiveValue(double NewUpperInclusiveValue) const
{
	return UpperInclusiveValue >= LowerInclusiveValue;
}

FAttribute::FAttribute(): FAttribute(FGuid(),FText(),ENumericValueType::Integer, INT_MIN, INT_MAX,0,0,INT_MAX)
{}

FAttribute::FAttribute(FGuid NewGuid, FText NewName, ENumericValueType NewType, double NewLowerInclusiveValue,
                           double NewUpperInclusiveValue, double NewValue, double MinimumChangeAmount, double MaximumChangeAmount):
	Guid(NewGuid), Type(NewType)
{
	LowerInclusiveValue = NewLowerInclusiveValue;
	if (!ValidateUpperInclusiveValue(NewUpperInclusiveValue))
	{
		UE_LOG(LogGeneticAlgorithm,Error,TEXT("Upper inclusive value needs to be more than the lower inclusive value; setting upper inclusive value to be lower inclusive value"));
		NewUpperInclusiveValue = LowerInclusiveValue;
	}
	UpperInclusiveValue = NewUpperInclusiveValue;

	if (MaximumChangeAmount < MinimumChangeAmount)
	{
		UE_LOG(LogGeneticAlgorithm,Error,TEXT("The maximum change amount was inputtted as less than the minimum change amount; they were set as equivalent"));
		//worst comes to worst, this should just be the same value
		MaximumChangeAmount = MinimumChangeAmount;
	}
	MinChangeAmount = MinimumChangeAmount;
	MaxChangeAmount = MaximumChangeAmount;
	SetValue(NewValue);
}

FGuid FAttribute::GetGuid() const
{return Guid;}

FText FAttribute::GetName() const
{return AttributeName;}

ENumericValueType FAttribute::GetType() const
{return Type;}

double FAttribute::GetLowerInclusiveValue() const
{return LowerInclusiveValue;}

double FAttribute::GetUpperInclusiveValue() const
{return UpperInclusiveValue;}

double FAttribute::GetValue() const
{return Value;}

double FAttribute::GetMinChangeAmount() const
{
	return MinChangeAmount;
}

double FAttribute::GetMaxChangeAmount() const
{
	return MaxChangeAmount;
}

void FAttribute::SetValue(double NewValue)
{
	if (Value == NewValue) return;

	Value = FMath::Clamp(NewValue,LowerInclusiveValue,UpperInclusiveValue);
	switch (Type)
	{
	case ENumericValueType::Integer:
		Value = (int)Value;
		break;
	case ENumericValueType::Float:
		Value = (float)Value;
		break;
	case ENumericValueType::Double:
		Value = (double)Value;
		break;
	default:
		break;
	}
}

void FAttribute::AddRandomDeltaValue(int Direction, double Multiplier)
{
	if (Direction > 1 || Direction < 0)
	{
		Direction = FMath::Sign(Direction);
	}
	
	double deltaMagnitude = FMath::RandRange(MinChangeAmount,MaxChangeAmount) * Multiplier;
	SetValue(deltaMagnitude + GetValue());
}
