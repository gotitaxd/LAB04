// Fill out your copyright notice in the Description page of Project Settings.


#include "Bloques.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ABloques::ABloques()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	malla = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("malla"));
	RootComponent = malla;

}

// Called when the game starts or when spawned
void ABloques::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABloques::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

