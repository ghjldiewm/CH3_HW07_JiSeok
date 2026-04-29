#include "TestPawn.h"
#include "TestPawnPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

ATestPawn::ATestPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp1"));
	SetRootComponent(CapsuleComp);
	CapsuleComp->SetSimulatePhysics(false);

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	SkeletalMeshComp->SetSimulatePhysics(false);

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("/Game/Resources/Characters/Meshes/SKM_Manny.SKM_Manny"));

	if (MeshAsset.Succeeded())
	{
		SkeletalMeshComp->SetSkeletalMesh(MeshAsset.Object);
	}

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(CapsuleComp);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->SetRelativeLocation(FVector(0.f, 0.f, 35.f));
	SpringArmComp->bUsePawnControlRotation = false;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;
	
}

void ATestPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ATestPawnPlayerController* PlayerController = Cast<ATestPawnPlayerController>(GetController()))
		{
			if (PlayerController->MoveAction)
			{
				EnhancedInput->BindAction(
					PlayerController->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&ATestPawn::Move
				);
			}

			if (PlayerController->LookAction)
			{
				EnhancedInput->BindAction(
					PlayerController->LookAction,
					ETriggerEvent::Triggered,
					this,
					&ATestPawn::Look
				);
			}
		}
	}

}

void ATestPawn::Move(const FInputActionValue& value)
{
	const FVector2D MoveInput = value.Get<FVector2D>();
	if (MoveInput.IsNearlyZero()) return;
	
	const float DT = GetWorld()->GetDeltaSeconds();
	const float Speed = MoveSpeed;

	const FVector Delta = (GetActorForwardVector() * MoveInput.X + GetActorRightVector() * MoveInput.Y) * Speed * DT;

	AddActorWorldOffset(Delta, true);
}

void ATestPawn::Look(const FInputActionValue& value)
{
	const FVector2D LookInput = value.Get<FVector2D>();

	if (LookInput.IsNearlyZero()) return;

	const float DT = GetWorld()->GetDeltaSeconds();

	if (!FMath::IsNearlyZero(LookInput.X))
	{
		const float YawDelta = LookInput.X * LookSpeedYaw * DT;
		AddActorLocalRotation(FRotator(0.f, YawDelta, 0.f));
	}

	if (!FMath::IsNearlyZero(LookInput.Y) && SpringArmComp)
	{
		const float PitchDelta = LookInput.Y * LookSpeedPitch * DT;

		CurrentPitch = FMath::Clamp(CurrentPitch + PitchDelta, PitchMin, PitchMax);

		const FRotator NewArmRot(CurrentPitch, 0.f, 0.f);
		SpringArmComp->SetRelativeRotation(NewArmRot);
	}
}