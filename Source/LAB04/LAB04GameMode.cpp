// Copyright Epic Games, Inc. All Rights Reserved.

#include "LAB04GameMode.h"
#include "LAB04Pawn.h"
#include "EnemigoDona.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

//CONSTRUCTOR

LAB04GameMode::LAB04GameMode()
{
	// set default pawn class to our character class
	DefaultPawnClass = ALAB04Pawn ::StaticClass();

	// Habilita que este GameMode reciba llamadas a Tick.
	PrimaryActorTick.bCanEverTick = true;
}

void LAB04GameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World) return;

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	FVector PosJugador = PlayerPawn->GetActorLocation();

	// Spawn 10 naves y agregar a array
	for (int32 i = 0; i < 20; i++)
	{
		float X = (i % 5) * 200;
		float Y = (i / 5) * 200;
		FVector PosSpawn = FVector(X, Y, 200);

		AEnemigoDona* NuevoEnemigo = GetWorld()->SpawnActor<AEnemigoDona>(AEnemigoDona::StaticClass(), PosSpawn, FRotator::ZeroRotator);

		if (NuevoEnemigo)
		{
			NuevoEnemigo->Movimiento = i % 4;
			float Angulo = i * (360.0f / 20);
			NuevoEnemigo->PosicionEstrella = PosJugador + FVector(400 * FMath::Cos(FMath::DegreesToRadians(Angulo)), 400 * FMath::Sin(FMath::DegreesToRadians(Angulo)), 100);
			Enemigos.Add(NuevoEnemigo);
		}
	}
	
	//formar la circulo
	GetWorldTimerManager().SetTimer(TimerCirculo, this, &LAB04GameMode::FormarCirculo, 20.0f, false);
	//explosicion
	GetWorldTimerManager().SetTimer(TimerExplosion, this, &LAB04GameMode::Explotar, 30.0f, false);
}

void LAB04GameMode::FormarCirculo()
{
	FVector Centro = FVector(0, 0, 200);

	for (int i = 0; i < Enemigos.Num(); i++)
	{
		float Angulo = i * (360.0f / 20);

		float Radio;

		if (i % 2 == 0)
			Radio = 300; // punta estrella
		else
			Radio = 120; // interior estrella

		float X = Radio * FMath::Cos(FMath::DegreesToRadians(Angulo));
		float Y = Radio * FMath::Sin(FMath::DegreesToRadians(Angulo));

		FVector Posicion = Centro + FVector(X, Y, 0);
		Enemigos[i]->PosicionEstrella = Posicion;
		Enemigos[i]->Estado = 2;
		Enemigos[i]->SetActorLocation(Posicion);
	}
}

void LAB04GameMode::Explotar()
{
	for (int i = 0; i < Enemigos.Num();i++)
	{
		if (Enemigos[i])
		{
			Enemigos[i]->Estado = 3;
		}
	}
}

void LAB04GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UE_LOG(LogTemp, VeryVerbose, TEXT("LAB04GameMode::Tick DeltaTime=%f"), DeltaTime);
}
