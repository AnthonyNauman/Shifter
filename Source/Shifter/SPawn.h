// Copyright NaumenkoAO. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "SPawn.generated.h"

class UCameraComponent;
class UBoxComponent;
class UStaticMeshComponent;
class USpringArmComponent;
class UInputAction;

UCLASS()
class SHIFTER_API ASPawn : public APawn
{
	GENERATED_BODY()

public:
	ASPawn();
    void StartMove();
    void StopMove();

protected:
	virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

public:
    void JumpPressed();
    void MovePressed(const FInputActionValue& Value);
    void CheckGround();

public:	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	
protected:
    UPROPERTY(EditAnywhere)
    TObjectPtr<UBoxComponent> Box;

    UPROPERTY(EditAnywhere)
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditAnywhere)
    TObjectPtr<USpringArmComponent> SpringArm;

    UPROPERTY(EditAnywhere)
    TObjectPtr<UCameraComponent> Camera;

    UPROPERTY(VisibleAnywhere)
    UFloatingPawnMovement* Movement;

    UPROPERTY(EditAnywhere)
    float FallSpeed = 300.f;

    UPROPERTY(EditAnywhere)
    float Speed = 300.f;

    UPROPERTY(EditAnywhere)
    float JumpSpeed = 200.f;

    UPROPERTY(EditAnywhere)
    float JumpHight = 500.f;
    
    UPROPERTY(EditAnywhere, Category = "Movement")
    float Gravity = 980.0f;

    float VerticalVelocity = 0.0f;

    UPROPERTY(VisibleAnywhere, Category = "Movement")
    bool bIsGrounded = false;

    UPROPERTY(EditAnywhere)
    TObjectPtr<UInputAction> JumpAction;

    UPROPERTY(EditAnywhere)
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditAnywhere)
    TObjectPtr<UInputAction> StartMoveAction;

private:
    bool bIsJumpPressed = false;
    bool bStartedMove{false};
};
