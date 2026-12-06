// Copyright NaumenkoAO. All rights reserved.


#include "SFloor.h"
#include "SCube.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(FLOOR, All, All)
#define LOG_MODULE(...) UE_LOG(FLOOR, __VA_ARGS__)

ASFloor::ASFloor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASFloor::Create()
{
    if (!CubeClass || !PoolWorld.Get())
        return;

    FVector CubeSize = FVector::ZeroVector;
    for (uint8 Row = 0; Row < Rows; Row++)
    {
        for (uint8 Column = 0; Column < Columns; Column++)
        {
            FTransform Transform;
            Transform.SetLocation(FVector::ZeroVector);
            Transform.SetRotation(FQuat::Identity);

            FCube Cube {};
                        
            if (FreeTiles.Num())
            {
                Cube = FreeTiles.Pop();
                Cube.Position = FPos{Row, Column};
                Cube.Type = GetCubeType(Column);
                Cube.Group = NewGroup;
                Cube.bFree = false;
                
                if (!IsValid(Cube.Ptr))
                {
                    LOG_MODULE(Error, TEXT("Cube error!"));
                    return;
                }
            }
            else
            {
                FActorSpawnParameters Parameters;
                Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
                Cube.Ptr = PoolWorld->SpawnActor<ASCube>(CubeClass, Transform, Parameters);
                    
                if (!Cube.Ptr)
                {
                    LOG_MODULE(Error, TEXT("Cube error!"));
                    return;
                }
                Transform.SetLocation(GetCubeLocation(Row, Column, Cube.Ptr->GetSize()));
                Cube.Position = FPos{Row, Column};
                Cube.Type = GetCubeType(Column);
                Cube.Group = NewGroup;
                Cube.bFree = false;
                AllTileRows.Add(Cube);
            }
            
            Transform.SetLocation(GetCubeLocation(Row, Column, Cube.Ptr->GetSize()));
            Cube.Ptr->SetActorTransform(Transform);
            SetCubeEnable(Cube.Ptr, true);

            if (CubeSize == FVector::ZeroVector)
            {
                CubeSize = Cube.Ptr->GetSize();
            }
        }
    }

    StartLocation.X += Rows * (CubeSize.X + CubeSpace);
    ++NewGroup;
}

void ASFloor::Clear()
{
    for (const auto& Tile: AllTileRows)
    {
        if (IsValid(Tile.Ptr)) Tile.Ptr->Destroy();
    }

    AllTileRows.Reset();
    FreeTiles.Reset();
    PoolWorld.Reset();
    StartLocation = GetActorLocation();
}

void ASFloor::BeginPlay()
{
	Super::BeginPlay();

    auto* World = GetWorld();
    if (!IsValid(World))
    {
        LOG_MODULE(Error, TEXT("World error!"));
        return;
    }

    if (!CubeClass)
    {
        LOG_MODULE(Error, TEXT("Cube class error!"));
        return;
    }

    Clear();
    PoolWorld = World;

    StartLocation = GetActorLocation();
    for (int i = 0; i < 3; i++)
        Create();

    PoolWorld->GetTimerManager().SetTimer(RowDestroyTimer, this, &ASFloor::FallRow, 0.5f, true);
}

void ASFloor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    if (PoolWorld.Get())
        PoolWorld->GetTimerManager().ClearTimer(RowDestroyTimer);
}

ECubeType ASFloor::GetCubeType(uint8 Column)
{
    if (Column == 0)
        return ECubeType::LeftSide;
    else if (Column == Columns - 1)
        return ECubeType::RightSide;
    else
        return ECubeType::Middle;
}

FVector ASFloor::GetCubeLocation(uint8 Row, uint8 Column, FVector CubeSize)
{
    FVector Location{};
    Location.X = StartLocation.X + (CubeSize.X + CubeSpace) * Row;
    Location.Y = StartLocation.Y + (CubeSize.Y + CubeSpace) * Column;
    Location.Z = StartLocation.Z;
    
    return Location;
}

void ASFloor::SetCubeEnable(ASCube* Cube, bool IsEnable)
{
    if (!IsValid(Cube))
        return;

    if (IsEnable)
    {
        Cube->SetActorHiddenInGame(!IsEnable);
        Cube->SetActorEnableCollision(IsEnable);
    }
}

void ASFloor::FallRow()
{
    for (auto& Tile: AllTileRows)
    {
        if (Tile.Position.Row == CurrRowToFall && !Tile.bFree && Tile.Group == CurrGroup)
        {
            if (IsValid(Tile.Ptr))
            {
                Tile.Ptr->Fall();
                Tile.bFree = true;
            }
        }
    }

    if (++CurrRowToFall == Rows)
    {
        ++CurrGroup;
        CurrRowToFall = 0;
    }
}


void ASFloor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

#undef LOG_MODULE