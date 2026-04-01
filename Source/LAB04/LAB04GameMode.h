// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LAB04GameMode.generated.h"

class AEnemigo;

UCLASS()
class LAB04_API LAB04GameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    LAB04GameMode();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    // Almacena punteros a los enemigos
    TArray<AEnemigo*> Enemigos;

    // Handle para el timer 
    FTimerHandle TimerCirculo;
    FTimerHandle TimerExplosion;
    // Renombrar la función para evitar ambigüedad con el array
    void FormarCirculo();
    void Explotar();
};






