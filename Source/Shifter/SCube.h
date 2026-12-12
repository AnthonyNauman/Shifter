// Copyright NaumenkoAO. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TimelineComponent.h"
#include "Curves/CurveFloat.h"
#include "SCube.generated.h"

UCLASS()
class SHIFTER_API ASCube : public AActor
{
	GENERATED_BODY()
	
public:	
	ASCube();

    void ResetCube(const FVector& NewLocation);
    void Fall(float Min = 0.1f, float Max = .5f);
    void Rise();
    void RandomRiseOrFall();
    void SetSize(const FVector& NewSize);
    FVector GetSize() const;

protected:
	virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    void EnableGravity() const;
    void DisableGravity() const;
    void SetEnabled(bool IsEnabled);
    UFUNCTION()
    void UpdateRise(float Alpha);


public:	
	virtual void Tick(float DeltaTime) override;

protected:
    UPROPERTY(EditAnywhere)
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditAnywhere, Category = "Rise")
    TObjectPtr<UCurveFloat> RiseCurve = nullptr;

    UPROPERTY(EditAnywhere, Category = "Rise")
    float RiseHeight = 100.f;

    UPROPERTY(EditAnywhere, Category = "Rise")
    float RiseDuration = 1.0f;

    


private:
    FTimerHandle FallTimer;
    FTimeline RiseTimeline;
    double StartZ = 0.0;
	
};
