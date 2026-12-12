// Copyright NaumenkoAO. All rights reserved.


#include "SFloor.h"
#include "SCube.h"
#include "SPawn.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(FLOOR, All, All)
#define LOG_MODULE(...) UE_LOG(FLOOR, __VA_ARGS__)

ASFloor::ASFloor()
{
	PrimaryActorTick.bCanEverTick = true;

    Root = CreateDefaultSubobject<USceneComponent>("Root");
    SetRootComponent(Root);
    Root->SetMobility(EComponentMobility::Movable);

    TriggerBox = CreateDefaultSubobject<UBoxComponent>("TriggerBox");
    TriggerBox->SetHiddenInGame(false);
    TriggerBox->SetupAttachment(Root);

    TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    TriggerBox->SetGenerateOverlapEvents(true);
    TriggerBox->SetSimulatePhysics(false);
    TriggerBox->SetMobility(EComponentMobility::Movable);

    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ASFloor::OnBeginOverlap);
    TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ASFloor::OnEndOverlap);

}

void ASFloor::ResetFloor(FVector Location)
{
    bIsActive = false;
    
    if (!CubeClass)
        return;

    FCube Cube {};
    FVector CubeLocation{};
    const bool bHasAllCubes = AllCubes.Num() == Rows * Columns;

    if (!bHasAllCubes)
        Clear();
    
    auto World = GetWorld();
    if (!World)
        return;

    FActorSpawnParameters Parameters;
    Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    
    for (uint8 Row = 0; Row < Rows; Row++)
    {
        for (uint8 Column = 0; Column < Columns; Column++)
        {
            Cube.Ptr = nullptr;
            Cube.Position = FPos{Row, Column};
            Cube.Type = GetCubeType(Column);
            CubeLocation = GetCubeRelativeLocation(Location, Row, Column);
            
            if (bHasAllCubes)
            {
                Cube = AllCubes[Row * Columns + Column];
                if (!Cube.Ptr)
                {
                    LOG_MODULE(Error, TEXT("Cube error!"));
                    return;
                }
                Cube.Ptr->ResetCube(CubeLocation);
                Cube.Ptr->SetActorLocation(CubeLocation);
            }
            else
            {
                Cube.Ptr = World->SpawnActor<ASCube>(CubeClass, FTransform{}, Parameters);
                if (!Cube.Ptr)
                {
                    LOG_MODULE(Error, TEXT("Spawn Cube error!"));
                    return;
                }
                Cube.Ptr->ResetCube(CubeLocation);
                Cube.Ptr->SetSize(CubeSize);
                AllCubes.Add(Cube);
            }
        }
    }
}

void ASFloor::SetEnabled(bool bIsEnabled)
{
    for (auto& Cube : AllCubes)
    {
        if (Cube.Ptr)
        {
            Cube.Ptr->SetActorHiddenInGame(!bIsEnabled);
            Cube.Ptr->SetActorEnableCollision(bIsEnabled);
        }
    }

    SetActorHiddenInGame(!bIsEnabled);
    SetActorEnableCollision(bIsEnabled);
}

void ASFloor::Activate()
{
    UE_LOG(LogTemp, Warning,
    TEXT("Activate: %s | Frame: %llu | Z: %f"),
    *GetName(),
    static_cast<uint64>(GFrameCounter),
    GetActorLocation().Z
);
    
    const uint8 LastRow = Rows - 1;
    const uint8 FirstRow = Rows - RowsToObstacle - 1;
    for (auto& Cube : AllCubes)
    {
        if (!IsValid(Cube.Ptr) || Cube.Position.Row < FirstRow || Cube.Position.Row > LastRow)
            continue;

        Cube.Ptr->RandomRiseOrFall();
    }

    bIsActive = true;
}

void ASFloor::Fall()
{

    UE_LOG(LogTemp, Warning,
    TEXT("Fall: %s | Frame: %llu | Z: %f"),
    *GetName(),
    static_cast<uint64>(GFrameCounter),
    GetActorLocation().Z
);
    
    auto* World = GetWorld();
    if (!World)
        return;

    for (int32 Row = 0; Row < Rows; Row++)
    {
        FallRow(Row);
    }
}

void ASFloor::Clear()
{
    for (const auto& Tile: AllCubes)
    {
        if (IsValid(Tile.Ptr)) Tile.Ptr->Destroy();
    }

    AllCubes.Reset();
}

FVector ASFloor::GetSize() const
{
    return FloorSize;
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


    auto BoxSize = CalcSize();
    BoxSize.Z = 1500;
    TriggerBox->SetBoxExtent(BoxSize * 0.5f);
    TriggerBox->SetRelativeLocation(FVector((BoxSize.X - CubeSize.X)* 0.5f,
                                            (BoxSize.Y - CubeSize.Y) * 0.5f,
                                            0.f));

    // PoolWorld->GetTimerManager().SetTimer(RowDestroyTimer, this, &ASFloor::FallRow, 0.5f, true);
}

void ASFloor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    auto* World = GetWorld();
    if (!IsValid(World))
        return;
    World->GetTimerManager().ClearTimer(FloorDestroyTimer);
}

void ASFloor::OnBeginOverlap(UPrimitiveComponent* OverlapedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!Cast<ASPawn>(OtherActor) || bIsActive)
        return;
    
    Activate();
    
}

void ASFloor::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex)
{
    if (!Cast<ASPawn>(OtherActor) || !bIsActive)
        return;

    if (TriggerBox->IsOverlappingActor(OtherActor))
        return;
    
    bIsActive = false;
    OnFloorExited.Broadcast(this);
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

FVector ASFloor::GetCubeRelativeLocation(const FVector& StartLocation, uint8 Row, uint8 Column)
{
    FVector Location;
    Location.X = StartLocation.X + (CubeSize.X + CubeSpace) * Row;
    Location.Y = StartLocation.Y + (CubeSize.Y + CubeSpace) * Column;
    Location.Z = StartLocation.Z;
    
    return Location;
}

void ASFloor::FallRow(uint8 Row)
{
        if (Row >= Rows)
            return;

        UE_LOG(LogTemp, Warning,
            TEXT("Floor: %s | Row: %d | AllCubes.Num: %d"),
            *GetName(), Row, AllCubes.Num());

        for (const auto& Cube : AllCubes)
        {
            UE_LOG(LogTemp, Warning,
                TEXT("Valid: %d | CubeRow: %d | ExpectedRow: %d"),
                IsValid(Cube.Ptr),
                Cube.Position.Row,
                Row);

            if (IsValid(Cube.Ptr) && Cube.Position.Row == Row)
            {
                Cube.Ptr->Fall();
            }
        }
}

FVector ASFloor::CalcSize()
{
    const auto SizeX = CubeSize.X * Rows + CubeSpace * (Rows - 1);
    const auto SizeY = CubeSize.Y * Columns + CubeSpace * (Columns - 1);
    FloorSize = FVector(SizeX, SizeY, CubeSize.Z);

    return FloorSize;
}


void ASFloor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

#undef LOG_MODULE