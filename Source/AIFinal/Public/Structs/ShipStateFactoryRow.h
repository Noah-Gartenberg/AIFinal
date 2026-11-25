// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Objects/Ship/ShipStateBase.h"
#include "UObject/Class.h"
#include "ShipStateFactoryRow.generated.h"

/**
 * This struct represents one row of data in a data table for the object factory
 * to create the ship states
 */
USTRUCT(BlueprintType,Blueprintable)
struct FShipStateFactoryRow : public FTableRowBase
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TSubclassOf<UShipStateBase> ShipStateClass;

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TObjectPtr<UDa_ShipStateData> ShipStateDataAsset;

	FShipStateFactoryRow() : FShipStateFactoryRow(UShipStateBase::StaticClass(),nullptr){}
	
	FShipStateFactoryRow(const TSubclassOf<UShipStateBase> ShipStateClass, UDa_ShipStateData* ShipStateDataAsset) :
		ShipStateClass(ShipStateClass), ShipStateDataAsset(ShipStateDataAsset) {}
};
