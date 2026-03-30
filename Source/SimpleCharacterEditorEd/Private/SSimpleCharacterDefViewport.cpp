// MIT License - Copyright (c) Louis Lamontagne

#include "SSimpleCharacterDefViewport.h"

#include "SimpleCharacterDefinitionEditor.h"
#include "SimpleCharacterDefinitionInterface.h"
#include "SimpleCharacterEditorSettings.h"
#include "Animation/SkeletalMeshActor.h"
#include "Components/SkeletalMeshComponent.h"

//--------------------------------------------------------------------------------------------------------------------------
// Viewport Client
//--------------------------------------------------------------------------------------------------------------------------
FSimpleCharacterDefViewportClient::FSimpleCharacterDefViewportClient(FAdvancedPreviewScene& InPreviewScene, const TSharedRef<SEditorViewport>& InViewport)
	: FEditorViewportClient(nullptr, &InPreviewScene, StaticCastSharedRef<SEditorViewport>(InViewport))
{
	SetViewLocation(FVector(150.f, 0.f, 200.f));
	SetViewRotation(FRotator(-20.f, 180.f, 0.f));
	SetRealtime(true);
	FEditorViewportClient::SetViewMode(VMI_Lit);
	SetGameView(true);
	
	DefaultOrbitRotation = FRotator(-20.f, -90.f, 0.f);
	DefaultOrbitLookAt = FVector(0.0f, 0.0f, 150.0f);
	EnableCameraLock(true);
}

void FSimpleCharacterDefViewportClient::Tick(float DeltaSeconds)
{
	FEditorViewportClient::Tick(DeltaSeconds);

	if (FPreviewScene* Scene = GetPreviewScene())
	{
		Scene->GetWorld()->Tick(LEVELTICK_All, DeltaSeconds);
	}
}

//--------------------------------------------------------------------------------------------------------------------------
// Viewport Widget
//--------------------------------------------------------------------------------------------------------------------------
void SSimpleCharacterDefViewport::Construct(const FArguments& InArgs)
{
	DefinitionEditor = InArgs._DefinitionEditor;
	Asset = DefinitionEditor->GetEditingAsset();
	PreviewScene = MakeShared<FAdvancedPreviewScene>(FPreviewScene::ConstructionValues());
	


	//Spawning the actor sequence
	do
	{
		const USimpleCharacterEditorSettings* Settings = GetDefault<USimpleCharacterEditorSettings>();
		if (IsValid(Settings) == false) break;
		if (! Settings->PreviewActor) break;
		
		FActorSpawnParameters SpawnInfo;
		SpawnInfo.bDeferConstruction = true;
		PreviewActor = PreviewScene->GetWorld()->SpawnActor<AActor>(Settings->PreviewActor, SpawnInfo);
		if (PreviewActor->Implements<USimpleCharacterDefinitionInterface>())
		{
			ISimpleCharacterDefinitionInterface::Execute_SetCharacterDefinition(PreviewActor.Get(), Asset);
		}
		PreviewActor->FinishSpawning(FTransform::Identity);

	} while (false);
	
	

	SEditorViewport::Construct(SEditorViewport::FArguments());
}

void SSimpleCharacterDefViewport::RefreshPreviewActor()
{
	if (PreviewActor.IsValid())
	{
		if (PreviewActor->Implements<USimpleCharacterDefinitionInterface>())
		{
			ISimpleCharacterDefinitionInterface::Execute_SetCharacterDefinition(PreviewActor.Get(), Asset);
		}
		
		PreviewActor->RerunConstructionScripts();
	}
}

TSharedRef<FEditorViewportClient> SSimpleCharacterDefViewport::MakeEditorViewportClient()
{
	ViewportClient = MakeShareable(new FSimpleCharacterDefViewportClient(*PreviewScene, SharedThis(this)));
	return ViewportClient.ToSharedRef();
}

TSharedPtr<SWidget> SSimpleCharacterDefViewport::MakeViewportToolbar()
{
	return SNew(SCommonEditorViewportToolbarBase, SharedThis(this));
}

TSharedRef<SEditorViewport> SSimpleCharacterDefViewport::GetViewportWidget()
{
	return SharedThis(this);
}

TSharedPtr<FExtender> SSimpleCharacterDefViewport::GetExtenders() const
{
	return MakeShared<FExtender>();
}

void SSimpleCharacterDefViewport::OnFloatingButtonClicked()
{
}
