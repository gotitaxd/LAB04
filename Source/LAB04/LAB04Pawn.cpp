

// Copyright Epic Games, Inc. All Rights Reserved.

#include "LAB04Pawn.h"
#include "LAB04Projectile.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

const FName ALAB04Pawn::MoveForwardBinding("MoveForward");
const FName ALAB04Pawn::MoveRightBinding("MoveRight");
const FName ALAB04Pawn::FireForwardBinding("FireForward");
const FName ALAB04Pawn::FireRightBinding("FireRight");

ALAB04Pawn::ALAB04Pawn()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ShipMesh(TEXT("/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO"));

	ShipMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShipMesh"));
	RootComponent = ShipMeshComponent;
	ShipMeshComponent->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	ShipMeshComponent->SetStaticMesh(ShipMesh.Object);

	static ConstructorHelpers::FObjectFinder<USoundBase> FireAudio(TEXT("/Game/TwinStick/Audio/TwinStickFire.TwinStickFire"));
	FireSound = FireAudio.Object;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = 1200.f;
	CameraBoom->SetRelativeRotation(FRotator(-80.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	CameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;

	MoveSpeed = 1000.0f;
	GunOffset = FVector(90.f, 0.f, 0.f);
	FireRate = 0.1f;
	bCanFire = true;

	PrimaryActorTick.bCanEverTick = true;
}

void ALAB04Pawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	check(PlayerInputComponent);

	// 🔥 IMPORTANTE: Bind correcto
	PlayerInputComponent->BindAxis("MoveForward");
	PlayerInputComponent->BindAxis("MoveRight");
	PlayerInputComponent->BindAxis("FireForward");
	PlayerInputComponent->BindAxis("FireRight");
}

void ALAB04Pawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Leer input
	const float ForwardValue = GetInputAxisValue("MoveForward");
	const float RightValue = GetInputAxisValue("MoveRight");

	// DEBUG (puedes verlo en Output Log)
	UE_LOG(LogTemp, Warning, TEXT("Forward: %f Right: %f"), ForwardValue, RightValue);

	// Dirección de movimiento
	const FVector MoveDirection = FVector(ForwardValue, RightValue, 0.f).GetClampedToMaxSize(1.0f);

	// Movimiento final
	const FVector Movement = MoveDirection * MoveSpeed * DeltaSeconds;

	if (!Movement.IsNearlyZero())
	{
		const FRotator NewRotation = Movement.Rotation();
		FHitResult Hit;

		RootComponent->MoveComponent(Movement, NewRotation, true, &Hit);
		SetActorLocation(GetActorLocation() + Movement);

		if (Hit.IsValidBlockingHit())
		{
			const FVector Normal2D = Hit.Normal.GetSafeNormal2D();
			const FVector Deflection = FVector::VectorPlaneProject(Movement, Normal2D) * (1.f - Hit.Time);
			RootComponent->MoveComponent(Deflection, NewRotation, true);
		}
	}

	// Disparo (opcional)
	const float FireForwardValue = GetInputAxisValue("FireForward");
	const float FireRightValue = GetInputAxisValue("FireRight");
	const FVector FireDirection = FVector(FireForwardValue, FireRightValue, 0.f);

	FireShot(FireDirection);
}

void ALAB04Pawn::FireShot(FVector FireDirection)
{
	if (bCanFire && FireDirection.SizeSquared() > 0.0f)
	{
		const FRotator FireRotation = FireDirection.Rotation();
		const FVector SpawnLocation = GetActorLocation() + FireRotation.RotateVector(GunOffset);

		UWorld* const World = GetWorld();
		if (World)
		{
			World->SpawnActor<ALAB04Projectile>(SpawnLocation, FireRotation);

			World->GetTimerManager().SetTimer(
				TimerHandle_ShotTimerExpired,
				this,
				&ALAB04Pawn::ShotTimerExpired,
				FireRate
			);
		}

		if (FireSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
		}

		bCanFire = false;
	}
}

void ALAB04Pawn::ShotTimerExpired()
{
	bCanFire = true;
}