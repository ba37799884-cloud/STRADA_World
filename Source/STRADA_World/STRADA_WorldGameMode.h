#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "STRADA_WorldGameMode.generated.h"

UCLASS()
class STRADA_WORLD_API ASTRADA_WorldGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
};
