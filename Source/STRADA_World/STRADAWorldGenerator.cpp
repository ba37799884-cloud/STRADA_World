#include "STRADAWorldGenerator.h"
#include "ProceduralMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"

ASTRADAWorldGenerator::ASTRADAWorldGenerator()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);

    TerrainMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Terrain"));
    TerrainMesh->SetupAttachment(SceneRoot);
    TerrainMesh->bUseAsyncCooking = true;
    RoadMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Roads"));
    RoadMesh->SetupAttachment(SceneRoot);
    RiverMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("River"));
    RiverMesh->SetupAttachment(SceneRoot);

    TreeTrunks = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("TreeTrunks"));
    TreeTrunks->SetupAttachment(SceneRoot);
    TreeCrowns = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("TreeCrowns"));
    TreeCrowns->SetupAttachment(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
    if (Cylinder.Succeeded()) TreeTrunks->SetStaticMesh(Cylinder.Object);
    if (Cone.Succeeded()) TreeCrowns->SetStaticMesh(Cone.Object);
}

void ASTRADAWorldGenerator::BeginPlay()
{
    Super::BeginPlay();
    BuildTerrain();
    BuildRoad();
    BuildRiver();
    BuildVegetation();
}

float ASTRADAWorldGenerator::GetHeight(float X, float Y) const
{
    const float Hills = FMath::Sin(X * 0.00034f) * 11500.0f + FMath::Cos(Y * 0.00029f) * 9200.0f;
    const float Ridges = FMath::Sin((X + Y) * 0.00078f) * FMath::Cos((X - Y) * 0.00051f) * 4200.0f;
    const float Detail = FMath::PerlinNoise2D(FVector2D(X * 0.0008f, Y * 0.0008f)) * 850.0f;
    const float Valley = FMath::Exp(-FMath::Square((Y - 18000.0f) / 9000.0f)) * 2600.0f;
    return Hills + Ridges + Detail - Valley;
}

void ASTRADAWorldGenerator::BuildTerrain()
{
    // A 10 km x 10 km prototype region: 160 x 160 quads.
    constexpr int32 Quads = 160;
    constexpr float Step = 6250.0f;
    constexpr float Half = Quads * Step * 0.5f;
    TArray<FVector> V;
    TArray<int32> I;
    TArray<FVector2D> UV;
    TArray<FLinearColor> C;
    TArray<FProcMeshTangent> T;
    V.Reserve((Quads + 1) * (Quads + 1));
    UV.Reserve((Quads + 1) * (Quads + 1));
    C.Reserve((Quads + 1) * (Quads + 1));

    for (int32 Y = 0; Y <= Quads; ++Y)
    {
        for (int32 X = 0; X <= Quads; ++X)
        {
            const float WX = X * Step - Half;
            const float WY = Y * Step - Half;
            const float H = GetHeight(WX, WY);
            V.Add(FVector(WX, WY, H));
            UV.Add(FVector2D((float)X / Quads * 24.0f, (float)Y / Quads * 24.0f));
            const float Tint = FMath::GetMappedRangeValueClamped(FVector2D(-3000.0f, 14000.0f), FVector2D(0.0f, 1.0f), H);
            C.Add(FLinearColor(0.12f + Tint * 0.18f, 0.20f + Tint * 0.24f, 0.10f + Tint * 0.08f, 1.0f));
        }
    }
    for (int32 Y = 0; Y < Quads; ++Y)
    {
        for (int32 X = 0; X < Quads; ++X)
        {
            const int32 A = Y * (Quads + 1) + X;
            const int32 B = A + 1;
            const int32 D = A + Quads + 1;
            const int32 E = D + 1;
            I.Add(A); I.Add(D); I.Add(B);
            I.Add(B); I.Add(D); I.Add(E);
        }
    }
    TerrainMesh->CreateMeshSection_LinearColor(0, V, I, TArray<FVector>(), UV, C, T, true);
}

void ASTRADAWorldGenerator::BuildRoad()
{
    TArray<FVector> V;
    TArray<int32> I;
    TArray<FVector2D> UV;
    TArray<FLinearColor> C;
    TArray<FProcMeshTangent> T;
    constexpr int32 Segments = 900;
    constexpr float HalfWidth = 850.0f;
    for (int32 N = 0; N <= Segments; ++N)
    {
        const float P = (float)N / Segments;
        const float X = -480000.0f + P * 960000.0f;
        const float Y = FMath::Sin(P * 12.0f) * 52000.0f + FMath::Sin(P * 31.0f) * 9000.0f;
        const float Z = GetHeight(X, Y) + 90.0f;
        FVector Forward(1.0f, FMath::Cos(P * 12.0f) * 0.65f + FMath::Cos(P * 31.0f) * 0.29f, 0.0f);
        Forward.Normalize();
        const FVector Side = FVector::CrossProduct(FVector::UpVector, Forward).GetSafeNormal();
        V.Add(FVector(X, Y, Z) - Side * HalfWidth);
        V.Add(FVector(X, Y, Z) + Side * HalfWidth);
        UV.Add(FVector2D(P * 160.0f, 0.0f)); UV.Add(FVector2D(P * 160.0f, 1.0f));
        C.Add(FLinearColor(0.10f, 0.10f, 0.10f, 1.0f)); C.Add(FLinearColor(0.10f, 0.10f, 0.10f, 1.0f));
        if (N > 0)
        {
            const int32 K = N * 2;
            I.Add(K - 2); I.Add(K - 1); I.Add(K);
            I.Add(K); I.Add(K - 1); I.Add(K + 1);
        }
    }
    RoadMesh->CreateMeshSection_LinearColor(0, V, I, TArray<FVector>(), UV, C, T, true);
}

void ASTRADAWorldGenerator::BuildRiver()
{
    TArray<FVector> V;
    TArray<int32> I;
    TArray<FVector2D> UV;
    TArray<FLinearColor> C;
    TArray<FProcMeshTangent> T;
    constexpr int32 Segments = 500;
    constexpr float HalfWidth = 2400.0f;
    for (int32 N = 0; N <= Segments; ++N)
    {
        const float P = (float)N / Segments;
        const float X = -490000.0f + P * 980000.0f;
        const float Y = -170000.0f + FMath::Sin(P * 9.0f) * 65000.0f;
        const float Z = GetHeight(X, Y) - 120.0f;
        FVector Forward(1.0f, FMath::Cos(P * 9.0f) * 0.6f, 0.0f);
        Forward.Normalize();
        const FVector Side = FVector::CrossProduct(FVector::UpVector, Forward).GetSafeNormal();
        V.Add(FVector(X, Y, Z) - Side * HalfWidth);
        V.Add(FVector(X, Y, Z) + Side * HalfWidth);
        UV.Add(FVector2D(P * 80.0f, 0.0f)); UV.Add(FVector2D(P * 80.0f, 1.0f));
        C.Add(FLinearColor(0.025f, 0.18f, 0.28f, 1.0f)); C.Add(FLinearColor(0.025f, 0.18f, 0.28f, 1.0f));
        if (N > 0)
        {
            const int32 K = N * 2;
            I.Add(K - 2); I.Add(K); I.Add(K - 1);
            I.Add(K); I.Add(K + 1); I.Add(K - 1);
        }
    }
    RiverMesh->CreateMeshSection_LinearColor(0, V, I, TArray<FVector>(), UV, C, T, false);
}

void ASTRADAWorldGenerator::BuildVegetation()
{
    if (!TreeTrunks->GetStaticMesh() || !TreeCrowns->GetStaticMesh()) return;
    FRandomStream RNG(95435);
    for (int32 N = 0; N < 1800; ++N)
    {
        const float X = RNG.FRandRange(-475000.0f, 475000.0f);
        const float Y = RNG.FRandRange(-475000.0f, 475000.0f);
        const float RoadY = FMath::Sin(((X + 480000.0f) / 960000.0f) * 12.0f) * 52000.0f;
        if (FMath::Abs(Y - RoadY) < 6500.0f || FMath::Abs(Y + 170000.0f) < 7000.0f) continue;
        const float Z = GetHeight(X, Y);
        if (Z < -2500.0f) continue;
        const float S = RNG.FRandRange(0.75f, 1.65f);
        TreeTrunks->AddInstance(FTransform(FRotator(0.0f, RNG.FRandRange(0.0f, 360.0f), 0.0f),
            FVector(X, Y, Z + 420.0f * S), FVector(0.55f * S, 0.55f * S, 1.7f * S)));
        TreeCrowns->AddInstance(FTransform(FRotator(0.0f, RNG.FRandRange(0.0f, 360.0f), 0.0f),
            FVector(X, Y, Z + 1450.0f * S), FVector(1.45f * S, 1.45f * S, 2.2f * S)));
    }
}
