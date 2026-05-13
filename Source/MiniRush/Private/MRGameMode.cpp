#include "MRGameMode.h"
#include "MRCharacter.h"
#include "MRPlayerController.h"

AMRGameMode::AMRGameMode()
{
	DefaultPawnClass = AMRCharacter::StaticClass();
	PlayerControllerClass = AMRPlayerController::StaticClass();
}
