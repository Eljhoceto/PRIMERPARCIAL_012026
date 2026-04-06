#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoTerrestre.generated.h"

UCLASS()
class NAVESLAB01USFX_API AEnemigoTerrestre : public AEnemigo
{
    GENERATED_BODY()

public:
    // NUEVO: Constructor para definir que este enemigo es un CUBO
    AEnemigoTerrestre();

protected:
    virtual void BeginPlay() override;

public:
    virtual void CargarRuta() override;
};