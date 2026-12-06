// Copyright NaumenkoAO. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFloor.generated.h"

class ASCube;

enum class ECubeType: uint8
{
    LeftSide,
    Middle,
    RightSide,
};

struct FPos
{
    uint8 Row;
    uint8 Col;
};

USTRUCT()
struct FCube
{
    GENERATED_BODY()

    UPROPERTY()
    TObjectPtr<ASCube> Ptr{nullptr};
    FPos Position;
    ECubeType Type {ECubeType::Middle};
    bool bFree{false};
    uint32 Group;
};

UCLASS()
class SHIFTER_API ASFloor : public AActor
{
	GENERATED_BODY()
	
public:	
	ASFloor();
    void Create();
    void Clear();

protected:
	virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    ECubeType GetCubeType(uint8 Column);
    FVector GetCubeLocation(uint8 Row, uint8 Column, FVector CubeSize);
    void SetCubeEnable(ASCube* Cube, bool IsEnable);
    void FallRow();

public:	
	virtual void Tick(float DeltaTime) override;

protected:
    UPROPERTY(EditAnywhere, meta = (ClampMin = 5, ClampMax = 10))
    uint8 Rows{5};

    UPROPERTY(EditAnywhere, meta = (ClampMin = 3, ClampMax = 5))
    uint8 Columns{3};

    UPROPERTY(EditAnywhere)
    TSubclassOf<ASCube> CubeClass{};

    UPROPERTY(EditAnywhere)
    float CubeSpace{1.f};

private:
    UPROPERTY(Transient)
    TArray<FCube> AllTileRows{};

    UPROPERTY(Transient)
    TArray<FCube> FreeTiles{};

    TWeakObjectPtr<UWorld> PoolWorld{nullptr};
    FVector StartLocation{};

    uint8 CurrRowToFall{0};
    uint32 CurrGroup{0};
    uint32 NewGroup{0};
    FTimerHandle RowDestroyTimer{};
};
