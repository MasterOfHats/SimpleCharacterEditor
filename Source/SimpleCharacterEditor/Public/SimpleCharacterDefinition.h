// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SimpleCharacterDefinition.generated.h"

UCLASS()
class SIMPLECHARACTEREDITOR_API USimpleCharacterDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()


#if WITH_EDITOR
	virtual void PreSave(FObjectPreSaveContext SaveContext) override;
#endif
};
