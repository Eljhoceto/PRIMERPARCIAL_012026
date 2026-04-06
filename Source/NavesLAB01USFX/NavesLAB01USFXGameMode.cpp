// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesLAB01USFXGameMode.h"
#include "NavesLAB01USFXPawn.h"
#include "Enemigo.h"
#include "EnemigoAereo.h"
#include "EnemigoTerrestre.h"
#include "EnemigoAcuatico.h"
#include "Murobase.h"
#include "MuroDesplazable.h"
#include "MuroIntermitente.h"
#include "MuroDivisible.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

ANavesLAB01USFXGameMode::ANavesLAB01USFXGameMode()
{
    // Definimos qué nave controlará el jugador por defecto
    DefaultPawnClass = ANavesLAB01USFXPawn::StaticClass();
}

void ANavesLAB01USFXGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* const World = GetWorld();
    if (!World) return;

    // --- 1. GENERACIÓN DE NAVES (En el centro del laberinto) ---
    for (int32 i = 0; i < 8; i++)
    {
        FVector UbicacionNave(0, -600 + (i * 200), 150);
        int32 Tipo = i % 4;
        AEnemigo* NuevaNave = nullptr;

        if (Tipo == 0) NuevaNave = World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), UbicacionNave, FRotator::ZeroRotator);
        else if (Tipo == 1) NuevaNave = World->SpawnActor<AEnemigoAereo>(AEnemigoAereo::StaticClass(), UbicacionNave, FRotator::ZeroRotator);
        else if (Tipo == 2) NuevaNave = World->SpawnActor<AEnemigoTerrestre>(AEnemigoTerrestre::StaticClass(), UbicacionNave, FRotator::ZeroRotator);
        else NuevaNave = World->SpawnActor<AEnemigoAcuatico>(AEnemigoAcuatico::StaticClass(), UbicacionNave, FRotator::ZeroRotator);

        if (NuevaNave) ContenedorActores.Add(NuevaNave);
    }

    // --- CONFIGURACIÓN DEL LABERINTO ---
    int32 Filas = 5;
    int32 Columnas = 5;
    float Espaciado = 600.0f; // Espacio entre muros

    for (int32 x = 0; x < Filas; x++)
    {
        for (int32 y = 0; y < Columnas; y++)
        {
            // 1. Calculamos la posición en la cuadrícula
            // Centramos el laberinto restando la mitad del tamaño total
            FVector UbicacionMuro(
                (x - Filas / 2) * Espaciado,
                (y - Columnas / 2) * Espaciado,
                100.0f
            );

            // 2. Probabilidad: No ponemos muro en todas las celdas (70% de probabilidad)
            // Esto crea los "caminos" del laberinto
            if (FMath::FRand() > 0.3f)
            {
                // 3. Rotación aleatoria (0 o 90 grados) para que no sea monótono
                float Angulo;
                if (FMath::RandBool())
                {
                    Angulo = 0.0f;
                }
                else
                {
                    Angulo = 90.0f;
                }
                FRotator RotacionMuro(0, Angulo, 0);

                // 4. Decidimos el tipo de muro especial usando el índice combinado
                int32 TipoMuro = (x + y) % 3;
                AActor* NuevoMuro = nullptr;

                if (TipoMuro == 0) {
                    NuevoMuro = World->SpawnActor<AMuroDesplazable>(AMuroDesplazable::StaticClass(), UbicacionMuro, RotacionMuro);
                }
                else if (TipoMuro == 1) {
                    NuevoMuro = World->SpawnActor<AMuroIntermitente>(AMuroIntermitente::StaticClass(), UbicacionMuro, RotacionMuro);
                }
                else {
                    NuevoMuro = World->SpawnActor<AMuroDivisible>(AMuroDivisible::StaticClass(), UbicacionMuro, RotacionMuro);
                }

                // 5. Guardamos en el contenedor (Polimorfismo)
                if (NuevoMuro) {
                    ContenedorActores.Add(NuevoMuro);
                }
            }
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("Laberinto generado con %d entidades"), ContenedorActores.Num());
}
/*
void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
}
*/

/*
void ANavesLAB01USFXGameMode::FormarNavesFrentePawn()
{
    if (!PlayerPawn || AEnemigos.Num() == 0) 
        return;

    FVector UbicacionPawn = PlayerPawn->GetActorLocation();
    FRotator RotacionPawn = PlayerPawn->GetActorRotation();

    // Posición delante del Pawn (offset frontal)
    FVector DireccionFrente = RotacionPawn.Vector();
    FVector PosicionBase = UbicacionPawn + (DireccionFrente * -500);  // 500uu delante

    // Formar verticalmente
    for (int32 i = 0; i < AEnemigos.Num(); i++)
    {
        if (AEnemigo* Nave = AEnemigos[i])
        {
            // Interpolar suavemente a posición de formación
            FVector PosicionFormacion(PosicionBase.X, PosicionBase.Y + (i * EspaciadoVertical), PosicionBase.Z);
			Nave->PosicionDestinoGameMode = PosicionFormacion;
            //Nave->SetActorLocation(FMath::VInterpTo(Nave->GetActorLocation(), PosicionFormacion, GetWorld()->GetDeltaSeconds(), 2.0f));
            Nave->SetActorRotation(FRotator(0, 0, RotacionPawn.Pitch));  // Miran igual que Pawn
			Nave->bMovimientoAutonomo = false;  // Pausar movimiento autónomo
        }
    }

        UE_LOG(LogTemp, Warning, TEXT("¡Naves formadas frente al jugador!"));

    /*if (!PlayerPawn) return;
    FVector UbicacionJugador = PlayerPawn->GetActorLocation();
    FRotator RotacionJugador = PlayerPawn->GetActorRotation();
    for (int32 i = 0; i < AEnemigos.Num(); i++)
    {
        if (AEnemigos[i])
        {
            float DesplazamientoY = (i - AEnemigos.Num() / 2) * EspaciadoVertical;
            FVector NuevaUbicacion = UbicacionJugador + RotacionJugador.RotateVector(FVector(200, DesplazamientoY, 0));
            AEnemigos[i]->SetActorLocation(NuevaUbicacion);
        }
	}
}
*/

/*
void ANavesLAB01USFXGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World) return;

    // Spawn 10 naves y agregar a array
    for (int32 i = 0; i < 10; i++)
    {
        FVector UbicacionSpawn(-600 + (i * 50), 150 + FMath::Sin(i) * 50, 150);  // Spread inicial
        AEnemigo* NuevaNave = World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), UbicacionSpawn, FRotator::ZeroRotator);

        if (NuevaNave)
        {
            NuevaNave->bMovimientoAutonomo = true;  // Iniciar movimiento autónomo
            AEnemigos.Add(NuevaNave);
            UE_LOG(LogTemp, Warning, TEXT("Nave %d spawnada"), i);
        }
    }

    // Obtener Pawn jugador
    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

    // Iniciar timer cada 5 seg
    GetWorldTimerManager().SetTimer(TimerFormacion, this, &ANavesLAB01USFXGameMode::FormarNavesFrentePawn, IntervaloFormacion, true);

}
*/
