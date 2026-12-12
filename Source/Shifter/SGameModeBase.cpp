// Copyright NaumenkoAO. All rights reserved.

#include "SGameModeBase.h"

#include "SEnvManager.h"
#include "SPawn.h"
#include "Engine/TargetPoint.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Kismet/GameplayStatics.h"

ASGameModeBase::ASGameModeBase()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ASGameModeBase::Restart()
{
    auto Controller = UGameplayStatics::GetPlayerController(this, 0);
    if (!IsValid(Controller))
        return;
    auto Pawn = Cast<ASPawn>(Controller->GetPawn());
    auto Start = FindPlayerStart(Controller);
    if (!IsValid(Pawn) || !IsValid(Start))
        return;

    if (auto Movement = Pawn->GetMovementComponent())
    {
        Movement->StopMovementImmediately();
    }

    Pawn->StopMove();

    Pawn->TeleportTo(Start->GetActorLocation(), Start->GetActorRotation());
    Controller->SetControlRotation(Start->GetActorRotation());

    // auto* World = GetWorld();
    // if (!IsValid(World)) return;
    //
    // if (auto* EnvManager = World->GetSubsystem<USEnvManager>())
    // {
    //     // EnvManager->ResetFloor();
    // }
}

void ASGameModeBase::BeginPlay()
{
    Super::BeginPlay();

    TArray<AActor*> FoundActors;
    UGameplayStatics::GetAllActorsOfClassWithTag(this, ATargetPoint::StaticClass(), FName("DeathPoint"), FoundActors);

    if (!FoundActors.IsEmpty())
    {
        DeathPoint = FoundActors[0]->GetActorLocation().Z;
        bDeathPointFound = true;
    }

    auto Controller = UGameplayStatics::GetPlayerController(this, 0);
    if (!IsValid(Controller))
        return;
    auto Pawn = Cast<ASPawn>(Controller->GetPawn());
    if (!IsValid(Pawn))
        return;

    Pawn->StartMove();
}

void ASGameModeBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    const auto Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!IsValid(Pawn))
        return;

    if (Pawn->GetActorLocation().Z < DeathPoint)
    {
        Restart();
    }
    
}