// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/EnemyPawn.h"


// Sets default values
AEnemyPawn::AEnemyPawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AEnemyPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEnemyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AEnemyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AEnemyPawn::Destroyed()
{

	if (OnEnemyDied.IsBound())
	{
		OnEnemyDied.Broadcast(this,Chromosome);
		OnEnemyDied.Clear();
	}

	Super::Destroyed();
}

UChromosome* AEnemyPawn::GetChromosome() const
{
	return Chromosome;
}

void AEnemyPawn::SetChromosome(UChromosome* InChromosome)
{
	//If not already null, then set it to the inputted pointer
	if (!this->Chromosome)
	{
		this->Chromosome = InChromosome;
	}
}

