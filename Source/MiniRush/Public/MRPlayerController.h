#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MRPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class MINIRUSH_API AMRPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AMRPlayerController();
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") UInputMappingContext* IMC;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") UInputAction* LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") UInputAction* RunAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input") UInputAction* InteractionAction;
};
