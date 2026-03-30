// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "SimpleCharacterDefinition.h"
#include "SimpleCharacterEditorSettings.generated.h"

UCLASS(config=Game, defaultconfig, meta=(DisplayName="Simple Character Editor"))
class SIMPLECHARACTEREDITOR_API USimpleCharacterEditorSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, config, Category="Asset")
	TSubclassOf<USimpleCharacterDefinition> DefaultDefinitionClass;

	UPROPERTY(EditAnywhere, config, Category="Preview")
	TSubclassOf<AActor> PreviewActor;
};
