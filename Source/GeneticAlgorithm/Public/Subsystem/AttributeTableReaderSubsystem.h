// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AttributeTableReaderSubsystem.generated.h"

struct FAttributeTableRow;
struct FAttribute;
/**
 * This class is in charge of reading from the Data table(s? -- @date:12/7/2026, a thought I had would be to separate physical capability attributes from behavior attributes) that store attributes
 * and storing the list (s?) of the structs
 *
 * This class should decouple the data table from the evolution system and the chromosome, even though both classes need this
 */

UCLASS(Abstract,Blueprintable,BlueprintType)
class GENETICALGORITHM_API UAttributeTableReaderSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()


private:
	//storing this so that if a guid is sought, then an invalid one can be returned if none are found
	FGuid InvalidAttributeGuid;
protected:
	/**
	 * A data table containing a list of the basic attributes that the
	 * Considering hard coding the file path but not considering it that strongly
	 */
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Attributes Table Reference")
	TSoftObjectPtr<UDataTable> AttributeTable;

	/**
	 * The set of all unique attributes in the table --- should be created at the beginning of runtime via
	 * the attributes in the table
	 */
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Attributes")
	TArray<FAttributeTableRow> AttributeEntries;
protected:
	//Need to intiialize Attribute Entries
	UAttributeTableReaderSubsystem();
private:
	/**
	 * Sets up AttributeEntries set by reading in the attribute table
	 */
	void ReadInAttributeTable();

public:
	//method to read in all data
	//Need to read the data table and create the array of structs
	//so apparently initialize event is fired before subsystems are initialized
	virtual void CallStartUp();
protected:

	//so apparently initialize event is fired before subsystems are initialized
	
	//Need to read the data table and create the array of structs
	//virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	//virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	

	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

public:
	/**
	 * Validates an inputted attribute
	 * @param Attribute The attribute
	 * @return True if the inputted attribute guid exists in the table, and false otherwise 
	 */
	bool AttributeIsValid(const FAttribute& Attribute) const;

	/**
	 * Validates an inputted attribute
	 * @param AttributeGuid the guid of the attribute to check for
	 * @return True if the inputted attribute guid exists in the table, and false otherwise 
	 */
	bool AttributeIsValid(const FGuid& AttributeGuid) const;

	/**
	 * This method will find the guid of an attribute if it exists with the name inputted
	 * @param AttributeName 
	 * @return 
	 */
	FGuid& GetAttributeGuidFromName(FText& AttributeName);

	/**
	 * 
	 * @param AttributeGuid 
	 * @return Returns the default value of the inputted Attribute with guid of the guid
	 */
	double GetDefaultValueOfAttribute(FGuid AttributeGuid);

	/**
	 * 
	 * @param Attribute
	 * @return Returns the default value of the inputted Attribute
	 */
	double GetDefaultValueOfAttribute(const FAttribute& Attribute);

	/**
	 * creates a random attribute based on what is inside of the ChromosomeAttributeTable/UniqueAttributeEntities
	 * The value of the attribute will be within 2 max ranges and at least 1 min range for that variable
	 * @param OutAttribute
	 */
	void GenerateRandomAttribute(FAttribute& OutAttribute);

	 /**
	 * creates NumAttributes random attributes based on what is inside of the ChromosomeAttributeTable/UniqueAttributeEntities
	 * The value of each attribute will be within 2 max ranges and at least 1 min range for that variable
	 * @param NumAttributes
	 * @param OutAttributes
	 */
	void GenerateNRandomAttributes(int NumAttributes, TArray<FAttribute>& OutAttributes);
};
