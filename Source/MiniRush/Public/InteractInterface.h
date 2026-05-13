#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractInterface.generated.h"

UINTERFACE(MinimalAPI)
class UInteractInterface : public UInterface
{
	GENERATED_BODY()
};

class MINIRUSH_API IInteractInterface
{
	GENERATED_BODY()

public:
	// 이 물체가 물건인지 여부를 반환 (true면 물건, false면 문/스위치 등)
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction") bool IsThing();
	// 실제 상호작용 실행 (문 열기 등)
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction") void OnInteract(AActor* Caller);
};
