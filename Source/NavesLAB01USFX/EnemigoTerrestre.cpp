#include "EnemigoTerrestre.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// 1. CONSTRUCTOR: Configuración física de la unidad
AEnemigoTerrestre::AEnemigoTerrestre()
{
    PrimaryActorTick.bCanEverTick = true;
    // CARGA SEGURA: Aquí el FObjectFinder no causará Crash
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));

    if (MeshAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MeshAsset.Object);
    }
}

// 2. BEGINPLAY: Configuración de comportamiento en juego
void AEnemigoTerrestre::BeginPlay()
{
    Super::BeginPlay();

    VelocidadMovimiento = 150.0f; // Patrullaje terrestre lento

    CargarRuta();
}

void AEnemigoTerrestre::CargarRuta()
{
    PuntosRuta.Empty();

    // IMPORTANTE: En el terrestre, la Z siempre es 0 (o la altura de tu suelo)
    PuntosRuta.Add(FVector(1000, 0, 200));
    PuntosRuta.Add(FVector(-1000, 0, 200));

    IndicePuntoRutaActual = 0;
}