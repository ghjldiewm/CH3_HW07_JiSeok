#include "TestPawnGameMode.h"
#include "TestPawn.h"
#include "TestPawnPlayerController.h"

ATestPawnGameMode::ATestPawnGameMode()
{
	DefaultPawnClass = ATestPawn::StaticClass();
	PlayerControllerClass = ATestPawnPlayerController::StaticClass();
}
