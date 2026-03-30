// MIT License - Copyright (c) Louis Lamontagne

#include "ActorFactory_SimpleCharacterDefinition.h"

#include "SimpleCharacterDefinition.h"
#include "SimpleCharacterDefinitionInterface.h"
#include "SimpleCharacterEditorSettings.h"



bool UActorFactory_SimpleCharacterDefinition::PreSpawnActor(UObject* Asset, FTransform& InOutLocation)
{
	return true;
}

bool UActorFactory_SimpleCharacterDefinition::CanCreateActorFrom(const FAssetData& AssetData, FText& OutErrorMsg)
{
	if (!AssetData.IsValid() || !AssetData.GetClass()->IsChildOf(USimpleCharacterDefinition::StaticClass()))
	{
		OutErrorMsg = NSLOCTEXT("ActorFactory", "NoCharacterDef", "No valid Simple Character Definition was specified.");
		return false;
	}

	const USimpleCharacterEditorSettings* Settings = GetDefault<USimpleCharacterEditorSettings>();
	if (!Settings->PreviewActor)
	{
		OutErrorMsg = NSLOCTEXT("ActorFactory", "NoPreviewActor", "No Preview Actor class configured in Simple Character Editor settings.");
		return false;
	}

	return true;
}

AActor* UActorFactory_SimpleCharacterDefinition::GetDefaultActor(const FAssetData& AssetData)
{
	UClass* GeneratedClass = GetDefaultActorClass(AssetData);
	return GeneratedClass ? GeneratedClass->GetDefaultObject<AActor>() : nullptr;
}

UClass* UActorFactory_SimpleCharacterDefinition::GetDefaultActorClass(const FAssetData& AssetData)
{
	const USimpleCharacterEditorSettings* Settings = GetDefault<USimpleCharacterEditorSettings>();
	return Settings->PreviewActor.Get();
}

AActor* UActorFactory_SimpleCharacterDefinition::SpawnActor(UObject* InAsset, ULevel* InLevel, const FTransform& InTransform, const FActorSpawnParameters& InSpawnParams)
{
	USimpleCharacterDefinition* Definition = Cast<USimpleCharacterDefinition>(InAsset);
	const USimpleCharacterEditorSettings* Settings = GetDefault<USimpleCharacterEditorSettings>();
	UClass* ActorClass = Settings->PreviewActor.Get();

	if (ActorClass == nullptr || Definition == nullptr)
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnParams(InSpawnParams);
	SpawnParams.OverrideLevel = InLevel;
	SpawnParams.bDeferConstruction = true;

	AActor* NewActor = InLevel->GetWorld()->SpawnActor<AActor>(ActorClass, InTransform.GetLocation(),  InTransform.GetRotation().Rotator(), SpawnParams);
	if (NewActor == nullptr)
	{
		return nullptr;
	}
	
	if (NewActor->Implements<USimpleCharacterDefinitionInterface>())                                                                                                                                                                                                                                 
	{                                                                                                                                                                                                                                                                                                
		ISimpleCharacterDefinitionInterface::Execute_SetCharacterDefinition(NewActor, Definition);                                                                                                                                                                                                     
	}   
	
	NewActor->FinishSpawning(InTransform);
	
	return NewActor;
}

