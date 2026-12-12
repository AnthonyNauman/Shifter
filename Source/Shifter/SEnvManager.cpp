// Copyright NaumenkoAO. All rights reserved.


#include "SEnvManager.h"

#include "SEnvSettings.h"

DEFINE_LOG_CATEGORY_STATIC(ENV_MANAGER, All, All)

#define LOG_MODULE(...) UE_LOG(ENV_MANAGER, __VA_ARGS__)


USEnvManager::USEnvManager()
{

}

void USEnvManager::InitEnv()
{
    LOG_MODULE(Error, TEXT("Init Env"));
    auto* World = GetWorld();
    if (!IsValid(World))
    {
        LOG_MODULE(Error, TEXT("World error!"));
        return;
    }

    ClearEnv();
    PoolWorld = World;

    for (int i = 0; i < StartFloorsCount; i++)
        AddFloor();

    auto& TM = World->GetTimerManager();
    TM.SetTimer(RespawnFloorTimer, this, &USEnvManager::RespawnFloor, 2.f, true, 2.f);
}

void USEnvManager::ClearEnv()
{
    for (const auto& [Index, Floor]: AllFloors)
    {
        if (IsValid(Floor)) Floor->Destroy();
    }

    AllFloors.Reset();
    FreeFloors.Reset();
    PoolWorld.Reset();
}

void USEnvManager::AddFloor()
{
    if (!FloorClass || !PoolWorld.IsValid())
        return;

    FTransform Transform;
    Transform.SetLocation(StartLocation);
    Transform.SetRotation(FQuat::Identity);

    ASFloor* Floor;
    if (FreeFloors.Num())
    {
        Floor = FreeFloors.Pop();
        if (!IsValid(Floor))
        {
            LOG_MODULE(Error, TEXT("Free Floor reuse error!"));
            return;
        }

    }
    else
    {
        FActorSpawnParameters Parameters;
        Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        Floor = PoolWorld->SpawnActor<ASFloor>(FloorClass, Transform, Parameters);
        if (!IsValid(Floor))
        {
            LOG_MODULE(Error, TEXT("Spawn Floor error!"));
            return;
        }

        Floor->OnFloorExited.AddUObject(this, &USEnvManager::OnFloorExited);
        AllFloors.Add(LastFloorIndex++, Floor);
    }


    Floor->SetActorLocation(StartLocation);
    Floor->ResetFloor(StartLocation);
    Floor->SetEnabled(true);
    StartLocation.X += Floor->GetSize().X;
}

void USEnvManager::ResetFloor()
{
}

void USEnvManager::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
}

void USEnvManager::Deinitialize()
{
    Super::Deinitialize();
}

void USEnvManager::OnWorldBeginPlay(UWorld& InWorld)
{
    Super::OnWorldBeginPlay(InWorld);

    const auto* Settings = GetDefault<USEnvSettings>();
    if (IsValid(Settings))
    {
        FloorClass = Settings->FloorClass;
        if (!IsValid(FloorClass))
        {
            LOG_MODULE(Error, TEXT("Floor class error!"));
            return;
        }

        StartFloorsCount = Settings->StartFloorsCount;
        StartLocation = Settings->StartLocation;
    }

    InWorld.GetTimerManager().SetTimerForNextTick(
        FTimerDelegate::CreateUObject(
            this, &USEnvManager::InitEnv
        )
    );
    
}

void USEnvManager::OnFloorExited(ASFloor* Floor)
{
    if (!IsValid(Floor))
        return;

    FreeFloors.Add(Floor);
}

void USEnvManager::RespawnFloor()
{
    if (!AllFloors.Contains(CurrFallFloorIndex))
        return;
    
    auto& CurrFloor = AllFloors[CurrFallFloorIndex];
    if (IsValid(CurrFloor))
    {
        CurrFloor->Fall();
        ++CurrFallFloorIndex;
    }

    AddFloor();

    if (CurrFallFloorIndex == LastFloorIndex - 1)
        CurrFallFloorIndex = 0;
}

#undef LOG_MODULE