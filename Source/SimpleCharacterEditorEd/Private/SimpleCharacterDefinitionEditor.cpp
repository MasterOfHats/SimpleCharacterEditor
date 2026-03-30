// MIT License - Copyright (c) Louis Lamontagne

#include "SimpleCharacterDefinitionEditor.h"

#include "SSimpleCharacterDefViewport.h"
#include "SimpleCharacterDefinition.h"
#include "IDetailsView.h"
#include "PropertyEditorModule.h"
#include "SAdvancedPreviewDetailsTab.h"
#include "Widgets/Docking/SDockTab.h"

#define LOCTEXT_NAMESPACE "SimpleCharacterDefinitionEditor"

const FName FSimpleCharacterDefinitionEditor::ViewportTabId(TEXT("SimpleCharacterDefEditor_Viewport"));
const FName FSimpleCharacterDefinitionEditor::DetailsTabId(TEXT("SimpleCharacterDefEditor_Details"));
const FName FSimpleCharacterDefinitionEditor::PreviewSceneSettingsTabId(TEXT("SimpleCharacterDefEditor_PreviewSceneSettings"));

//--------------------------------------------------------------------------------------------------------------------------
void FSimpleCharacterDefinitionEditor::InitEditor(const EToolkitMode::Type Mode, const TSharedPtr<IToolkitHost>& InitToolkitHost, USimpleCharacterDefinition* InAsset)
{
	EditingAsset = InAsset;

	const TSharedRef<FTabManager::FLayout> StandaloneDefaultLayout =
		FTabManager::NewLayout("SimpleCharacterDefinitionEditor_Layout_v2")
		->AddArea
		(
			FTabManager::NewPrimaryArea()
			->SetOrientation(Orient_Horizontal)
			->Split
			(
				FTabManager::NewStack()
				->SetSizeCoefficient(0.6f)
				->AddTab(ViewportTabId, ETabState::OpenedTab)
			)
			->Split
			(
				FTabManager::NewStack()
				->SetSizeCoefficient(0.4f)
				->AddTab(DetailsTabId, ETabState::OpenedTab)
				->AddTab(PreviewSceneSettingsTabId, ETabState::OpenedTab)
				->SetForegroundTab(DetailsTabId)
			)
		);

	InitAssetEditor(
		Mode,
		InitToolkitHost,
		TEXT("SimpleCharacterDefinitionEditorApp"),
		StandaloneDefaultLayout,
		true,
		true,
		InAsset);
}

//--------------------------------------------------------------------------------------------------------------------------
void FSimpleCharacterDefinitionEditor::RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
	WorkspaceMenuCategory = InTabManager->AddLocalWorkspaceMenuCategory(
		LOCTEXT("WorkspaceMenu", "Simple Character Definition Editor"));

	FAssetEditorToolkit::RegisterTabSpawners(InTabManager);

	InTabManager->RegisterTabSpawner(ViewportTabId,
		FOnSpawnTab::CreateSP(this, &FSimpleCharacterDefinitionEditor::SpawnTab_Viewport))
		.SetDisplayName(LOCTEXT("ViewportTab", "Viewport"))
		.SetGroup(WorkspaceMenuCategory.ToSharedRef());

	InTabManager->RegisterTabSpawner(DetailsTabId,
		FOnSpawnTab::CreateSP(this, &FSimpleCharacterDefinitionEditor::SpawnTab_Details))
		.SetDisplayName(LOCTEXT("DetailsTab", "Details"))
		.SetGroup(WorkspaceMenuCategory.ToSharedRef());

	InTabManager->RegisterTabSpawner(PreviewSceneSettingsTabId,
		FOnSpawnTab::CreateSP(this, &FSimpleCharacterDefinitionEditor::SpawnTab_PreviewSceneSettings))
		.SetDisplayName(LOCTEXT("PreviewSceneSettingsTab", "Preview Scene Settings"))
		.SetGroup(WorkspaceMenuCategory.ToSharedRef());
}

//--------------------------------------------------------------------------------------------------------------------------
void FSimpleCharacterDefinitionEditor::UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
	FAssetEditorToolkit::UnregisterTabSpawners(InTabManager);

	InTabManager->UnregisterTabSpawner(ViewportTabId);
	InTabManager->UnregisterTabSpawner(DetailsTabId);
	InTabManager->UnregisterTabSpawner(PreviewSceneSettingsTabId);
}

//--------------------------------------------------------------------------------------------------------------------------
TSharedRef<SDockTab> FSimpleCharacterDefinitionEditor::SpawnTab_Viewport(const FSpawnTabArgs& Args)
{
	Viewport = SNew(SSimpleCharacterDefViewport)
		.DefinitionEditor(this);

	return SNew(SDockTab)
		.Label(LOCTEXT("ViewportTabLabel", "Viewport"))
		[
			Viewport.ToSharedRef()
		];
}

//--------------------------------------------------------------------------------------------------------------------------
TSharedRef<SDockTab> FSimpleCharacterDefinitionEditor::SpawnTab_Details(const FSpawnTabArgs& Args)
{
	FPropertyEditorModule& PropertyEditorModule =
		FModuleManager::LoadModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));

	FDetailsViewArgs DetailsViewArgs;
	DetailsViewArgs.bAllowSearch = true;
	DetailsViewArgs.bLockable = false;
	DetailsViewArgs.bUpdatesFromSelection = false;
	DetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;

	DetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
	DetailsView->SetObject(EditingAsset);

	DetailsView->OnFinishedChangingProperties().AddLambda([this](const FPropertyChangedEvent&)
	{
		if (Viewport.IsValid())
		{
			Viewport->RefreshPreviewActor();
		}
	});

	return SNew(SDockTab)
		.Label(LOCTEXT("DetailsTabLabel", "Details"))
		[
			DetailsView.ToSharedRef()
		];
}

//--------------------------------------------------------------------------------------------------------------------------
TSharedRef<SDockTab> FSimpleCharacterDefinitionEditor::SpawnTab_PreviewSceneSettings(const FSpawnTabArgs& Args)
{
	TSharedRef<SAdvancedPreviewDetailsTab> PreviewDetailsTab =
		SNew(SAdvancedPreviewDetailsTab, Viewport->GetPreviewScene());

	return SNew(SDockTab)
		.Label(LOCTEXT("PreviewSceneSettingsTabLabel", "Preview Scene Settings"))
		[
			PreviewDetailsTab
		];
}

//--------------------------------------------------------------------------------------------------------------------------
FName FSimpleCharacterDefinitionEditor::GetToolkitFName() const
{
	return FName("SimpleCharacterDefinitionEditor");
}

//--------------------------------------------------------------------------------------------------------------------------
FText FSimpleCharacterDefinitionEditor::GetBaseToolkitName() const
{
	return LOCTEXT("ToolkitName", "Simple Character Definition Editor");
}

//--------------------------------------------------------------------------------------------------------------------------
FString FSimpleCharacterDefinitionEditor::GetWorldCentricTabPrefix() const
{
	return LOCTEXT("WorldCentricTabPrefix", "SimpleCharacterDef ").ToString();
}

//--------------------------------------------------------------------------------------------------------------------------
FLinearColor FSimpleCharacterDefinitionEditor::GetWorldCentricTabColorScale() const
{
	return FLinearColor(FColor(150, 200, 235));
}

#undef LOCTEXT_NAMESPACE
