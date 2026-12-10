// Copyright NaumenkoAO. All rights reserved.


#include "SPawn.h"

#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "Components/TimelineComponent.h"

DEFINE_LOG_CATEGORY_STATIC(S_PAWN, All, All)

#define LOG_MODULE(...) UE_LOG(S_PAWN, __VA_ARGS__)

ASPawn::ASPawn()
{
	PrimaryActorTick.bCanEverTick = true;

    Box = CreateDefaultSubobject<UBoxComponent>("Box");
    Box->SetMobility(EComponentMobility::Movable);
    SetRootComponent(Box);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
    Mesh->SetupAttachment(Box);

    SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
    SpringArm->SetupAttachment(Box);

    Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
    Camera->SetupAttachment(SpringArm);

    Movement = CreateDefaultSubobject<UFloatingPawnMovement>("Movement");
    Movement->SetUpdatedComponent(Box);
    Movement->MaxSpeed = 300.f;

}

void ASPawn::StartMove()
{
    bStartedMove = true;
}

void ASPawn::StopMove()
{
    bStartedMove = false;
}

void ASPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

void ASPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bStartedMove)
        return;

    if (!Box)
        return;

    AddMovementInput(Box->GetForwardVector(), 1.0f);

    VerticalVelocity -= Gravity * DeltaTime;
    const auto VerticalOffset = Box->GetUpVector() * VerticalVelocity * DeltaTime;
    FHitResult Hit;
    AddActorWorldOffset(VerticalOffset, true, &Hit);
    if (Hit.bBlockingHit)
    {
        VerticalVelocity = 0.0f;
    }

    CheckGround();

    if (VerticalVelocity > 0.0f)
    {
        bIsGrounded = false;
    }
}

void ASPawn::JumpPressed()
{
    if (!bStartedMove)
        return;
    

    CheckGround();
    if (!bIsGrounded || VerticalVelocity > 0.0f)
        return;

    VerticalVelocity = JumpSpeed;
    bIsGrounded = false;
}

void ASPawn::MovePressed(const FInputActionValue& Value)
{
    const float InputDir = Value.Get<float>();
    LOG_MODULE(Display, TEXT("Move: %f"), InputDir);

    if (!Box)
        return;

    AddMovementInput(Box->GetRightVector(), InputDir);
}

void ASPawn::CheckGround()
{
    if (!Box)
    {
        bIsGrounded = false;
        return;
    }

    auto* World =  GetWorld();
    if (!World) return;

    const FVector Start = Box->GetComponentLocation();
    const float HalfHeight = Box->GetScaledBoxExtent().Z;
    const FVector End = Start + FVector::DownVector * (HalfHeight + JumpHight);
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);
    FHitResult Hit;

    bIsGrounded = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);
    DrawDebugLine(World, Start, End, bIsGrounded ? FColor::Green : FColor::Red, false, 0.0f, 0, 2.0f);
}

void ASPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (auto* Enhanced = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        Enhanced->BindAction(JumpAction, ETriggerEvent::Started, this, &ASPawn::JumpPressed);
        Enhanced->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASPawn::MovePressed);
        Enhanced->BindAction(StartMoveAction, ETriggerEvent::Triggered, this, &ASPawn::StartMove);
    }
}

