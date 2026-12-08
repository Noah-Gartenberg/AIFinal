// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/EvolutionSubsystem.h"

#include "GeneticAlgorithm.h"
#include "Objects/Chromosome.h"
#include "Structs/Attribute.h"
#include "Subsystem/AttributeTableReaderSubsystem.h"

bool UEvolutionSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	return this->GetClass()->IsInBlueprint() && Super::ShouldCreateSubsystem(Outer);
}

void UEvolutionSubsystem::ExecuteEvolution(TArray<UChromosome*>& Chromosomes,TArray<double>& CurrentHealthValues, TArray<double>& MaxHealthValues, bool bPlayerDead, int NumEnemiesKilledSinceLastDamage)
{
	TArray<int> indices = Selection(Chromosomes, CurrentHealthValues, MaxHealthValues);
	Crossover(Chromosomes, indices);

	//TODO: Weight attributes such that enemies become slightly less dangerous if player died and much stronger after a sufficient number of enemies killed since last evolution
	WeightChromosomes(Chromosomes,bPlayerDead,NumEnemiesKilledSinceLastDamage);
	
	Mutation(Chromosomes);
}

void UEvolutionSubsystem::OnChromosomeDestroyed(UChromosome* Killed)
{
	if (!Killed)
	{
		UE_LOG(LogTemp, Warning, TEXT("Chromosome is null"));
		return;
	}
	//before removing it, get its attributes
	TArray<FAttribute> PassedOnAttributes = Killed->GetReplicatedAttributes();
	for (int i = 0; i < PassedOnAttributes.Num(); i++)
	{
		MutationAttributeGrabBag.Add(PassedOnAttributes[i]);
	}
}

TArray<int> UEvolutionSubsystem::Selection(TArray<UChromosome*>& Chromosomes,TArray<double>& CurrentHealthValues, TArray<double>& MaxHealthValues)
{
	//ensure is even number 
	
	TArray<int> SelectionIndices = TArray<int>();
	for (int i = 0; i < Chromosomes.Num(); i++)
	{
		//Selection based on health remaining and a curve that requires access to the actor health
		double HealthPercent = CurrentHealthValues[i]/MaxHealthValues[i];
		SelectionIndices.Add(SelectionLikelihoodPerHealth->GetFloatValue(HealthPercent) * Chromosomes[i]->GetAttributesNum());
	}
	return SelectionIndices;
}

TObjectPtr<UChromosome> UEvolutionSubsystem::CreateRandomChromosomeInstance(int NumAttributesInChromosome)
{
	UAttributeTableReaderSubsystem* AttributeTableReaderSubsystem = GetGameInstance()->GetSubsystem<UAttributeTableReaderSubsystem>();
	if (!AttributeTableReaderSubsystem)
	{
		NoAttributeTableReaderSubsystem();
		return nullptr;
	}
	
	TArray<FAttribute> CreatedAttributes;
	AttributeTableReaderSubsystem->GenerateNRandomAttributes(NumAttributesInChromosome,CreatedAttributes);
	
	TObjectPtr<UChromosome> NewChromosome = Cast<UChromosome>(NewObject<UChromosome>(this));
	NewChromosome->SetAttributes(CreatedAttributes);
	return NewChromosome;
}

void UEvolutionSubsystem::Crossover(TArray<UChromosome*>& Chromosomes,TArray<int> indices)
{
	//since it has to be even to avoid issues, will just not evolve the odd one --- which could be interesting for diversity
	
	//crossover formula: select a random even assortment of chromosomes, and select and do crossover
	int CrossoverIterations = Chromosomes.Num() % 2 == 0 ? Chromosomes.Num() : Chromosomes.Num() - 1;
	for (int i = 0; i < CrossoverIterations; i++)
	{
		
		//if the index that it replaces is more than the successive one, start from index 0 and move forward; else, start at index n and move to index
		bool bIndexMoreThanHalf = indices[i] <= indices[i+1];
		TArray<FAttribute> GetCutAttributesI = Chromosomes[i]->GetCrossoverAttributes(bIndexMoreThanHalf, indices[i]);
		TArray<FAttribute> GetCutAttributesIPlusOne = Chromosomes[i]->GetCrossoverAttributes(bIndexMoreThanHalf,indices[i+1]);
		
		Chromosomes[i]->RemoveAttributesCrossover(bIndexMoreThanHalf,indices[i]);
		Chromosomes[i]->TryAddAttributesCrossover(bIndexMoreThanHalf,indices[i],GetCutAttributesIPlusOne);
		Chromosomes[i+1]->RemoveAttributesCrossover(bIndexMoreThanHalf,indices[i+1]);
		Chromosomes[i+1]->TryAddAttributesCrossover(bIndexMoreThanHalf,indices[i+1],GetCutAttributesI);
	}
}

void UEvolutionSubsystem::WeightChromosomes(TArray<UChromosome*>& Chromosomes, bool bPlayerDead, int NumEnemiesKilledSinceLastDamage)
{
	// Less dangerous <=== (-1) direction (+1) ===> more dangerous
	int direction = 0;
	//How much the added value should be scaled before adding by the max or min possible amount (for when want new values to be more consistently big in a direction)
	double Multiplier = 1;
	if (bPlayerDead)
	{
		direction = -1;
		//Not keeping multiplier at 1 because player died --- want it to shift dramatically down enough that this won't happen
		Multiplier = 1.15;
	}
	else if (NumEnemiesKilledSinceLastDamage > EnemiesGetStrongerThreshold)
	{
		direction = 1;
		//small multiplier because don't want them getting that much more noticeably difficult
		Multiplier = .65;
	}

	if (direction == 0)
	{
		//No point in making enemies generally more OR less dangerous
		return;
	}
	
	for (int i = 0; i < Chromosomes.Num(); i++)
	{
		Chromosomes[i]->AddDirectedRandomDeltaToAttributeValues(direction, Multiplier);
	}
}

void UEvolutionSubsystem::Mutation(TArray<UChromosome*>& Chromosomes)
{

	//loop through each chromosome, and generate a few indices to mutate, and pass them in along with randomly generated mutation attributes
	//do not have to exist in the chromosome already
	for (int i = 0; i < Chromosomes.Num(); i++)
	{
		int NumIndices = FMath::RandRange(0,Chromosomes.Num());
		TArray<int> MutationIndices = TArray<int>();
		for (int j = 0; j < NumIndices; j++)
		{
			//yes, theoretically can get repeats, and I am fine with that...
			MutationIndices.Add(FMath::RandRange(0,Chromosomes.Num()));
		}
		
		TArray<FAttribute> Mutations;
		if (MutationAttributeGrabBag.Num() > NumIndices)
		{
			Mutations = TArray<FAttribute>();
			for (int j = 0; j < NumIndices; j++)
			{
				//recirculate old mutations in case they are worth having
				Mutations.Add(MutationAttributeGrabBag.Pop());
			}
		}
		else
		{
			UAttributeTableReaderSubsystem* AttributeTableReaderSubsystem = GetGameInstance()->GetSubsystem<UAttributeTableReaderSubsystem>();
			if (AttributeTableReaderSubsystem)
			{
				NoAttributeTableReaderSubsystem();
				return; 
			}
			AttributeTableReaderSubsystem->GenerateNRandomAttributes(NumIndices, Mutations);
		}

		for (int k = 0; k < MutationIndices.Num(); k++)
		{
			//apply mutations
			Chromosomes[k]->ModifyOrAddAttributeAtIndex(Mutations[k],MutationIndices[k]);
		}
	}
}

void UEvolutionSubsystem::NoAttributeTableReaderSubsystem()
{
	UE_LOG(LogGeneticAlgorithm,Error,TEXT("No AttributeTableReaderSubsystem Could be Found"));
}
