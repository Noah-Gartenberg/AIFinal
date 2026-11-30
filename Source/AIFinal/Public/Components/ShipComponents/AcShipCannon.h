// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ShipProjectile.h"
#include "Components/SceneComponent.h"
#include "AcShipCannon.generated.h"

class UNiagaraComponent;
class ACannonShotProjectile;
class UNiagaraSystem;

enum EShootState
{
	Dormant,
	Charging,
	// Shoot --- omitted since this is so short that it doesn't much matter
	Cooldown
};


/**
 * This class represents the ship's cannons --- it should have a reference to the projectile type
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AIFINAL_API UAcShipCannon : public USceneComponent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UNiagaraComponent> ParticleComponent;

	
private:
	double GameSecondsLastShootInputTime;

	int AmmoCount = 0;

protected:
	UPROPERTY(EditAnywhere,Category="Data")
	double MinShootSuccessTime = 2;

	UPROPERTY(EditAnywhere,Category="Data")
	double ChargeCooldownTime = 3;

	//An array of particles that each successive indice indicates that the charge time will be higher
	UPROPERTY(EditAnywhere,Category="Projectile|Particle")
	TArray<TSoftObjectPtr<UNiagaraSystem>> ShootParticlesArray;

	//A curve with x axis time and y axis charge particle index
	UPROPERTY(EditAnywhere,Category="Projectile|Particle")
	TSoftObjectPtr<UCurveFloat> ChargeTimeParticleIndexCurve;

	UPROPERTY(EditAnywhere,Category="Projectile|Particle")
	TSoftObjectPtr<UNiagaraSystem> ChargeParticle;

	UPROPERTY(EditAnywhere,Category="Projectile")
	TSubclassOf<ACannonShotProjectile> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Projectile|Spawn")
	FVector OffsetProjectileSpawn;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Projectile|Spawn")
	float ProjectileSpeed;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	int StartAmmoCount = 3;

	UPROPERTY(BlueprintAssignable)
	FOnProjectileExplode OnProjectileExplode;
private:
	UPROPERTY()
	TObjectPtr<ACannonShotProjectile> ProjectileRef;

protected:
	void StartCharge();

	int GetChargeParticle() const;
public:
	// Sets default values for this component's properties
	UAcShipCannon();


	/**
	 * Will increment current ammunition count by in count
	 * This shouldn't be called until the actual input is validated (TODO --- done in UI, butt this class should probably know what item it wants) 
	 * @param count 
	 */
	UFUNCTION()
	void InputWeaponAmmunition(int count);
	
	/**
	 * Tries to start charging, but will check the player inventory first for an item --- if missing, will not start charging
	 * @param Controller 
	 * @param Pawn 
	 */
	UFUNCTION()
	void TryStartCharge(AController* Controller,APawn* Pawn);
	

	void Shoot();
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
};
