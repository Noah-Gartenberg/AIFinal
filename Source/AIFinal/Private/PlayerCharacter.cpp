// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "AIFinal.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


void APlayerCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	Move(MovementVector.X, MovementVector.Y);
}

void APlayerCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input --- invert look pitch to ensure forwards is down
	Look(LookAxisVector.X, LookAxisVector.Y);
}

void APlayerCharacter::JetpackInput(const FInputActionValue& Value)
{
	//UE_LOG(LogTemp,Warning,TEXT("Jetpack Input"));
	float JetpackDirection = FMath::Sign(Value.Get<float>());
	if (JetpackActive)
	{
		Jetpack(JetpackDirection);
		
	}
}

void APlayerCharacter::Move(float Right, float Forward)
{
	//TODO: handle as forces while flying and move input on 
	//TODO: Also use controller/camera rotation, not actor rotation
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right*MoveMultiplier);
		AddMovementInput(GetActorForwardVector(), Forward*MoveMultiplier);
	}
}

void APlayerCharacter::Look(float Yaw, float Pitch)
{
	//TODO: Handle as torque while flying, and this on ground.
	//TODO: Handle the pesky "rotation in midair problem" (quaternions)
	//TODO: Should be some modifier for rotation that can be multiplied in
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw * YawChangeMultiplier);
		AddControllerPitchInput(Pitch * PitchChangeMultiplier);
	}
}

void APlayerCharacter::Jetpack(float Direction)
{
	//FVector newUp = GetControlRotation().RotateVector(FVector(0, 0, 1));
	AddMovementInput(GetActorUpVector(),Direction*MoveMultiplier);
}

// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
}

void APlayerCharacter::AddMappingContext(ULocalPlayer* TheLocalPlayer,UInputMappingContext* Context, int Priority)
{
	if (ErrorCheck(Context) || ErrorCheck(Priority))
	{
		UE_LOG(LogAIFinal, Error, TEXT("ADetachableController::AddMappingContext --- either context was null/invalid, or priority of %d was bad"), Priority);
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(TheLocalPlayer))
	{
		Subsystem->AddMappingContext(Context,Priority);
	}
}

void APlayerCharacter::RemoveMappingContext(ULocalPlayer* TheLocalPlayer,UInputMappingContext* Context)
{
	if (ErrorCheck(Context))
	{
		UE_LOG(LogAIFinal, Error, TEXT("ADetachableController::AddMappingContext ---  context was null/invalid"));
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(TheLocalPlayer))
	{
		Subsystem->RemoveMappingContext(Context);
	}
}


void APlayerCharacter::RemoveMappings(ULocalPlayer* TheLocalPlayer)
{
	this->RemoveMappingContext(TheLocalPlayer,InputMappingContext);
}

void APlayerCharacter::AddMappings(ULocalPlayer* TheLocalPlayer)
{
	this->AddMappingContext(TheLocalPlayer,InputMappingContext,InputContextPriority);
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//Crouch input handling
		//EnhancedInputComponent->BindAction(CrouchAction,ETriggerEvent::Triggered,this,&APlayerCharacter::CrouchInput);

		//Jetpack input
		EnhancedInputComponent->BindAction(JetpackAction,ETriggerEvent::Ongoing,this,&APlayerCharacter::JetpackInput);
		//EnhancedInputComponent->BindAction(JetpackCanceled,ETriggerEvent::Triggered,this,&APlayerCharacter::JetpackCut);

		//movement
		EnhancedInputComponent->BindAction(MoveAction,ETriggerEvent::Triggered,this,&APlayerCharacter::MoveInput);

		//look
		EnhancedInputComponent->BindAction(LookAction,ETriggerEvent::Triggered,this,&APlayerCharacter::LookInput);
	}
}

void APlayerCharacter::ActivateJetpack()
{
	JetpackActive = true;
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	bUseControllerRotationPitch = true;
}

void APlayerCharacter::DeactivateJetpack()
{
	JetpackActive = false;
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	bUseControllerRotationPitch = false;
}

