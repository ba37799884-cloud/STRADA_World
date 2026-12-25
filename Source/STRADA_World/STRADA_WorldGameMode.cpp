#include "STRADA_WorldGameMode.h"
#include "STRADAWorldGenerator.h"
#include "Engine/World.h"

void ASTRADA_WorldGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (GetWorld())
    {
        FActorSpawnParameters Params;
        Params.Name = TEXT("STRADA_Procedural_World");
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        GetWorld()->SpawnActor<ASTRADAWorldGenerator>(ASTRADAWorldGenerator::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
    }
}
