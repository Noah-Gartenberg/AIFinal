// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/CannonShotProjectile.h"
#include "NiagaraComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "ShipProjectile.h"
#include "Curves/CurveVector.h"


UNiagaraSystem* ACannonShotProjectile::GetProjectileParticle()
{return HitParticle.LoadSynchronous();}

float ACannonShotProjectile::GetHitDamageValue(const float InChargeTime)
{
	return ShootInfo.LoadSynchronous()->GetVectorValue(InChargeTime).X;
}

float ACannonShotProjectile::GetDamageRadiusValue(const float InChargeTime)
{
	return ShootInfo.LoadSynchronous()->GetVectorValue(InChargeTime).Y;
}

float ACannonShotProjectile::GetLiveDistanceValue(const float InChargeTime)
{
	return ShootInfo.LoadSynchronous()->GetVectorValue(InChargeTime).Z;
}

// Sets default values
ACannonShotProjectile::ACannonShotProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void ACannonShotProjectile::OnShotLand(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Explode();
}

// Called when the game starts or when spawned
void ACannonShotProjectile::BeginPlay()
{
	Super::BeginPlay();

	SpawnLocation = GetActorLocation();
	Collision->OnComponentBeginOverlap.AddDynamic(this,&ACannonShotProjectile::OnShotLand);
}

void ACannonShotProjectile::Explode()
{
	
	TArray<AActor*> IgnoreActors = TArray<AActor*>();
	ProjectileMovement->StopMovementImmediately();
	Particle->DeactivateImmediate();
	Particle->SetAsset(HitParticle.LoadSynchronous());
	Particle->Activate();
	UGameplayStatics::ApplyRadialDamage(GetWorld(),GetHitDamageValue(ChargeTime),GetActorLocation(),GetDamageRadiusValue(ChargeTime),nullptr,IgnoreActors);
}

void ACannonShotProjectile::Overshoot()
{
	Explode();
}

void ACannonShotProjectile::Destroyed()
{
	Collision->OnComponentBeginOverlap.Clear();
	Super::Destroyed();
}

// Called every frame
void ACannonShotProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//check if distance from current location is too far from the start location, and if so, delete
	if (FVector::Distance(GetActorLocation(), SpawnLocation) > GetLiveDistanceValue(ChargeTime))
	{
		Overshoot();
	}
}

void ACannonShotProjectile::ResetProjectile()
{
	ChargeTime = -1;
	Particle->DeactivateImmediate();
	this->SetActorTickEnabled(false);
	SetActorLocation(SpawnLocation);
}

void ACannonShotProjectile::Shoot(FVector Direction, float Speed,FOnProjectileExplode& InOnProjectileExplode, double InChargeTime)
{
	this->ChargeTime = InChargeTime;
	this->OnProjectileExplode = InOnProjectileExplode;
	SpawnLocation = GetActorLocation();
	ProjectileMovement->Velocity = Direction * Speed;
	Particle->SetAsset(FlightParticle.LoadSynchronous());
	Particle->Activate();
	this->SetActorTickEnabled(true);
}

