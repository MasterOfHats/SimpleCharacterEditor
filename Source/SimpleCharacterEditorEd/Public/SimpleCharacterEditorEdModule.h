// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class SIMPLECHARACTEREDITORED_API FSimpleCharacterEditorEdModule : public IModuleInterface
{
public:

	static inline FSimpleCharacterEditorEdModule& Get()
	{
		return FModuleManager::LoadModuleChecked<FSimpleCharacterEditorEdModule>("SimpleCharacterEditorEd");
	}

	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
