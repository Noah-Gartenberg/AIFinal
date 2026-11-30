// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/ShipComponents/AcShipCannon.h"

#include "AIFinal.h"
#include "ShipProjectile.h"
#include "NiagaraComponent.h"
#include "Actors/CannonShotProjectile.h"


// Sets default values for this component's properties
UAcShipCannon::UAcShipCannon()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
	AmmoCount = StartAmmoCount;
}

void UAcShipCannon::InputWeaponAmmunition(int count)
{
	if (count <= 0)
	{
		UE_LOG(LogAIFinal,Warning,TEXT("Count can not be less than zero"));
		return;
	}
	AmmoCount += count;
}

void UAcShipCannon::TryStartCharge(AController* Controller, APawn* Pawn)
{
	if (AmmoCount < 0)
	{
		
	}
	StartCharge();
}

void UAcShipCannon::StartCharge()
{
	ParticleComponent->SetAsset(ChargeParticle.LoadSynchronous());
	ParticleComponent->Activate();
	GameSecondsLastShootInputTime = GetWorld()->GetTimeSeconds();
}

int UAcShipCannon::GetChargeParticle() const
{
	if (ChargeTimeParticleIndexCurve == nullptr || GameSecondsLastShootInputTime == 0)
	{
		return -1;
	}
	return (int) ChargeTimeParticleIndexCurve->GetFloatValue(GetWorld()->GetTimeSeconds()-GameSecondsLastShootInputTime);
}

void UAcShipCannon::Shoot()
{
	ACannonShotProjectile* Projectile = Cast<ACannonShotProjectile>(CreateDefaultSubobject("Projectile",ProjectileClass,ProjectileClass,true,false));
	Projectile->SetActorLocationAndRotation(GetComponentLocation()+OffsetProjectileSpawn,GetComponentRotation());
	double ChargeTime = GetWorld()->GetTimeSeconds() - GameSecondsLastShootInputTime;
	Projectile->Shoot(GetForwardVector(),ProjectileSpeed,OnProjectileExplode,ChargeTime);
	GameSecondsLastShootInputTime = 0;
	ParticleComponent->Deactivate();
	int ParticleIndex = GetChargeParticle();
	ParticleComponent->SetAsset(ShootParticlesArray[ParticleIndex >= 0 ? ParticleIndex : 0].LoadSynchronous());
	ParticleComponent->Activate();
}


// Called when the game starts
void UAcShipCannon::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

