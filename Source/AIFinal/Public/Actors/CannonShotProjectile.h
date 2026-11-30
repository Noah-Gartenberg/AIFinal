// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ShipProjectile.h"
#include "GameFramework/Actor.h"
#include "CannonShotProjectile.generated.h"

class UCurveVector;
class USphereComponent;
class UProjectileMovementComponent;
UCLASS(Blueprintable,BlueprintType)
class AIFINAL_API ACannonShotProjectile : public AActor,public IShipProjectile
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta=(AllowPrivateAccess=true))
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta=(AllowPrivateAccess=true))
	USphereComponent* Collision;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Components",meta=(AllowPrivateAccess=true))
	UNiagaraComponent* Particle;
private:
	FVector SpawnLocation;

	double ChargeTime;
	
protected:
	// --- Implementing ship projectile interface ---
	UPROPERTY(EditAnywhere,Category="Data")
	TSoftObjectPtr<UNiagaraSystem> FlightParticle;

	UPROPERTY(EditAnywhere,Category="Data")
	TSoftObjectPtr<UNiagaraSystem> HitParticle;

	//x axis is charge time, first channel is damage, second channel is DamageRadius, third channel is LiveDistance
	UPROPERTY(EditAnywhere,Category="Data")
	TSoftObjectPtr<UCurveVector> ShootInfo;
	
	UPROPERTY(EditAnywhere,Category="Data")
	float RadialForceOnHitMultiplier;

public:
	virtual UNiagaraSystem* GetProjectileParticle() override;
	virtual float GetHitDamageValue(float InChargeTime) override;
	virtual float GetDamageRadiusValue(float InChargeTime) override;
	virtual float GetLiveDistanceValue(float InChargeTime) override;

protected:
	
public:
	// Sets default values for this actor's properties
	ACannonShotProjectile();

	//a reference to owner's delegate
	UPROPERTY()
	FOnProjectileExplode OnProjectileExplode;
protected:
	//the function that actually registers a landed hit
	UFUNCTION()
	void OnShotLand(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//switches particle, applies radial damage, disables self at end
	void Explode();
	
	void Overshoot();

	virtual void Destroyed() override;


	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//Resets actor (hides particle component, turns off ticking, resets the particle 
	void ResetProjectile();

	//activates ticking, reveals particle component
	void Shoot(FVector Direction, float Speed, FOnProjectileExplode& InOnProjectileExplode, double InChargeTime);

};
