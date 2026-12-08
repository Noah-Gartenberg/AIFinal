// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enums/NumericValueType.h"
#include "UObject/Class.h"
#include "AttributeTableRow.generated.h"

/**
 * This class will be used to create the data table rows that will actually instantiate the 
 */
USTRUCT(Blueprintable,BlueprintType)
struct FAttributeTableRow : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FGuid Guid;
	UPROPERTY(EditAnywhere)
	FText AttributeName;
	UPROPERTY(EditAnywhere)
	TEnumAsByte<ENumericValueType> Type;

	UPROPERTY(EditAnywhere)
	double LowerInclusiveValue;
	UPROPERTY(EditAnywhere)
	double UpperInclusiveValue;
	UPROPERTY(EditAnywhere)
	double DefaultValue;

public:
	// --- These variables aren't in the attributes because no class should actually be mutating itself; the subsystem should handle that, and the subsystem uses this table ---
	UPROPERTY(EditAnywhere)
	double MinMutateAmount;
	UPROPERTY(EditAnywhere)
	double MaxMutateAmount;

	FAttributeTableRow() : FAttributeTableRow(FGuid(),FText(),ENumericValueType::Integer,INT_MIN,INT_MAX,0.0f,0,INT_MAX) {}
	FAttributeTableRow(FGuid Guid, const FText& AttributeName, ENumericValueType Type, double LowerInclusiveValue, double UpperInclusiveValue, double DefaultValue,double MinMutateAmount,double MaxMutateAmount) :
		Guid(Guid), AttributeName(AttributeName),Type(Type),LowerInclusiveValue(LowerInclusiveValue),UpperInclusiveValue(UpperInclusiveValue), DefaultValue(DefaultValue), MinMutateAmount(MinMutateAmount), MaxMutateAmount(MaxMutateAmount) {}
};
