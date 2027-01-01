#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "EmberMode.generated.h"

UCLASS()
class AEmberMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AEmberMode();
    virtual void StartPlay() override;
};
