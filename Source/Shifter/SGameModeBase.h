// Copyright NaumenkoAO. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SGameModeBase.generated.h"

class ASEnvManager;

UCLASS()
class SHIFTER_API ASGameModeBase : public AGameModeBase
{
    GENERATED_BODY()

public:
    ASGameModeBase();
    void Restart();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;


private:
    UPROPERTY(Transient)
    TObjectPtr<ASEnvManager> EnvManager;

    UPROPERTY(Transient)
    TObjectPtr<APlayerStart> PlayerStart;

    bool bDeathPointFound{false};
    float DeathPoint{0};
    bool bPlayerStartFound{false};
};
