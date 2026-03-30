// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "SEditorViewport.h"
#include "EditorViewportClient.h"
#include "AdvancedPreviewScene.h"
#include "SCommonEditorViewportToolbarBase.h"

class FSimpleCharacterDefViewportClient : public FEditorViewportClient
{
public:
	FSimpleCharacterDefViewportClient(FAdvancedPreviewScene& InPreviewScene, const TSharedRef<SEditorViewport>& InViewport);

	virtual void Tick(float DeltaSeconds) override;
};

class FSimpleCharacterDefinitionEditor;
class USimpleCharacterDefinition;

class SSimpleCharacterDefViewport : public SEditorViewport, public ICommonEditorViewportToolbarInfoProvider
{
public:

	SLATE_BEGIN_ARGS(SSimpleCharacterDefViewport) {}
		SLATE_ARGUMENT(FSimpleCharacterDefinitionEditor*, DefinitionEditor)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	void RefreshPreviewActor();

	TSharedRef<FAdvancedPreviewScene> GetPreviewScene() const { return PreviewScene.ToSharedRef(); }

	//~ ICommonEditorViewportToolbarInfoProvider interface
	virtual TSharedRef<SEditorViewport> GetViewportWidget() override;
	virtual TSharedPtr<FExtender> GetExtenders() const override;
	virtual void OnFloatingButtonClicked() override;

protected:

	virtual TSharedRef<FEditorViewportClient> MakeEditorViewportClient() override;
	virtual TSharedPtr<SWidget> MakeViewportToolbar() override;

private:

	FSimpleCharacterDefinitionEditor* DefinitionEditor = nullptr;
	USimpleCharacterDefinition* Asset = nullptr;

	TSharedPtr<FAdvancedPreviewScene> PreviewScene;
	TSharedPtr<FSimpleCharacterDefViewportClient> ViewportClient;
	TWeakObjectPtr<AActor> PreviewActor;
};
