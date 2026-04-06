#include "MuroBase.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

AMuroBase::AMuroBase()
{
    PrimaryActorTick.bCanEverTick = true;

    MallaMuro = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaMuro"));
    RootComponent = MallaMuro;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (MeshAsset.Succeeded())
    {
        MallaMuro->SetStaticMesh(MeshAsset.Object);

        // Escalamos el cubo: X=0.5 (fino), Y=4.0 (largo), Z=3.0 (alto)
        MallaMuro->SetRelativeScale3D(FVector(0.5f, 4.0f, 3.0f));
    }
}
void AMuroBase::BeginPlay()
{
    Super::BeginPlay();
}

void AMuroBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    // Por defecto, un muro normal no hace nada en el Tick
}

void AMuroBase::AplicarEfecto()
{
    // El muro base es estático, no tiene efecto especial
}