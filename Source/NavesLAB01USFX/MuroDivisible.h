#pragma once

#include "CoreMinimal.h"
#include "MuroBase.h"
#include "MuroDivisible.generated.h"

UCLASS()
class NAVESLAB01USFX_API AMuroDivisible : public AMuroBase
{
	GENERATED_BODY()

public:
	AMuroDivisible();

protected:
	virtual void BeginPlay() override;

	float TiempoParaDividir;
	float TiempoAcumulado;
	bool bYaSeDividio; // Para que solo lo haga UNA vez

public:
	// POLIMORFISMO: El efecto de este muro es "reproducirse"
	virtual void AplicarEfecto() override;

	virtual void Tick(float DeltaTime) override;
};