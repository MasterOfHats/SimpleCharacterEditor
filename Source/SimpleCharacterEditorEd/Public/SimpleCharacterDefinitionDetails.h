// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "IDetailCustomization.h"

class FSimpleCharacterDefinitionDetails : public IDetailCustomization
{
public:
	FSimpleCharacterDefinitionDetails(TSharedPtr<IBlueprintEditor> InBlueprintEditor, UBlueprint* InBlueprint)
	: BlueprintEditor(InBlueprintEditor), Blueprint(InBlueprint) {};

	static TSharedPtr<IDetailCustomization> MakeInstance(TSharedPtr<IBlueprintEditor> InBlueprintEditor);

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
	
private:
	TWeakPtr<IBlueprintEditor> BlueprintEditor;
	
	TWeakObjectPtr<UBlueprint> Blueprint;
};
