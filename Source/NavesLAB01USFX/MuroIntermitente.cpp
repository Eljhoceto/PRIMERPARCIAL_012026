#include "MuroIntermitente.h"
#include "Components/StaticMeshComponent.h"

AMuroIntermitente::AMuroIntermitente()
{
	PrimaryActorTick.bCanEverTick = true;
	Intervalo = 2.0f; // Cambia cada 2 segundos
	TiempoAcumulado = 0.0f;
	bEsVisible = true;

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("Material'/Game/StarterContent/Materials/M_Glass.M_Glass'"));
	if (MaterialAsset.Succeeded())
	{
		MallaMuro->SetMaterial(0, MaterialAsset.Object);
	}
}

void AMuroIntermitente::BeginPlay()
{
	Super::BeginPlay();
}

void AMuroIntermitente::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// El latido constante llama al efecto
	AplicarEfecto();
}

void AMuroIntermitente::AplicarEfecto()
{
	// 1. Usamos el DeltaSeconds del mundo para contar el tiempo
	TiempoAcumulado += GetWorld()->GetDeltaSeconds();

	// 2. Si ya pasó el tiempo del intervalo...
	if (TiempoAcumulado >= Intervalo)
	{
		// Cambiamos el estado (si era true pasa a false, y viceversa)
		bEsVisible = !bEsVisible;

		// 3. Aplicamos el cambio físicamente en Unreal
		// SetHiddenInGame es una función de Unreal que oculta el objeto
		MallaMuro->SetHiddenInGame(!bEsVisible);

		// También quitamos la colisión para que el jugador pueda pasar cuando es invisible
		if (bEsVisible) {
			MallaMuro->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		}
		else {
			MallaMuro->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}

		// Reiniciamos el reloj para volver a contar
		TiempoAcumulado = 0.0f;
	}
}