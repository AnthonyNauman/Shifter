// Copyright NaumenkoAO. All rights reserved.

#include "SGameModeBase.h"

#include "Engine/TargetPoint.h"
#include "GameFramework/PlayerStart.h"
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
    auto Pawn = Controller->GetPawn();
    auto Start = FindPlayerStart(Controller);
    if (!IsValid(Pawn) || !IsValid(Start))
        return;

    Pawn->TeleportTo(
        Start->GetActorLocation(),
        Start->GetActorRotation()
    );
    Controller->SetControlRotation(Start->GetActorRotation());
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