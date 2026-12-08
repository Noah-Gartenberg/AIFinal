// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/AttributeTableReaderSubsystem.h"

#include "GeneticAlgorithm.h"
#include "Structs/Attribute.h"
#include "Structs/AttributeTableRow.h"

UAttributeTableReaderSubsystem::UAttributeTableReaderSubsystem()
{
	AttributeEntries = TArray<FAttributeTableRow>();

	//ensures that the guid is invalid
	InvalidAttributeGuid = FGuid::NewGuid();
	InvalidAttributeGuid.Invalidate();
}

void UAttributeTableReaderSubsystem::ReadInAttributeTable()
{
	//temp variable necessary because I can't have an array of pointers to structs in the header
	TArray<FAttributeTableRow*> TempRows;
	AttributeTable.LoadSynchronous()->GetAllRows(FString(), TempRows);
	for (int i = 0; i < TempRows.Num(); i++)
	{
		AttributeEntries.Add(*TempRows[i]);
	}
}

void UAttributeTableReaderSubsystem::CallStartUp()
{
	//game instance calls the Initialize event before subsystems are made... goody...
	//source: https://forums.unrealengine.com/t/game-instance-subsystem-not-initialized-during-gameinstance-event-init/1257768/2
	
	//Set up the array of attributes
	ReadInAttributeTable();
}

bool UAttributeTableReaderSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	return this->GetClass()->IsInBlueprint() && Super::ShouldCreateSubsystem(Outer);
}

bool UAttributeTableReaderSubsystem::AttributeIsValid(const FAttribute& Attribute) const
{
	return AttributeIsValid(Attribute.GetGuid());
}

bool UAttributeTableReaderSubsystem::AttributeIsValid(const FGuid& AttributeGuid) const
{
	for (FAttributeTableRow AttributeData : AttributeEntries)
	{
		if (AttributeData.Guid == AttributeGuid)
		{
			return true;
		}
	}
	return false;
	
}

FGuid& UAttributeTableReaderSubsystem::GetAttributeGuidFromName(FText& AttributeName)
{
	for (FAttributeTableRow& AttributeData : AttributeEntries)
	{
		if (AttributeName.EqualTo(AttributeData.AttributeName))
		{
			return AttributeData.Guid;
		}
	}
	return InvalidAttributeGuid;
}

double UAttributeTableReaderSubsystem::GetDefaultValueOfAttribute(FGuid AttributeGuid)
{
	for (FAttributeTableRow AttributeData : AttributeEntries)
	{
		if (AttributeData.Guid == AttributeGuid)
		{
			return AttributeData.DefaultValue;
		}
	}

	UE_LOG(LogGeneticAlgorithm,Error,TEXT("Attribute with GUID %s does not exist"), *AttributeGuid.ToString());
	return DBL_MIN;
}

double UAttributeTableReaderSubsystem::GetDefaultValueOfAttribute(const FAttribute& Attribute)
{
	return GetDefaultValueOfAttribute(Attribute.GetGuid());
}

void UAttributeTableReaderSubsystem::GenerateRandomAttribute(FAttribute& OutAttribute)
{
	int RandomAttributeIndex = FMath::RandRange(0, AttributeEntries.Num() - 1);

	double StartValue = AttributeEntries[RandomAttributeIndex].DefaultValue;

	//add random value to start
	//assuming min random value is not about steps or value snapping ... because I forgot...
	double StartVariationAmount = FMath::RandRange(
		AttributeEntries[RandomAttributeIndex].MinMutateAmount,
		2 * AttributeEntries[RandomAttributeIndex].MaxMutateAmount);
	int VariationDirection = FMath::RandBool() ? 1 : -1;
	
	OutAttribute = FAttribute(
		AttributeEntries[RandomAttributeIndex].Guid,
		AttributeEntries[RandomAttributeIndex].AttributeName,
		AttributeEntries[RandomAttributeIndex].Type,
		AttributeEntries[RandomAttributeIndex].LowerInclusiveValue,
		AttributeEntries[RandomAttributeIndex].UpperInclusiveValue,
		AttributeEntries[RandomAttributeIndex].DefaultValue + (VariationDirection * StartVariationAmount),
		AttributeEntries[RandomAttributeIndex].MinMutateAmount,
		AttributeEntries[RandomAttributeIndex].MaxMutateAmount
	);
	
}

void UAttributeTableReaderSubsystem::GenerateNRandomAttributes(int NumAttributes, TArray<FAttribute>& OutAttributes)
{
	OutAttributes = TArray<FAttribute>();
	for (int i = 0; i < NumAttributes; i++)
	{
		FAttribute TempAttribute;
		GenerateRandomAttribute(TempAttribute);
		OutAttributes.Add(TempAttribute);
	}
}
