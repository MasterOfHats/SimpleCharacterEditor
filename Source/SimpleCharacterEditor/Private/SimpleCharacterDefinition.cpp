// MIT License - Copyright (c) Louis Lamontagne

#include "SimpleCharacterDefinition.h"

#include "SimpleCharacterDefinitionInterface.h"

#if WITH_EDITOR
#include "EngineUtils.h"
#include "UObject/ObjectSaveContext.h"
#endif

#if WITH_EDITOR
void USimpleCharacterDefinition::PreSave(FObjectPreSaveContext SaveContext)
{
	Super::PreSave(SaveContext);

	if(SaveContext.GetPhase() == EObjectSaveContextPhase::PreSave)
	{
		if(GEditor->GetEditorWorldContext().World())
		for(TActorIterator<AActor> It(GEditor->GetEditorWorldContext().World()); It; ++It)
		{
			if(It->Implements<USimpleCharacterDefinitionInterface>() == false) continue;
			
			if(ISimpleCharacterDefinitionInterface::Execute_GetCharacterDefinition(*It) != this) continue;
			
			It->RerunConstructionScripts();
		}
	}
}
#endif
