#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MuroBase.generated.h"

UCLASS()
class NAVESLAB01USFX_API AMuroBase : public AActor
{
    GENERATED_BODY()

public:
    AMuroBase();

protected:
    virtual void BeginPlay() override;

    // ENCAPSULAMIENTO: La malla es protegida para que los hijos la usen
    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* MallaMuro;

public:
    virtual void Tick(float DeltaTime) override;

    // POLIMORFISMO: Este método lo cambiarán los hijos para sus efectos especiales
    virtual void AplicarEfecto();
};