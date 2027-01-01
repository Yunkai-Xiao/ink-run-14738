#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "EmberHUD.generated.h"

namespace Redshift { struct Run; }

UCLASS()
class AEmberHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UTexture2D>> Prints;
    TSharedPtr<Redshift::Run> Session;
};
