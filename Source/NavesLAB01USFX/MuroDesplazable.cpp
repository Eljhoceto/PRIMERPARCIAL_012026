#include "MuroDesplazable.h"

AMuroDesplazable::AMuroDesplazable()
{
	PrimaryActorTick.bCanEverTick = true;
	DistanciaMaxima = 300.0f;
	Velocidad = 200.0f;
	Direccion = 1.0f;

    static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("Material'/Game/StarterContent/Materials/M_Basic_Wall.M_Basic_Wall'"));
    if (MaterialAsset.Succeeded())
    {
        // Asi se llama la clase padre , entonces usamos MallaMuro
        MallaMuro->SetMaterial(0, MaterialAsset.Object);
    }

}

void AMuroDesplazable::BeginPlay()
{
	Super::BeginPlay();
	// Guardamos dónde empezó para no alejarnos demasiado
	PosicionInicial = GetActorLocation();
}

void AMuroDesplazable::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    // El Tick solo da la orden de ejecutar el efecto especial
    AplicarEfecto();
}

void AMuroDesplazable::AplicarEfecto()
{
    // TODA la lógica de movimiento que estaba en el Tick
    FVector PosicionActual = GetActorLocation();
    float Desplazamiento = Velocidad * GetWorld()->GetDeltaSeconds() * Direccion;
    PosicionActual.Y += Desplazamiento;

    float DistanciaRecorrida = FMath::Abs(PosicionActual.Y - PosicionInicial.Y);
    if (DistanciaRecorrida >= DistanciaMaxima)
    {
        Direccion *= -1.0f;
    }

    SetActorLocation(PosicionActual);
}