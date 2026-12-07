// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/EnemySubsystem.h"

#include "Kismet/GameplayStatics.h"

UEnemySubsystem::UEnemySubsystem() : AllEnemies(TArray<AActor*>())
{
	AllEnemies = TArray<AActor*>();
}

void UEnemySubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	UGameplayStatics::GetAllActorsOfClass(&InWorld,EnemyBaseClass,AllEnemies);
}
