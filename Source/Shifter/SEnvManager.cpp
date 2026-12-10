// Copyright NaumenkoAO. All rights reserved.


#include "SEnvManager.h"

DEFINE_LOG_CATEGORY_STATIC(ENV_MANAGER, All, All)
#define LOG_MODULE(...) UE_LOG(ENV_MANAGER, __VA_ARGS__)


// Sets default values
ASEnvManager::ASEnvManager()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ASEnvManager::InitEnv()
{
    auto* World = GetWorld();
    if (!IsValid(World))
    {
        LOG_MODULE(Error, TEXT("World error!"));
        return;
    }

    if (!FloorClass)
    {
        LOG_MODULE(Error, TEXT("Cube class error!"));
        return;
    }

    ClearEnv();
    PoolWorld = World;

    StartLocation = GetActorLocation();
    for (int i = 0; i < StartFloorsCount; i++)
        AddFloor();
}

void ASEnvManager::ClearEnv()
{
    for (const auto& Floor: AllFloors)
    {
        if (IsValid(Floor)) Floor->Destroy();
    }

    AllFloors.Reset();
    FreeFloors.Reset();
    PoolWorld.Reset();
    StartLocation = GetActorLocation();
}

void ASEnvManager::AddFloor()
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
    
        AllFloors.Add(Floor);
    }


    Floor->SetActorLocation(StartLocation);
    Floor->ResetFloor(StartLocation);
    Floor->SetEnabled(true);
    StartLocation.X += Floor->GetSize().X;
}

void ASEnvManager::BeginPlay()
{
	Super::BeginPlay();

    InitEnv();
}

// Called every frame
void ASEnvManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

#undef LOG_MODULE