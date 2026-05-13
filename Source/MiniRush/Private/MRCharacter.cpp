#include "MRCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "MRPlayerController.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InteractInterface.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

AMRCharacter::AMRCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = true;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	NormalSpeed = 600.0f;
	MultiSpeed = 2.0f;
	RunSpeed = NormalSpeed * MultiSpeed;

	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;

	InteractDistance = 300.0f;
}


void AMRCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EI = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AMRPlayerController* PC = Cast<AMRPlayerController>(GetController()))
		{
			if (PC->MoveAction)
			{
				EI->BindAction(
					PC->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&AMRCharacter::Move
				);
			}

			if (PC->LookAction)
			{
				EI->BindAction(
					PC->LookAction,
					ETriggerEvent::Triggered,
					this,
					&AMRCharacter::Look
				);
			}

			if (PC->RunAction)
			{
				EI->BindAction(
					PC->RunAction,
					ETriggerEvent::Triggered,
					this,
					&AMRCharacter::StartRun
				);
				EI->BindAction(
					PC->RunAction,
					ETriggerEvent::Completed,
					this,
					&AMRCharacter::StopRun
				);
			}

			if (PC->JumpAction)
			{
				EI->BindAction(
					PC->JumpAction,
					ETriggerEvent::Triggered,
					this,
					&AMRCharacter::StartJump
				);
				EI->BindAction(
					PC->JumpAction,
					ETriggerEvent::Completed,
					this,
					&AMRCharacter::StopJump
				);
			}

			if (PC->InteractionAction)
			{
				EI->BindAction(
					PC->InteractionAction,
					ETriggerEvent::Triggered,
					this,
					&AMRCharacter::Interaction
				);
			}
		}
	}
}

void AMRCharacter::Move(const FInputActionValue& value)
{
	if (!Controller) return;

	const FVector2D MoveInput = value.Get<FVector2D>();

	if (!FMath::IsNearlyZero(MoveInput.X))
	{
		AddMovementInput(GetActorForwardVector(), MoveInput.X);
	}
	if (!FMath::IsNearlyZero(MoveInput.Y))
	{
		AddMovementInput(GetActorRightVector(), MoveInput.Y);
	}
}

void AMRCharacter::Look(const FInputActionValue& value)
{
	FVector2D LookInput = value.Get<FVector2D>();

	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);
}

void AMRCharacter::StartRun(const FInputActionValue& value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
	}
}

void AMRCharacter::StopRun(const FInputActionValue& value)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	}
}

void AMRCharacter::StartJump(const FInputActionValue& value)
{
	if (value.Get<bool>())
	{
		Jump();
	}
}

void AMRCharacter::StopJump(const FInputActionValue& value)
{
	if (!value.Get<bool>())
	{
		StopJumping();
	}
}

void AMRCharacter::Interaction(const FInputActionValue& value)
{
	// 1. Line Trace로 정면 물체 감지
	FHitResult HitResult;
	FVector Start = GetPawnViewLocation(); // 카메라 위치
	FVector End = Start + (GetViewRotation().Vector() * 300.0f); // 3m 앞까지

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	// 디버그 라인 그리기 설정 (1초 동안 화면에 유지)
	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult, Start, End, ECC_Visibility, Params);

	// 테스트용 디버그 라인 출력 코드
	DrawDebugLine(GetWorld(), Start, End, bHit ? FColor::Green : FColor::Red, false, 1.0f, 0, 2.0f);

	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, Params))
	{
		AActor* HitActor = HitResult.GetActor();

		if (HitActor)
		{
			// 1단계: 어떤 액터에 맞았는지 이름 출력
			UE_LOG(LogTemp, Warning, TEXT("Hit Actor Name: %s"), *HitActor->GetName());

			// 2단계: 인터페이스를 구현했는지 여부 확인
			if (HitActor->GetClass()->ImplementsInterface(UInteractInterface::StaticClass()))
			{
				UE_LOG(LogTemp, Warning, TEXT("Interface Found!"));

				// 3단계: IsThing 결과값 확인
				if (IInteractInterface::Execute_IsThing(HitActor))
				{
					UE_LOG(LogTemp, Warning, TEXT("IsThing is TRUE! Calling Pickup..."));
					Pickup(HitActor);
				}
				else
				{
					UE_LOG(LogTemp, Error, TEXT("IsThing is FALSE... check your BP!"));
				}
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Interface NOT Found on this Actor."));
			}
		}

		IInteractInterface* Interface = Cast<IInteractInterface>(HitActor);

		if (Interface)
		{
			// [Yes] 앞에 무언가(인터페이스 상속 객체)가 있음
			if (IInteractInterface::Execute_IsThing(HitActor))
			{
				// [Yes] 그것이 아이템인가?
				if (CurrentHeldItem)
				{
					Drop(); // 이미 손에 물건이 있다면 버리기
				}
				else
				{
					Pickup(HitActor); // 손이 비어 있다면 집기
				}
			}
			else
			{
				// [No] 아이템이 아니면 일반 상호작용 (문 열기 등)
				IInteractInterface::Execute_OnInteract(HitActor, this);
			}
		}
	}
}

void AMRCharacter::Pickup(AActor* ItemToPick)
{
	UE_LOG(LogTemp, Warning, TEXT("Pickup Function Executed!"));

	CurrentHeldItem = ItemToPick;

	UPrimitiveComponent* RootComp = Cast<UPrimitiveComponent>(CurrentHeldItem->GetRootComponent());
	if (RootComp)
	{
		// 물리 및 충돌 끄기 (캐릭터와 겹침 방지)
		RootComp->SetSimulatePhysics(false);
		RootComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	// 소켓에 부착 (소켓 이름은 스켈레탈 메시에 맞춰 수정하세요)
	CurrentHeldItem->AttachToComponent(GetMesh(), 
		FAttachmentTransformRules::SnapToTargetNotIncludingScale, 
		FName("Hand_R_Socket"));
}

void AMRCharacter::Drop()
{
	if (!CurrentHeldItem) return;

	// 부착 해제
	CurrentHeldItem->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	UPrimitiveComponent* RootComp = Cast<UPrimitiveComponent>(CurrentHeldItem->GetRootComponent());
	if (RootComp)
	{
		// 물리 및 충돌 다시 켜기
		RootComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		RootComp->SetSimulatePhysics(true);
	}

	CurrentHeldItem = nullptr;
}