#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MRCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
struct FInputActionValue;

UCLASS()
class MINIRUSH_API AMRCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMRCharacter();

protected:
	//virtual void BeginPlay() override;

public:	
	//virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera") USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera") UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement") float NormalSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement") float MultiSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement") float RunSpeed;

	UFUNCTION() void Move(const FInputActionValue& value);
	UFUNCTION() void Look(const FInputActionValue& value);
	UFUNCTION() void StartRun(const FInputActionValue& value);
	UFUNCTION() void StopRun(const FInputActionValue& value);
	UFUNCTION() void StartJump(const FInputActionValue& value);
	UFUNCTION() void StopJump(const FInputActionValue& value);
	UFUNCTION() void Interaction(const FInputActionValue& value);	

	UFUNCTION() void Pickup(AActor* ThingToPick);
	UFUNCTION() void Drop();

private:
	// 현재 들고 있는 아이템 저장
	UPROPERTY() AActor* CurrentHeldItem;

	// Line Trace 거리 설정
	UPROPERTY(EditAnywhere, Category = "Interaction") float InteractDistance;
};
