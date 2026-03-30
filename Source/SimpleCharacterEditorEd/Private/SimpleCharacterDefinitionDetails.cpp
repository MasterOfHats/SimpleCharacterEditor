// MIT License - Copyright (c) Louis Lamontagne

#include "SimpleCharacterDefinitionDetails.h"

#include "BlueprintEditorModule.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "PropertyCustomizationHelpers.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "UObject/FieldIterator.h"

static const FName ContentFolderMeta(TEXT("ContentFolder"));

TSharedPtr<IDetailCustomization> FSimpleCharacterDefinitionDetails::MakeInstance(TSharedPtr<IBlueprintEditor> InBlueprintEditor)
{
	const TArray<UObject*>* Objects = (InBlueprintEditor.IsValid() ? InBlueprintEditor->GetObjectsCurrentlyBeingEdited() : nullptr);
	if (Objects && Objects->Num() == 1)
	{
		if (UBlueprint* Blueprint = Cast<UBlueprint>((*Objects)[0]))
		{
			if (Blueprint->ParentClass)
			{
				return MakeShareable(new FSimpleCharacterDefinitionDetails(InBlueprintEditor, Blueprint));
			}
		}
	}

	return nullptr;
}

void FSimpleCharacterDefinitionDetails::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
	TArray<TWeakObjectPtr<UObject>> ObjectsBeingCustomized;
	DetailBuilder.GetObjectsBeingCustomized(ObjectsBeingCustomized);
	if (ObjectsBeingCustomized.Num() > 0 && BlueprintEditor.IsValid())
	{
		UPropertyWrapper* PropertyWrapper = Cast<UPropertyWrapper>(ObjectsBeingCustomized[0].Get());
		TWeakFieldPtr<FProperty> PropertyBeingCustomized = PropertyWrapper ? PropertyWrapper->GetProperty() : nullptr;

		auto FindPropPred = [PropertyBeingCustomized](FBPVariableDescription& Desc)
		{
			if (!PropertyBeingCustomized.IsValid()) return false;

			return PropertyBeingCustomized->GetFName() == Desc.VarName;
		};
		
		FBPVariableDescription* Found = Blueprint->NewVariables.FindByPredicate(FindPropPred);

		if(PropertyBeingCustomized.IsValid() && Found)
		{
			
			//Metadata stuff
			IDetailCategoryBuilder& MetadataCategory = DetailBuilder.EditCategory("Something");
			
			MetadataCategory.AddCustomRow(INVTEXT("ContentFilter"))
				.NameContent()
				[
					SNew(STextBlock)
					.Text(INVTEXT("Content Filter"))
				]
				.ValueContent()
				[
					SNew(SCheckBox)
					.IsChecked_Lambda([PropertyBeingCustomized]() -> ECheckBoxState
					{
						if(!PropertyBeingCustomized.IsValid()) return ECheckBoxState::Unchecked;
						
						return PropertyBeingCustomized->HasMetaData(ContentFolderMeta) ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
					})
					.OnCheckStateChanged_Lambda([PropertyBeingCustomized, FindPropPred, this](ECheckBoxState State)
					{
						if(!PropertyBeingCustomized.IsValid()) return;
						
						if(Blueprint.IsValid())
						{
							FBPVariableDescription* FoundElement = Blueprint->NewVariables.FindByPredicate(FindPropPred);

							if(FoundElement)
							{
								if(FoundElement->HasMetaData(ContentFolderMeta))
								{
									FoundElement->RemoveMetaData(ContentFolderMeta);
								} else
								{
									FoundElement->SetMetaData(ContentFolderMeta, "");
								}
								
							}
							Blueprint->Modify();
							FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint.Get());
						}
					})
				];

			MetadataCategory.AddCustomRow(INVTEXT("Content Filter Area"))
			.NameContent()
				[
					SNew(STextBlock)
						.Text(INVTEXT("Content Filter Path"))
				]
			.ValueContent()
			[
				SNew(SEditableTextBox)
				.Text_Lambda([PropertyBeingCustomized]() -> FText
				{
					return FText::FromString( PropertyBeingCustomized->HasMetaData(ContentFolderMeta) ? FName(PropertyBeingCustomized->GetMetaData(ContentFolderMeta)).ToString() : "");
				})
				.OnTextChanged_Lambda([FindPropPred, this](FText NewText)
				{
					FBPVariableDescription* FoundElement = Blueprint->NewVariables.FindByPredicate(FindPropPred);
					if(FoundElement)
					{
						FoundElement->SetMetaData(ContentFolderMeta, NewText.ToString());
					}

					Blueprint->Modify();
					FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint.Get());
				})
			]
			.EditCondition(TAttribute<bool>::CreateLambda([PropertyBeingCustomized]() -> bool
			{
				if(!PropertyBeingCustomized.IsValid()) return false;
				return PropertyBeingCustomized->HasMetaData(ContentFolderMeta);
			}), FOnBooleanValueChanged());


		}
	}
}
