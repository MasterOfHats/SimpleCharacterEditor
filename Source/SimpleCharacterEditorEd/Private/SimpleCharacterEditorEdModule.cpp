// MIT License - Copyright (c) Louis Lamontagne

#include "SimpleCharacterEditorEdModule.h"

#include "BlueprintEditorModule.h"
#include "SimpleCharacterDefinition.h"
#include "SimpleCharacterDefinitionDetails.h"
#include "PropertyEditorModule.h"

#define LOCTEXT_NAMESPACE "FSimpleCharacterEditorEdModule"

void FSimpleCharacterEditorEdModule::StartupModule()
{

	/*
	FBlueprintEditorModule& BlueprintEditorModule = FModuleManager::GetModuleChecked<FBlueprintEditorModule>("Kismet");

	BlueprintEditorModule.RegisterVariableCustomization(FObjectProperty::StaticClass(),
		FOnGetVariableCustomizationInstance::CreateStatic(&FSimpleCharacterDefinitionDetails::MakeInstance));
		*/
}

void FSimpleCharacterEditorEdModule::ShutdownModule()
{
	/*
	if (FModuleManager::Get().IsModuleLoaded("PropertyEditor"))
	{
		FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
		PropertyModule.UnregisterCustomClassLayout(USimpleCharacterDefinition::StaticClass()->GetFName());
	}
	*/
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FSimpleCharacterEditorEdModule, SimpleCharacterEditorEd)
