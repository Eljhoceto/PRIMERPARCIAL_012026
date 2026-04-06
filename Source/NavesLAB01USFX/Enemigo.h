#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

UCLASS()
class NAVESLAB01USFX_API AEnemigo : public AActor
{
    GENERATED_BODY()

public:
    AEnemigo();

    // Componente visual (malla)
    UPROPERTY(EditAnywhere)
    class UStaticMeshComponent* MallaEnemigo;

protected:
    // ENCAPSULAMIENTO: Usamos 'protected' para que solo los hijos vean estas variables
    float VelocidadMovimiento;
    int32 Vida;
    FString NombreEnemigo;

    // Variables para la ruta (lógica del ingeniero)
    TArray<FVector> PuntosRuta;
    int32 IndicePuntoRutaActual;
    float Tolerancia;

public:
    // POLIMORFISMO: 'virtual' permite que los hijos redefinan CÓMO se mueven
    virtual void Mover(float DeltaTime);

    // Método para cargar la ruta (se mantiene la lógica base)
    virtual void CargarRuta();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // GETTERS (Encapsulamiento): Para leer la vida o nombre desde fuera sin modificarla
    int32 GetVida() const { return Vida; }
};