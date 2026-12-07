// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/EvolutionSubsystem.h"

#include "Objects/Chromosome.h"
#include "Structs/Attribute.h"
#include "Structs/AttributeTableRow.h"

void UEvolutionSubsystem::ExecuteEvolution(bool bPlayerDead, int NumEnemiesKilled,
	UCurveFloat* EnemyHealthSurvivalCurve, TArray<UActorComponent*> HealthComponents)
{
	TArray<int> indices = Selection();
	Crossover(indices);
	Mutation();
}

void UEvolutionSubsystem::AddChromosome(UChromosome* NewChromosome)
{
	if (!NewChromosome)
	{
		UE_LOG(LogTemp, Warning, TEXT("Chromosome is null"));
		return;
	}
	if (AllActiveChromosomes.Contains(NewChromosome))
	{
		UE_LOG(LogTemp, Warning, TEXT("Chromosome already exists"));
		return;
	}

	AllActiveChromosomes.Add(NewChromosome);
}

void UEvolutionSubsystem::OnChromosomeDestroyed(UChromosome* Killed)
{
	if (!Killed)
	{
		UE_LOG(LogTemp, Warning, TEXT("Chromosome is null"));
		return;
	}
	if (!AllActiveChromosomes.Contains(Killed))
	{
		UE_LOG(LogTemp, Warning, TEXT("Chromosome is not in the list"));
		return;
	}
	//before removing it, get its attributes
	TArray<FAttribute> PassedOnAttributes = Killed->GetReplicatedAttributes();
	for (int i = 0; i < PassedOnAttributes.Num(); i++)
	{
		AttributeGrabBag.Add(PassedOnAttributes[i]);
		
	}
	AllActiveChromosomes.Remove(Killed);
	
}

TArray<int> UEvolutionSubsystem::Selection()
{
	//ensure is even number 
	
	TArray<int> SelectionIndices = TArray<int>();
	for (int i = 0; i < AllActiveChromosomes.Num(); i++)
	{
		//Selection based on health remaining and a curve that requires access to the actor health
		SelectionIndices.Add(SelectionLikelihoodPerHealth->GetFloatValue(/* TODO: Actor Health*/ 0) * AllActiveChromosomes[i]->GetAttributesNum());
	}
	return SelectionIndices;
	
}

TArray<FAttribute> UEvolutionSubsystem::GenerateNRandomAttributes(int NumAttributes, bool bWeightStronger,
                                                                  bool bWeightWeaker)
{
	TArray<FAttribute> AttributesList = TArray<FAttribute>();
	TArray<FAttributeTableRow*> AttributeTableRows;
	ChromosomeAttributeTable->GetAllRows(FString(),AttributeTableRows);
	
	//making the list of attributes
	for (int index = 0; index < NumAttributes; index++)
	{
		//pick a random attribute in the table and add it in
		FAttribute tempAttribute = GenerateRandomAttribute(NumAttributes, AttributeTableRows, bWeightStronger, bWeightWeaker);

		AttributesList.Add(tempAttribute);
	}
	return AttributesList;
}

FAttribute UEvolutionSubsystem::GenerateRandomAttribute(int NumAttributesInRandAttribute,
                                                        TArray<FAttributeTableRow*> AttributeTableRows,
                                                        bool bWeightStronger, bool bWeightWeaker)
{
	int i = FMath::RandRange(0, NumAttributesInRandAttribute);

	double MutateAmount = FMath::RandRange(-1 * AttributeTableRows[i]->MaxMutateAmount, AttributeTableRows[i]->MaxMutateAmount);
	//doesn't guarantee will be weaker, but does ensure that it changes a little at minimum
	if (bWeightStronger)
	{
		MutateAmount += FMath::RandRange(2 * AttributeTableRows[i]->MinMutateAmount, 2 * AttributeTableRows[i]->MaxMutateAmount);
	}
	if (bWeightWeaker)
	{
		MutateAmount += FMath::RandRange(-2 * AttributeTableRows[i]->MaxMutateAmount, -2 * AttributeTableRows[i]->MinMutateAmount);
	}
	
	FAttribute tempAttribute = FAttribute(
		AttributeTableRows[i]->Guid,
		AttributeTableRows[i]->AttributeName,
		AttributeTableRows[i]->Type,
		AttributeTableRows[i]->LowerInclusiveValue,
		AttributeTableRows[i]->UpperInclusiveValue,
		AttributeTableRows[i]->DefaultValue + MutateAmount
	);
	return tempAttribute;
}

TObjectPtr<UChromosome> UEvolutionSubsystem::CreateRandomChromosomeInstance(int NumAttributesInChromosome)
{
	TArray<FAttribute> AttributesList = GenerateNRandomAttributes(NumAttributesInChromosome, false, false);
	TObjectPtr<UChromosome> NewChromosome = CreateDefaultSubobject<UChromosome>(FName());
	NewChromosome->SetAttributes(AttributesList);
	return NewChromosome;
}

void UEvolutionSubsystem::Crossover(TArray<int> indices)
{
	//since it has to be even to avoid issues, a guard clause to ensure no OOB errors
	if (AllActiveChromosomes.Num() % 2 == 1)
	{
		//generate a random chromosome and stuff it in for crossover's sake
		static constexpr int NumAttributesInRandAttribute = 7; 
		indices.Add(FMath::RandRange(0,NumAttributesInRandAttribute));
		AllActiveChromosomes.Add(CreateRandomChromosomeInstance(NumAttributesInRandAttribute));
	}
	
	//crossover formula: select a random even assortment of chromosomes, and select and do crossover
	for (int i = 0; i < AllActiveChromosomes.Num(); i++)
	{
		
		//if the index that it replaces is more than the successive one, start from index 0 and move forward; else, start at index n and move to index
		bool bIndexMoreThanHalf = indices[i] <= indices[i+1];
		TArray<FAttribute> GetCutAttributesI = AllActiveChromosomes[i]->GetCrossoverAttributes(bIndexMoreThanHalf, indices[i]);
		TArray<FAttribute> GetCutAttributesIPlusOne = AllActiveChromosomes[i]->GetCrossoverAttributes(bIndexMoreThanHalf,indices[i+1]);
		
		AllActiveChromosomes[i]->RemoveAttributesCrossover(bIndexMoreThanHalf,indices[i]);
		AllActiveChromosomes[i]->TryAddAttributesCrossover(bIndexMoreThanHalf,indices[i],GetCutAttributesIPlusOne);
		AllActiveChromosomes[i+1]->RemoveAttributesCrossover(bIndexMoreThanHalf,indices[i+1]);
		AllActiveChromosomes[i+1]->TryAddAttributesCrossover(bIndexMoreThanHalf,indices[i+1],GetCutAttributesI);
	}
	
}

void UEvolutionSubsystem::Mutation()
{

	//loop through each chromosome, and generate a few indices to mutate, and pass them in along with randomly generated mutation attributes
	//do not have to exist in the chromosome already
	for (int i = 0; i < AllActiveChromosomes.Num(); i++)
	{
		int NumIndices = FMath::RandRange(0,AllActiveChromosomes.Num());
		TArray<int> MutationIndices = TArray<int>();
		for (int j = 0; j < NumIndices; j++)
		{
			//yes, theoretically can get repeats, and I am fine with that...
			MutationIndices.Add(FMath::RandRange(0,AllActiveChromosomes.Num()));
		}
		
		TArray<FAttribute> Mutations;
		if (AttributeGrabBag.Num() > NumIndices)
		{
			Mutations = TArray<FAttribute>();
			for (int j = 0; j < NumIndices; j++)
			{
				//recirculate old mutations in case they are worth having
				Mutations.Add(AttributeGrabBag.Pop());
			}
		}
		else
		{
			//TODO: If the player died, then actually ensure everything reduces
			//TODO: if the player has killed a lot since their last death, then make them all stronger only
			Mutations = GenerateNRandomAttributes(NumIndices, false, false);
		}

		for (int k = 0; k < MutationIndices.Num(); k++)
		{
			//apply mutations
			AllActiveChromosomes[k]->ModifyOrAddAttributeAtIndex(Mutations[k],MutationIndices[k]);
		}
	}
}

bool UEvolutionSubsystem::AttributeIsValid(const FAttribute& Attribute) const
{
	TArray<FAttributeTableRow*> AttributeRows;
	//Know what? Memory schmemory --- I do not feel like figuring out how to find the value without loading it all into memory.
	ChromosomeAttributeTable->GetAllRows(FString(),AttributeRows);
	for (FAttributeTableRow* TableRow : AttributeRows)
	{
		if (TableRow->Guid == Attribute.GetGuid())
		{
			return true;
		}
	}
	return false;
}
