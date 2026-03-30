// MIT License - Copyright (c) Louis Lamontagne

#include "AssetDefinition_SimpleCharacterDefinition.h"
#include "SimpleCharacterDefinition.h"
#include "SimpleCharacterDefinitionEditor.h"

FText UAssetDefinition_SimpleCharacterDefinition::GetAssetDisplayName() const
{
	return NSLOCTEXT("AssetDefinitions", "SimpleCharacterDefinition", "Simple Character Definition");
}

TSoftClassPtr<UObject> UAssetDefinition_SimpleCharacterDefinition::GetAssetClass() const
{
	return USimpleCharacterDefinition::StaticClass();
}

FLinearColor UAssetDefinition_SimpleCharacterDefinition::GetAssetColor() const
{
	return FLinearColor(FColor(150, 200, 235));
}

TConstArrayView<FAssetCategoryPath> UAssetDefinition_SimpleCharacterDefinition::GetAssetCategories() const
{
	static const auto Categories = { FAssetCategoryPath(EAssetCategoryPaths::Gameplay) };
	return Categories;
}

EAssetCommandResult UAssetDefinition_SimpleCharacterDefinition::OpenAssets(const FAssetOpenArgs& OpenArgs) const
{
	for (USimpleCharacterDefinition* Asset : OpenArgs.LoadObjects<USimpleCharacterDefinition>())
	{
		TSharedRef<FSimpleCharacterDefinitionEditor> Editor = MakeShared<FSimpleCharacterDefinitionEditor>();
		Editor->InitEditor(OpenArgs.GetToolkitMode(), OpenArgs.ToolkitHost, Asset);
	}
	return EAssetCommandResult::Handled;
}
