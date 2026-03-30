// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SimpleCharacterDefinitionInterface.generated.h"

class USimpleCharacterDefinition;

UINTERFACE(MinimalAPI, Blueprintable)
class USimpleCharacterDefinitionInterface : public UInterface
{
	GENERATED_BODY()
};

class SIMPLECHARACTEREDITOR_API ISimpleCharacterDefinitionInterface
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, CallInEditor, Category="SimpleCharacterEditor")
	void SetCharacterDefinition(USimpleCharacterDefinition* Definition);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, CallInEditor, Category="SimpleCharacterEditor")
	USimpleCharacterDefinition* GetCharacterDefinition();
};
