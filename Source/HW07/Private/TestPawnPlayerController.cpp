#include "TestPawnPlayerController.h"
#include "EnhancedInputSubsystems.h"

ATestPawnPlayerController::ATestPawnPlayerController()
	: IMC(nullptr),
	MoveAction(nullptr),
	LookAction(nullptr)
{ }

void ATestPawnPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (IMC)
			{
				Subsystem->AddMappingContext(IMC, 0);
			}
		}
	}
}