// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/StaticMeshComponent.h" 
#include "EnemigoDona.generated.h"



UCLASS()
class LAB04_API AEnemigoDona : public APawn
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemigoDona();

protected:
	// Called when the game starts or when spawned
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* malla = nullptr;

	virtual void BeginPlay() override;

	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
private:
	float velo = 200.0f;
	bool bMover = true;
	FVector direccion;
	float tiempo;
	float velocidad = 300.0f;
	 float nuevaPosicion;
};
