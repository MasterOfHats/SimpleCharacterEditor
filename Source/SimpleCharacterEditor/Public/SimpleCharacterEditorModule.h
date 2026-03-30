// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class SIMPLECHARACTEREDITOR_API FSimpleCharacterEditorModule : public IModuleInterface
{
public:

	static inline FSimpleCharacterEditorModule& Get()
	{
		return FModuleManager::LoadModuleChecked<FSimpleCharacterEditorModule>("SimpleCharacterEditor");
	}

	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
