#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "STRADAWorldGenerator.generated.h"

class UProceduralMeshComponent;
class UInstancedStaticMeshComponent;

UCLASS()
class STRADA_WORLD_API ASTRADAWorldGenerator : public AActor
{
    GENERATED_BODY()
public:
    ASTRADAWorldGenerator();
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UProceduralMeshComponent> TerrainMesh;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UProceduralMeshComponent> RoadMesh;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UProceduralMeshComponent> RiverMesh;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UInstancedStaticMeshComponent> TreeTrunks;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UInstancedStaticMeshComponent> TreeCrowns;
    float GetHeight(float X, float Y) const;
    void BuildTerrain();
    void BuildRoad();
    void BuildRiver();
    void BuildVegetation();
};
