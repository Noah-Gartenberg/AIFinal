// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NumericValueType.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum ENumericValueType : uint8
{
	Integer,
	Float,
	Double,
};
