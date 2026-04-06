// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAereo.generated.h"

UCLASS()
class NAVESLAB01USFX_API AEnemigoAereo : public AEnemigo
{
    GENERATED_BODY()

public:
    AEnemigoAereo(); // Para la malla

protected:
    virtual void BeginPlay() override; // Para la velocidad

public:
    // Borramos el Tick de aquí porque usaremos el del padre
    virtual void CargarRuta() override; // Para el ZigZag
};
