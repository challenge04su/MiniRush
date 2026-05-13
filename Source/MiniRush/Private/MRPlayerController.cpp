#include "MRPlayerController.h"
#include "EnhancedInputSubsystems.h"

AMRPlayerController::AMRPlayerController()
	: IMC(nullptr),
	  MoveAction(nullptr),
	  LookAction(nullptr),
	  RunAction(nullptr),
	  JumpAction(nullptr),
	  InteractionAction(nullptr)
{
	// 상하 회전 범위 제한 (기본값은 대략 -90 ~ 90)
	PlayerCameraManagerClass = APlayerCameraManager::StaticClass();
}

void AMRPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LP = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
			LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (IMC)
			{
				Subsystem->AddMappingContext(IMC, 0);
			}
		}
	}

	if (PlayerCameraManager)
	{
		// 아래를 볼 때의 한계 
		PlayerCameraManager->ViewPitchMin = -40.0f;
		// 위를 볼 때의 한계 
		PlayerCameraManager->ViewPitchMax = 40.0f;
	}
}
