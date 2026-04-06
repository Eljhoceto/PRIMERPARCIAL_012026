#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h" // Necesario para buscar archivos

AEnemigo::AEnemigo()
{
    PrimaryActorTick.bCanEverTick = true;

    // 1. Creamos el componente de malla
    MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
    RootComponent = MallaEnemigo;

    // 2. Asignamos una malla al PADRE (Un Cubo por defecto)
    // Buscamos el asset en la carpeta del motor
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_NarrowCapsule.Shape_NarrowCapsule'"));

    if (MeshAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MeshAsset.Object);
    }

    // Valores encapsulados
    VelocidadMovimiento = 200.0f;
    Vida = 100;
    Tolerancia = 50.0f;
    IndicePuntoRutaActual = 0;
}

void AEnemigo::BeginPlay()
{
    Super::BeginPlay(); // Ejecuta la lógica base de Unreal
    CargarRuta();
}

void AEnemigo::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime); // Ejecuta la lógica base de Unreal

    // Llamamos a mover cada frame
    Mover(DeltaTime);
}

void AEnemigo::CargarRuta()
{
    // Limpiamos por si acaso
    PuntosRuta.Empty(); //Vacoar la mochila

    // Punto A: Posición donde el actor aparece en el mapa
    FVector PosInicial = GetActorLocation(); // Metemos el primer punto (ahora num es 1)
    PuntosRuta.Add(PosInicial);

    // Punto B: 1000 unidades a la derecha en el eje Y
	PuntosRuta.Add(PosInicial + FVector(0, 1000, 0)); //Metemos el segundo punto (ahora num es 2)
}

void AEnemigo::Mover(float DeltaTime)
{
    if (PuntosRuta.Num() == 0) return;

    FVector UbicacionActual = GetActorLocation();
    FVector Destino = PuntosRuta[IndicePuntoRutaActual];

    // ¿Estamos lejos del objetivo?
    if (FVector::Dist(UbicacionActual, Destino) > Tolerancia)
    {
        // 1. Calculamos dirección (Flecha unitaria)
        FVector Direccion = (Destino - UbicacionActual).GetSafeNormal();

        // 2. Calculamos nueva posición: Actual + (Flecha * Velocidad * Tiempo)
        FVector NuevaUbicacion = UbicacionActual + (Direccion * VelocidadMovimiento * DeltaTime);

        // 3. Movemos el actor físicamente en el mundo
        SetActorLocation(NuevaUbicacion);
    }
    else
    {
        // Si llegamos, pasamos al siguiente punto (0 o 1 en este caso)
        // El símbolo % (módulo) hace que al llegar al final vuelva a 0 automáticamente
        IndicePuntoRutaActual = (IndicePuntoRutaActual + 1) % PuntosRuta.Num();
    }
}