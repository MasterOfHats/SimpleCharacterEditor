// MIT License - Copyright (c) Louis Lamontagne

#include "SimpleCharacterDefinitionFactory.h"
#include "SimpleCharacterDefinition.h"
#include "SimpleCharacterEditorSettings.h"

USimpleCharacterDefinitionFactory::USimpleCharacterDefinitionFactory()
{
	SupportedClass = USimpleCharacterDefinition::StaticClass();
	bCreateNew = true;
	bEditAfterNew = true;
}

UObject* USimpleCharacterDefinitionFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	const USimpleCharacterEditorSettings* Settings = GetDefault<USimpleCharacterEditorSettings>();
	UClass* ClassToCreate = Settings->DefaultDefinitionClass.Get();

	if (ClassToCreate == nullptr)
	{
		ClassToCreate = USimpleCharacterDefinition::StaticClass();
	}

	return NewObject<USimpleCharacterDefinition>(InParent, ClassToCreate, InName, Flags);
}
