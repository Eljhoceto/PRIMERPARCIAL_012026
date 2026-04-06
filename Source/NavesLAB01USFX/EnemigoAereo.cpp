#include "EnemigoAereo.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

// 1. CONSTRUCTOR: Solo uno y bien definido
AEnemigoAereo::AEnemigoAereo()
{
    PrimaryActorTick.bCanEverTick = true;
    // Carga de la malla del cono
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone'"));

    if (MeshAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MeshAsset.Object);
    }
}

// 2. BEGINPLAY: Lógica inicial
void AEnemigoAereo::BeginPlay()
{
    Super::BeginPlay();

    VelocidadMovimiento = 500.0f;
    CargarRuta();
}

// 4. RUTA: Definición del zigzag
void AEnemigoAereo::CargarRuta()
{
    PuntosRuta.Empty();

    float AlturaVuelo = 1000.0f;

    // Puntos de ZigZag
    PuntosRuta.Add(FVector(1000, -1000, AlturaVuelo));
    PuntosRuta.Add(FVector(1000, 1000, AlturaVuelo));
    PuntosRuta.Add(FVector(0, -1000, AlturaVuelo));
    PuntosRuta.Add(FVector(0, 1000, AlturaVuelo));

    IndicePuntoRutaActual = 0;
}