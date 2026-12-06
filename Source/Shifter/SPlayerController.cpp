// Copyright NaumenkoAO. All rights reserved.


#include "SPlayerController.h"
#include "EnhancedInputSubsystems.h"

DEFINE_LOG_CATEGORY_STATIC(PLAYER_CONTROLLER, All, All)
#define LOG_MODULE(...) UE_LOG(PLAYER_CONTROLLER, __VA_ARGS__)


void ASPlayerController::BeginPlay()
{
    Super::BeginPlay();

    auto* LocalPlayer = GetLocalPlayer();
    if (!LocalPlayer) return;
    

    if (auto* Input = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(); Input && DefaultMappingContext)
        Input->AddMappingContext(DefaultMappingContext, 0);
}

#undef LOG_MODULE