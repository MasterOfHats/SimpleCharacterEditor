// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "ActorFactories/ActorFactory.h"
#include "ActorFactory_SimpleCharacterDefinition.generated.h"

UCLASS()
class UActorFactory_SimpleCharacterDefinition : public UActorFactory
{
	GENERATED_BODY()

public:

	virtual bool PreSpawnActor(UObject* Asset, FTransform& InOutLocation) override;
	virtual bool CanCreateActorFrom(const FAssetData& AssetData, FText& OutErrorMsg) override;
	virtual AActor* GetDefaultActor( const FAssetData& AssetData ) override;
	virtual UClass* GetDefaultActorClass(const FAssetData& AssetData) override;
	virtual AActor* SpawnActor(UObject* InAsset, ULevel* InLevel, const FTransform& InTransform, const FActorSpawnParameters& InSpawnParams) override;

};
