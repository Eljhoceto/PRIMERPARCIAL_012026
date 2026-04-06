#pragma once

#include "CoreMinimal.h"
#include "MuroBase.h"
#include "MuroIntermitente.generated.h"

UCLASS()
class NAVESLAB01USFX_API AMuroIntermitente : public AMuroBase
{
	GENERATED_BODY()

public:
	AMuroIntermitente();

protected:
	virtual void BeginPlay() override;

	// Variables para el control del tiempo (Encapsulamiento)
	float TiempoAcumulado;
	float Intervalo; // Cada cuántos segundos cambia
	bool bEsVisible;

public:
	// POLIMORFISMO: Redefinimos el efecto especial
	virtual void AplicarEfecto() override;

	virtual void Tick(float DeltaTime) override;
};