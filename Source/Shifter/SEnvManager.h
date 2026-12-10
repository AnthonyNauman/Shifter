// Copyright NaumenkoAO. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFloor.h"
#include "SEnvManager.generated.h"


UCLASS()
class SHIFTER_API ASEnvManager : public AActor
{
	GENERATED_BODY()
	
public:	
	ASEnvManager();
    void InitEnv();
    void ClearEnv();
    void AddFloor();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;


protected:
    UPROPERTY(EditAnywhere)
    TSubclassOf<ASFloor> FloorClass;
    UPROPERTY(EditAnywhere)
    uint8 StartFloorsCount{4};
	
private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<ASFloor>> AllFloors{};
    UPROPERTY(Transient)
    TArray<TObjectPtr<ASFloor>> FreeFloors{};
    UPROPERTY(Transient)
    TWeakObjectPtr<UWorld> PoolWorld{nullptr};
    FTimerDelegate RespawnFloorTimer{nullptr};

    FVector StartLocation{};
};
