#include "EvnWidgetBuilderLibrary.h"
#include "WidgetBlueprint.h"
#include "Blueprint/WidgetTree.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "Components/PanelWidget.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/Package.h"

UWidgetBlueprint* UEvnWidgetBuilderLibrary::CreateWidgetBlueprint(const FString& PackagePath, const FString& AssetName, UClass* ParentClass)
{
	if (!IsValid(ParentClass)) { return nullptr; }

	const FString PackageName = PackagePath / AssetName;
	if (FindPackage(nullptr, *PackageName) || FPackageName::DoesPackageExist(PackageName))
	{
		UE_LOG(LogTemp, Warning, TEXT("[WidgetBuilder] %s already exists, skipped"), *PackageName);
		return nullptr;
	}

	UPackage* Package = CreatePackage(*PackageName);
	if (!IsValid(Package)) { return nullptr; }
	UBlueprint* BP = FKismetEditorUtilities::CreateBlueprint(ParentClass, Package, FName(*AssetName), BPTYPE_Normal,
		UWidgetBlueprint::StaticClass(), UWidgetBlueprintGeneratedClass::StaticClass());
	UWidgetBlueprint* WBP = Cast<UWidgetBlueprint>(BP);
	if (!IsValid(WBP)) { return nullptr; }

	FAssetRegistryModule::AssetCreated(WBP);
	Package->MarkPackageDirty();
	return WBP;
}

UWidget* UEvnWidgetBuilderLibrary::AddWidget(UWidgetBlueprint* WidgetBlueprint, UClass* WidgetClass, FName Name, FName ParentName)
{
	if (!IsValid(WidgetBlueprint) || !IsValid(WidgetBlueprint->WidgetTree) || !IsValid(WidgetClass) || !WidgetClass->IsChildOf(UWidget::StaticClass())) { return nullptr; }

	UWidgetTree* Tree = WidgetBlueprint->WidgetTree;
	Tree->Modify();
	UWidget* Widget = Tree->ConstructWidget<UWidget>(TSubclassOf<UWidget>(WidgetClass), Name);
	if (!IsValid(Widget)) { return nullptr; }

	if (ParentName.IsNone())
	{
		Tree->RootWidget = Widget;
	}
	else
	{
		UPanelWidget* Parent = Cast<UPanelWidget>(Tree->FindWidget(ParentName));
		if (!IsValid(Parent))
		{
			UE_LOG(LogTemp, Error, TEXT("[WidgetBuilder] parent %s not found / not a panel"), *ParentName.ToString());
			return nullptr;
		}
		Parent->AddChild(Widget);
	}

	Widget->bIsVariable = true;
	WidgetBlueprint->OnVariableAdded(Widget->GetFName());
	return Widget;
}

UWidget* UEvnWidgetBuilderLibrary::AddWidgetBeside(UWidgetBlueprint* WidgetBlueprint, UClass* WidgetClass, FName Name, FName SiblingName)
{
	if (!IsValid(WidgetBlueprint) || !IsValid(WidgetBlueprint->WidgetTree)) { return nullptr; }
	UWidgetTree* Tree = WidgetBlueprint->WidgetTree;
	if (Tree->FindWidget(Name))
	{
		UE_LOG(LogTemp, Warning, TEXT("[WidgetBuilder] %s already exists, skipped"), *Name.ToString());
		return nullptr;
	}
	UWidget* Sibling = Tree->FindWidget(SiblingName);
	UPanelWidget* Parent = IsValid(Sibling) ? Sibling->GetParent() : nullptr;
	if (!IsValid(Parent))
	{
		UE_LOG(LogTemp, Error, TEXT("[WidgetBuilder] sibling %s not found / has no parent"), *SiblingName.ToString());
		return nullptr;
	}
	return AddWidget(WidgetBlueprint, WidgetClass, Name, Parent->GetFName());
}

UWidget* UEvnWidgetBuilderLibrary::AddWidgetBefore(UWidgetBlueprint* WidgetBlueprint, UClass* WidgetClass, FName Name, FName SiblingName)
{
	UWidget* Sibling = FindWidget(WidgetBlueprint, SiblingName);
	UPanelWidget* Parent = IsValid(Sibling) ? Sibling->GetParent() : nullptr;
	UWidget* Widget = IsValid(Parent) ? AddWidgetBeside(WidgetBlueprint, WidgetClass, Name, SiblingName) : nullptr;
	if (!IsValid(Widget)) { return nullptr; }
	Parent->ShiftChild(Parent->GetChildIndex(Sibling), Widget); // move in front of the sibling
	return Widget;
}

UWidget* UEvnWidgetBuilderLibrary::FindWidget(UWidgetBlueprint* WidgetBlueprint, FName Name)
{
	return IsValid(WidgetBlueprint) && IsValid(WidgetBlueprint->WidgetTree) ? WidgetBlueprint->WidgetTree->FindWidget(Name) : nullptr;
}

bool UEvnWidgetBuilderLibrary::CompileWidgetBlueprint(UWidgetBlueprint* WidgetBlueprint)
{
	if (!IsValid(WidgetBlueprint)) { return false; }
	FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(WidgetBlueprint);
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);
	WidgetBlueprint->MarkPackageDirty();
	return WidgetBlueprint->Status != BS_Error;
}

bool UEvnWidgetBuilderLibrary::RenameWidget(UWidgetBlueprint* WidgetBlueprint, FName OldName, FName NewName)
{
	UWidget* Widget = FindWidget(WidgetBlueprint, OldName);
	if (!IsValid(Widget) || IsValid(FindWidget(WidgetBlueprint, NewName))) { return false; }

	Widget->Rename(*NewName.ToString(), nullptr, REN_DontCreateRedirectors);
	Widget->SetDisplayLabel(NewName.ToString());
	WidgetBlueprint->OnVariableRenamed(OldName, NewName);
	return true;
}
