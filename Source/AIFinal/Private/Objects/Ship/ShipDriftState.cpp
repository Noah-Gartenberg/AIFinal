// Fill out your copyright notice in the Description page of Project Settings.


#include "Objects/Ship/ShipDriftState.h"

FVector UShipDriftState::CalculateCentripetalForce(UStaticMeshComponent* PhysicsComponent, FVector TurningAngleRadians)
{
	//Centripetal force formula:
	//F_c = m(v^2)/r | F_c = mrw^2 (sigma)
	//therefore, r = mv^2/F_c
	//https://www.physics.stackexchange.com/questions/112301/calculating-the-rate-at-which-a-car-turns
	//I know v (tangential velocity)
	//omega is v/r (of turn)
	//radius of turn is found from steering geometry, but can be simplified to
	//l/tan(theta), where l is the wheelbase of the car and theta the steering angle
	//assume wheelbase is 1
	constexpr float Wheelbase = 1;
	FVector TurnRadius = FVector(
		Wheelbase/FMath::Tan(TurningAngleRadians.X),
		Wheelbase/FMath::Tan(TurningAngleRadians.Y),
		Wheelbase/FMath::Tan(TurningAngleRadians.Z)
		);
	const float Mass = PhysicsComponent->GetMass();
	const FVector Velocity = PhysicsComponent->GetOwner()->GetVelocity();
	const FVector CentripetalForce = Mass * FMath::Square(Velocity) / TurnRadius;
	return CentripetalForce;
}

FVector UShipDriftState::GetDrag(UStaticMeshComponent* PhysicsComponent, float DragCoefficient, FVector TurningAngleRadians)
{
	return Super::GetDrag(PhysicsComponent, DragCoefficient, TurningAngleRadians) + CalculateCentripetalForce(PhysicsComponent, TurningAngleRadians);
}
