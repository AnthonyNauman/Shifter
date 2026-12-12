// Copyright NaumenkoAO. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "SFloor.h"
#include "SEnvSettings.generated.h"

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Environment Settings"))
class SHIFTER_API USEnvSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
    virtual FName GetCategoryName() const override
    {
        return FName("Game");
    }
	
public:
    UPROPERTY(Config, EditAnywhere, Category= "Floor")
    TSubclassOf<ASFloor> FloorClass;
    UPROPERTY(Config, EditAnywhere, Category= "Floor")
    uint8 StartFloorsCount{4};
    UPROPERTY(Config, EditAnywhere, Category= "Floor")
    FVector StartLocation{0.f, 0.f, 0.f};
	
};
