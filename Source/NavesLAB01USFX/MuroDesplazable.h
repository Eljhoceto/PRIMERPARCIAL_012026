#pragma once

#include "CoreMinimal.h"
#include "MuroBase.h"
#include "MuroDesplazable.generated.h"

UCLASS()
class NAVESLAB01USFX_API AMuroDesplazable : public AMuroBase
{
	GENERATED_BODY()

public:
	AMuroDesplazable();

protected:
	virtual void BeginPlay() override;

	// Variables para el movimiento (Encapsulamiento)
	FVector PosicionInicial;
	float DistanciaMaxima;
	float Direccion; // 1 para derecha, -1 para izquierda
	float Velocidad;

public:
	virtual void Tick(float DeltaTime) override;

	// AQUÍ le decimos que vamos a usar el método del padre
	virtual void AplicarEfecto() override;
};