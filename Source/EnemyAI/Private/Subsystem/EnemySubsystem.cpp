// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/EnemySubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "GeneticAlgorithm/Public/Subsystem/EvolutionSubsystem.h"
#include "Subsystem/AttributeTableReaderSubsystem.h"

UEnemySubsystem::UEnemySubsystem() : AllEnemies(TArray<AActor*>())
{
	AllEnemies = TArray<AActor*>();
	ResetEnemyAndPlayerDeathDamageTrackingVariables();
}

void UEnemySubsystem::ResetEnemyAndPlayerDeathDamageTrackingVariables()
{
	EnemiesDeadSinceLastEvolution = 0;
	EnemiesKilledBeforePlayerDamaged = 0;
}

void UEnemySubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	//See AttributeTableReaderSubsystem for why I can't just rely on its inherited Initialize() method...
	UAttributeTableReaderSubsystem* TableReaderSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UAttributeTableReaderSubsystem>();
	TableReaderSubsystem->CallStartUp();

	UGameplayStatics::GetAllActorsOfClass(&InWorld,EnemyBaseClass,AllEnemies);

	for (int i = 0; i < AllEnemies.Num(); i++)
	{
		Cast<AEnemyPawn>(AllEnemies[i])->OnEnemyDied.AddDynamic(this,&UEnemySubsystem::OnEnemyDead);
	}

	SetUpAllEnemyChromosomes();
}

void UEnemySubsystem::SetUpAllEnemyChromosomes()
{
	UEvolutionSubsystem* EvolutionSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UEvolutionSubsystem>();
	for (int i = 0; i < AllEnemies.Num(); i++)
	{
		Cast<IEvolveable>(AllEnemies[i])->SetChromosome(EvolutionSubsystem->CreateRandomChromosomeInstance(BaseNumAttributes));
	}
}

void UEnemySubsystem::OnEnemyDead(APawn* DeadPawn, UChromosome* ChromosomeReference)
{
	UEvolutionSubsystem* EvolutionSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UEvolutionSubsystem>();
	EvolutionSubsystem->OnChromosomeDestroyed(ChromosomeReference);

	AllEnemies.Remove(DeadPawn);
	EnemiesDeadSinceLastEvolution++;
	EnemiesKilledBeforePlayerDamaged++;

	if (EnemiesDeadSinceLastEvolution > EnemyDeathEvolutionThreshold)
	{
		TriggerEvolution(false);
		ResetEnemyAndPlayerDeathDamageTrackingVariables();
	}
}

bool UEnemySubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	return this->GetClass()->IsInBlueprint() && Super::ShouldCreateSubsystem(Outer);
}

void UEnemySubsystem::OnPlayerDied()
{
	TriggerEvolution(true);
	
}

void UEnemySubsystem::OnPlayerDamaged()
{
	EnemiesKilledBeforePlayerDamaged = 0;
}

void UEnemySubsystem::TriggerEvolution(bool bPlayerDied)
{
	TArray<UChromosome*> Chromosomes = TArray<UChromosome*>();
	for (int i = 0; i < AllEnemies.Num(); i++)
	{
		TScriptInterface<IEvolveable> Reference = AllEnemies[i];
		Chromosomes.Add(Reference->GetChromosome());
	}

	//TODO: UPDATE with actual health variables once interface done
	TArray<double> CurrentHealthValues = TArray<double>();
	for (int i = 0; i < AllEnemies.Num(); i++)
	{
		CurrentHealthValues.Add(FMath::RandRange(0,100));
	}
	
	TArray<double> MaxHealthValues = TArray<double>();
	for (int i = 0; i < AllEnemies.Num(); i++)
	{
		MaxHealthValues.Add(100);
	}

	UEvolutionSubsystem* EvolutionSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UEvolutionSubsystem>();
	EvolutionSubsystem->ExecuteEvolution(Chromosomes,CurrentHealthValues,MaxHealthValues,bPlayerDied,EnemiesKilledBeforePlayerDamaged);
}

