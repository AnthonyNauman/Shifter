// Copyright NaumenkoAO. All rights reserved.


#include "SCube.h"

ASCube::ASCube()
{
	PrimaryActorTick.bCanEverTick = true;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);
    Mesh->SetSimulatePhysics(false);
    Mesh->SetEnableGravity(false);
    Mesh->SetMobility(EComponentMobility::Movable);
    SetActorEnableCollision(true);
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}

void ASCube::ResetCube(const FVector& NewLocation)
{
    if (auto* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(FallTimer);
    }

    if (Mesh->IsSimulatingPhysics())
    {
        Mesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
        Mesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
    }

    DisableGravity();

    SetActorLocationAndRotation(
        NewLocation,
        FRotator::ZeroRotator,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );

    SetEnabled(true);
}

void ASCube::Fall(float Min, float Max)
{
    auto* World =  GetWorld();
    if (!World) return;
    
     const auto Time = FMath::FRandRange(Min, Max);
     if (!World->GetTimerManager().IsTimerActive(FallTimer))
     {
         World->GetTimerManager().SetTimer(FallTimer,this, &ASCube::EnableGravity, 0.1f, false, Time);
     }
}

void ASCube::Rise()
{
    if (!RiseCurve || RiseDuration <= 0.0f) return;

    if (RiseTimeline.IsPlaying())
        return;

    StartZ = GetActorLocation().Z;

    RiseTimeline.SetPlayRate(1.0f / RiseDuration);
    RiseTimeline.PlayFromStart();
}

void ASCube::RandomRiseOrFall()
{
    if (FMath::RandBool())
        Rise();
    else
        Fall();
}

FVector ASCube::GetSize() const
{
    if (!Mesh)
        return {};
    auto SMesh = Mesh->GetStaticMesh();
    if (!IsValid(SMesh))
        return {};

    return  SMesh->GetBoundingBox().GetSize();
}

void ASCube::SetSize(const FVector& NewSize)
{
    if (!Mesh) return;
    auto SMesh = Mesh->GetStaticMesh();
    if (!IsValid(SMesh)) return;

    const FVector OriginalSize = Mesh->GetStaticMesh()->GetBounds().BoxExtent * 2.0;
    const FVector NewScale(
        OriginalSize.X > KINDA_SMALL_NUMBER ? NewSize.X / OriginalSize.X : 1.0,
        OriginalSize.Y > KINDA_SMALL_NUMBER ? NewSize.Y / OriginalSize.Y : 1.0,
        OriginalSize.Z > KINDA_SMALL_NUMBER ? NewSize.Z / OriginalSize.Z : 1.0
    );
    Mesh->SetWorldScale3D(NewScale);
}

void ASCube::EnableGravity() const
{
    Mesh->SetSimulatePhysics(true);
    Mesh->SetEnableGravity(true);
    Mesh->WakeAllRigidBodies();
}

void ASCube::DisableGravity() const
{
    Mesh->SetSimulatePhysics(false);
    Mesh->SetEnableGravity(false);
}

void ASCube::SetEnabled(bool IsEnabled)
{
    SetActorHiddenInGame(!IsEnabled);
    SetActorEnableCollision(IsEnabled);
}

void ASCube::UpdateRise(float Alpha)
{
    FVector Location = GetActorLocation();
    Location.Z = StartZ + FMath::Lerp(0.0f, RiseHeight, Alpha);
    FHitResult Hit;

    SetActorLocation(Location, true, &Hit);

    if (Hit.bBlockingHit)
    {
        RiseTimeline.Stop();
    }
}

void ASCube::BeginPlay()
{
	Super::BeginPlay();

    if (!RiseCurve)
        return;

    FOnTimelineFloat UpdateDelegate;

    UpdateDelegate.BindUFunction(this, FName("UpdateRise"));
    RiseTimeline.AddInterpFloat(RiseCurve, UpdateDelegate);
    RiseTimeline.SetLooping(false);
    RiseTimeline.SetTimelineLengthMode(TL_TimelineLength);
    RiseTimeline.SetTimelineLength(1.0f);

    // RandomRiseOrFall();
}

void ASCube::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    auto* World = GetWorld();
    if (!World) return;

    World->GetTimerManager().ClearTimer(FallTimer);
}

void ASCube::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if (RiseTimeline.IsPlaying())
    {
        RiseTimeline.TickTimeline(DeltaTime);
    }

}

