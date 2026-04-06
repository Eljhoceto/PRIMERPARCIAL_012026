#include "MuroDivisible.h"
#include "Engine/World.h"

AMuroDivisible::AMuroDivisible()
{
	PrimaryActorTick.bCanEverTick = true;
	TiempoParaDividir = 5.0f; // Se divide a los 5 segundos
	TiempoAcumulado = 0.0f;
	bYaSeDividio = false;

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("Material'/Game/StarterContent/Materials/M_Brick_Clay_New.M_Brick_Clay_New'"));
	if (MaterialAsset.Succeeded())
	{
		MallaMuro->SetMaterial(0, MaterialAsset.Object);
	}
}

void AMuroDivisible::BeginPlay()
{
	Super::BeginPlay();
}

void AMuroDivisible::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Solo intentamos el efecto si no se ha dividido aún
	if (!bYaSeDividio)
	{
		AplicarEfecto();
	}
}

void AMuroDivisible::AplicarEfecto()
{
	TiempoAcumulado += GetWorld()->GetDeltaSeconds();

	if (TiempoAcumulado >= TiempoParaDividir)
	{
		UWorld* const World = GetWorld();
		if (World)
		{
			// 1. Calculamos dónde poner al "hijo" 
			// Lo ponemos 200 unidades a la derecha (Y + 200)
			FVector NuevaPosicion = GetActorLocation() + FVector(0, 200, 0);
			FRotator RotacionActual = GetActorRotation();

			// 2. MAGIA: El muro crea otro muro igual a él
			// Usamos AMuroBase para que el nuevo sea un muro normal y no se siga dividiendo
			World->SpawnActor<AMuroBase>(AMuroBase::StaticClass(), NuevaPosicion, RotacionActual);

			// 3. Marcamos que ya cumplió su misión
			bYaSeDividio = true;

			// Opcional: Cambiamos de color para avisar que ya se dividió
			// MallaMuro->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(1,0,0));
		}
	}
}