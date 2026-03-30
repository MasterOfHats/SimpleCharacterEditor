// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "Toolkits/AssetEditorToolkit.h"

class USimpleCharacterDefinition;
class SSimpleCharacterDefViewport;
class IDetailsView;

class FSimpleCharacterDefinitionEditor : public FAssetEditorToolkit
{
public:

	void InitEditor(const EToolkitMode::Type Mode, const TSharedPtr<IToolkitHost>& InitToolkitHost, USimpleCharacterDefinition* InAsset);

	//~ FAssetEditorToolkit interface
	virtual void RegisterTabSpawners(const TSharedRef<FTabManager>& TabManager) override;
	virtual void UnregisterTabSpawners(const TSharedRef<FTabManager>& TabManager) override;
	virtual FName GetToolkitFName() const override;
	virtual FText GetBaseToolkitName() const override;
	virtual FString GetWorldCentricTabPrefix() const override;
	virtual FLinearColor GetWorldCentricTabColorScale() const override;

	
	//
	USimpleCharacterDefinition* GetEditingAsset() const
	{
		return EditingAsset;
	}
private:

	TSharedRef<SDockTab> SpawnTab_Viewport(const FSpawnTabArgs& Args);
	TSharedRef<SDockTab> SpawnTab_Details(const FSpawnTabArgs& Args);
	TSharedRef<SDockTab> SpawnTab_PreviewSceneSettings(const FSpawnTabArgs& Args);

	USimpleCharacterDefinition* EditingAsset = nullptr;
	TSharedPtr<IDetailsView> DetailsView;
	TSharedPtr<SSimpleCharacterDefViewport> Viewport;

	static const FName ViewportTabId;
	static const FName DetailsTabId;
	static const FName PreviewSceneSettingsTabId;
};
