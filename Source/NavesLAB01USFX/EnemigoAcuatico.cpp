#include "EnemigoAcuatico.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// 1. CONSTRUCTOR: Aquí "armamos" la nave antes de que exista en el mundo
AEnemigoAcuatico::AEnemigoAcuatico()
{
    PrimaryActorTick.bCanEverTick = true;
    // MOVIDO AQUÍ: El buscador de malla ahora sí funcionará sin Crash
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Sphere.Shape_Sphere'"));

    if (MeshAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MeshAsset.Object);
    }
}

// 2. BEGINPLAY: Aquí empieza la "vida" y el movimiento
void AEnemigoAcuatico::BeginPlay()
{
    // IMPORTANTE: Primero llamamos al padre
    Super::BeginPlay();

    VelocidadMovimiento = 250.0f;

    // Llamamos a cargar la ruta para que sepa a dónde ir
    CargarRuta();
}

void AEnemigoAcuatico::CargarRuta()
{
    PuntosRuta.Empty();
    // Ruta en cuadrado en el nivel del "agua" (Z = 50)
    PuntosRuta.Add(FVector(500, 500, -50));
    PuntosRuta.Add(FVector(500, -500, -50));
    PuntosRuta.Add(FVector(-500, -500, -50));
    PuntosRuta.Add(FVector(-500, 500, -50));

    IndicePuntoRutaActual = 0;
}