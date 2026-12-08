// Fill out your copyright notice in the Description page of Project Settings.


#include "Objects/Chromosome.h"

#include "GeneticAlgorithm.h"
#include "Structs/Attribute.h"
#include "Subsystem/AttributeTableReaderSubsystem.h"

//removed to maintain proper separation of data
//Maybe move to a function library
// #include "Subsystem/EvolutionSubsystem.h"
//
// bool UChromosome::ContainsAttributeThorough(const FAttribute& Attribute) const
// {
// 	return GetWorld()->GetGameInstance()->GetSubsystem<UEvolutionSubsystem>()->AttributeIsValid(Attribute) && ContainsAttributeLazy(Attribute);
// }

bool UChromosome::TryAddAttribute(FAttribute& Attribute)
{
	if (AttributeList.Contains(Attribute))
	{
		return false;
	}
	AttributeList.Add(Attribute);
	return true;
}

void UChromosome::TryRemoveAttribute(FAttribute& Attribute)
{
	AttributeList.Remove(Attribute);
}

void UChromosome::TryRemoveAttribute(FGuid AttributeGuid)
{
	for (int i = 0; i < AttributeList.Num(); i++)
	{
		if (AttributeList[i].GetGuid() == AttributeGuid)
		{
			AttributeList.RemoveAt(i);
		}
	}
}

void UChromosome::ModifyAttribute(FAttribute& InAttribute)
{
	if (!ContainsAttributeLazy(InAttribute))
	{
		UE_LOG(LogGeneticAlgorithm,Warning,TEXT("The attribute %s with guid %s did not already exist in the chromosome list"),
			*InAttribute.GetName().ToString(),*InAttribute.GetGuid().ToString());
		return;
	}
	
	//if it is there, then 1) find its equivalent, 2) add to its value the amount in the in attribute
	for (int i = 0; i < AttributeList.Num(); i++)
	{
		if (AttributeList[i].GetGuid() == InAttribute.GetGuid())
		{
			AttributeList[i].SetValue(AttributeList[i].GetValue() + InAttribute.GetValue());
		}
	}
	
}

void UChromosome::ModifyOrAddAttributeAtIndex(FAttribute& InAttribute, int index)
{
	if (!ContainsAttributeLazy(InAttribute))
	{
		//add at index
		if (index >= AttributeList.Num())
		{
			AttributeList.Emplace(InAttribute);
		}
		else
		{
			AttributeList.Insert(InAttribute,index);
		}
		return;
	}

	//otherwise, modify
	ModifyAttribute(InAttribute);
	
}

void UChromosome::SetAttributes(TArray<FAttribute>& Attributes)
{
	AttributeList = Attributes;
}

bool UChromosome::ContainsAttributeLazy(FAttribute& Attribute) const
{
	return AttributeList.Contains(Attribute);
}

bool UChromosome::ContainsAttributeLazy(const FGuid& AttributeGuid) const
{
	for (int i = 0; i < AttributeList.Num(); i++)
	{
		if (AttributeList[i].GetGuid() == AttributeGuid)
		{
			return true;
		}
	}
	return false;
}

TArray<FAttribute> UChromosome::GetReplicatedAttributes()
{
	TArray<FAttribute> ReplicatedAttributes = TArray<FAttribute>();
	for (int i = 0; i < AttributeList.Num(); i++)
	{
		if (FMath::RandRange(0,1) >= AttributeReplicationLikelihood)
		{
			ReplicatedAttributes.Add(AttributeList[i]);
		}
	}
	return ReplicatedAttributes;
}

void UChromosome::RemoveAttributesCrossover(bool bRemoveBackHalfOfAttributes, int index)
{
	//clamp set first to ensure that it won't go out of bounds
	index = FMath::Clamp(index,0,AttributeList.Num()-1);
	
	int startingIndex = bRemoveBackHalfOfAttributes ? index : 0;
	int endingIndex = bRemoveBackHalfOfAttributes ? AttributeList.Num()-1 : index;

	//count down to avoid out of bounds error
	int currIndex = endingIndex;

	//because could be removing, decrease value to avoid out of bounds errors
	while (currIndex > startingIndex && currIndex > AttributeList.Num())
	{
		//kinda overkill but whatever
		TryRemoveAttribute(AttributeList[currIndex].GetGuid());
		currIndex--;
	}
}

TArray<FAttribute> UChromosome::GetCrossoverAttributes(bool bRemoveBackHalfOfAttributes, int index)
{
	//clamp set first to ensure that it won't go out of bounds
	index = FMath::Clamp(index,0,AttributeList.Num()-1);
	
	int startingIndex = bRemoveBackHalfOfAttributes ? index : 0;
	int endingIndex = bRemoveBackHalfOfAttributes ? AttributeList.Num()-1 : index;

	//count down to avoid out of bounds error
	int currIndex = startingIndex;

	//array to be returned
	TArray<FAttribute> CrossoverArray = TArray<FAttribute>();
	
	//because could be adding, increase value to avoid out of bounds errors
	while (currIndex < endingIndex  && currIndex < AttributeList.Num())
	{
		CrossoverArray.Add(AttributeList[currIndex]);
		currIndex++;
	}

	return CrossoverArray;
}

void UChromosome::TryAddAttributesCrossover(bool bRemoveBackHalfOfAttributes, int index,
	TArray<FAttribute>& AttributesToAdd)
{
	//clamp set first to ensure that it won't go out of bounds
	index = FMath::Clamp(index,0,AttributeList.Num()-1);
	
	int startingIndex = bRemoveBackHalfOfAttributes ? index : 0;

	//count down to avoid out of bounds error
	int currIndex = startingIndex;

	//because could be adding, increase value to avoid out of bounds errors
	for (FAttribute& Attribute : AttributesToAdd)
	{
		ModifyOrAddAttributeAtIndex(Attribute,currIndex);
		currIndex++;
	}
}

void UChromosome::AddDirectedRandomDeltaToAttributeValues(int Direction,double Multiplier)
{
	for (int i = 0; i < AttributeList.Num(); i++)
	{
		AttributeList[i].AddRandomDeltaValue(Direction,Multiplier);
	}
}

double UChromosome::GetAttributeValueThorough(const FGuid& AttributeGuid) const
{
	for (FAttribute attribute : AttributeList)
	{
		if (attribute.GetGuid() == AttributeGuid)
		{
			return attribute.GetValue();
		}
	}
	UAttributeTableReaderSubsystem* AttributeReaderSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UAttributeTableReaderSubsystem>();
	if (AttributeReaderSubsystem)
	{
		return AttributeReaderSubsystem->GetDefaultValueOfAttribute(AttributeGuid);
	}
	//in case the subsystem isn't found
	return 0;
}

double UChromosome::GetAttributeValueLazy(const FAttribute& Attribute) const
{
	return GetAttributeValueLazy(Attribute.GetGuid());
}

double UChromosome::GetAttributeValueLazy(const FGuid& AttributeGuid) const
{
	//if attribute doesn't exist, return as such
	if (!ContainsAttributeLazy(AttributeGuid))
	{
		UE_LOG(LogGeneticAlgorithm, Warning, TEXT("Set does not contain attribute with GUID %s"),
			   *AttributeGuid.ToString());
		return 0;
	}
	return GetAttributeValueThorough(AttributeGuid);
}

