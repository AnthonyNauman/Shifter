// Copyright NaumenkoAO. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "SFloor.h"
#include "Subsystems/WorldSubsystem.h"
#include "SEnvManager.generated.h"


UCLASS()
class SHIFTER_API USEnvManager : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:	
	USEnvManager();
    void InitEnv();
    void ClearEnv();
    void AddFloor();
    void ResetFloor();

protected:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;
    virtual void OnWorldBeginPlay(UWorld& InWorld) override;

private:
    void OnFloorExited(ASFloor* Floor);
    void RespawnFloor();
    

protected:
    UPROPERTY(EditAnywhere)
    TSubclassOf<ASFloor> FloorClass;
    UPROPERTY(EditAnywhere)
    uint8 StartFloorsCount{4};
    UPROPERTY(EditAnywhere)
    FVector StartLocation{FVector::ZeroVector};
    FVector CurrentLocation{FVector::ZeroVector};
	
private:
    UPROPERTY(Transient)
    TMap<uint64, TObjectPtr<ASFloor>> AllFloors{};
    UPROPERTY(Transient)
    TArray<TObjectPtr<ASFloor>> FreeFloors{};
    UPROPERTY(Transient)
    TWeakObjectPtr<UWorld> PoolWorld{nullptr};
    
    FTimerHandle RespawnFloorTimer{};
    uint64 LastFloorIndex{0};
    uint64 CurrFallFloorIndex{0};

    
};
