// MIT License - Copyright (c) Louis Lamontagne

#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "SimpleCharacterDefinitionFactory.generated.h"

UCLASS()
class USimpleCharacterDefinitionFactory : public UFactory
{
	GENERATED_BODY()

public:
	USimpleCharacterDefinitionFactory();

	virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
