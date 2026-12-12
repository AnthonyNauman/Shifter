// Copyright NaumenkoAO. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SFloor.generated.h"

class USceneComponent;
class UBoxComponent;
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
};

DECLARE_MULTICAST_DELEGATE_OneParam(FOnFloorExited, ASFloor*);

UCLASS()
class SHIFTER_API ASFloor : public AActor
{
	GENERATED_BODY()
	
public:	
	ASFloor();
    void ResetFloor(FVector Location);
    void SetEnabled(bool bIsEnabled);
    void Activate();
    void Fall();
    void Clear();
    FVector GetSize() const;

protected:
	virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    UFUNCTION()
    void OnBeginOverlap(UPrimitiveComponent* OverlapedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void OnEndOverlap(UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex);

private:
    ECubeType GetCubeType(uint8 Column);
    FVector GetCubeRelativeLocation(const FVector& StartLocation, uint8 Row, uint8 Column);
    void FallRow(uint8 Row);
    FVector CalcSize();

public:	
	virtual void Tick(float DeltaTime) override;

public:
    FOnFloorExited OnFloorExited;

protected:
    UPROPERTY(EditAnywhere, meta = (ClampMin = 5, ClampMax = 10))
    uint8 Rows{5};

    UPROPERTY(EditAnywhere, meta = (ClampMin = 3, ClampMax = 5))
    uint8 Columns{3};

    UPROPERTY(EditAnywhere, meta = (ClampMin = 0, ClampMax = 5))
    uint8 RowsToObstacle{1};

    UPROPERTY(EditAnywhere)
    TObjectPtr<USceneComponent> Root{nullptr};
    UPROPERTY(EditAnywhere)
    TObjectPtr<UBoxComponent> TriggerBox{nullptr};

    UPROPERTY(EditAnywhere)
    TSubclassOf<ASCube> CubeClass{};

    UPROPERTY(EditAnywhere)
    FVector CubeSize{100.f, 100.f, 100.f};

    UPROPERTY(EditAnywhere)
    float CubeSpace{0.001f};

private:
    UPROPERTY(Transient)
    TArray<FCube> AllCubes{};
    FTimerHandle FloorDestroyTimer{};
    FVector FloorSize{FVector::ZeroVector};
    bool bIsActive{false};
};
