// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoDona.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/KismetMathLibrary.h"	

// Sets default values
AEnemigoDona::AEnemigoDona()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	malla = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("malla"));	
	RootComponent = malla;	
}

// Called when the game starts or when spawned
void AEnemigoDona::BeginPlay()
{
	Super::BeginPlay();
	direccion = UKismetMathLibrary::RandomUnitVector();
	tiempo = 2.0f;
	
// Called every frame

void AEnemigoDona::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

		// Mover enemigo
		FVector nuevaPosicion = GetActorLocation() + direccion * velocidad * DeltaTime;
		SetActorLocation(nuevaPos);

		// Reducir tiempo
		tiempoCambio -= DeltaTime;

		// Cambiar dirección
		if (tiempoCambio <= 0)
		{
			direccion = UKismetMathLibrary::RandomUnitVector();
			tiempoCambio = 2.0f;
		}

	// Desplazamiento según la velocidad y DeltaTime
	const float Desplaz = velo * DeltaTime;

	if (bMover)
	{
		NuevaPos.X += Desplaz;
		if (nuevaPosicion.X >= 200)
		{
			nuevaPosicion.X = 200;
			bMover = false;
		}
	}
	else
	{
		NuevaPos.X -= Desplaz;
		if (NuevaPos.X <= MinX)
		{
			NuevaPos.X = MinX;
			bMover = true;
		}
	}

	// Aplicar la componente X calculada a la Location final
	Location.X = NuevaPos.X;

	// Setear la nueva posición una única vez
	SetActorLocation(Location);
}

