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
	if (!ParentClass) return nullptr;

	const FString PackageName = PackagePath / AssetName;
	if (FindPackage(nullptr, *PackageName) || FPackageName::DoesPackageExist(PackageName))
	{
		UE_LOG(LogTemp, Warning, TEXT("[WidgetBuilder] %s already exists, skipped"), *PackageName);
		return nullptr;
	}

	UPackage* Package = CreatePackage(*PackageName);
	UBlueprint* BP = FKismetEditorUtilities::CreateBlueprint(ParentClass, Package, FName(*AssetName), BPTYPE_Normal,
		UWidgetBlueprint::StaticClass(), UWidgetBlueprintGeneratedClass::StaticClass());
	UWidgetBlueprint* WBP = Cast<UWidgetBlueprint>(BP);
	if (!WBP) return nullptr;

	FAssetRegistryModule::AssetCreated(WBP);
	Package->MarkPackageDirty();
	return WBP;
}

UWidget* UEvnWidgetBuilderLibrary::AddWidget(UWidgetBlueprint* WidgetBlueprint, UClass* WidgetClass, FName Name, FName ParentName)
{
	if (!WidgetBlueprint || !WidgetBlueprint->WidgetTree || !WidgetClass || !WidgetClass->IsChildOf(UWidget::StaticClass())) return nullptr;

	UWidgetTree* Tree = WidgetBlueprint->WidgetTree;
	Tree->Modify();
	UWidget* Widget = Tree->ConstructWidget<UWidget>(TSubclassOf<UWidget>(WidgetClass), Name);
	if (!Widget) return nullptr;

	if (ParentName.IsNone())
	{
		Tree->RootWidget = Widget;
	}
	else
	{
		UPanelWidget* Parent = Cast<UPanelWidget>(Tree->FindWidget(ParentName));
		if (!Parent)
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

bool UEvnWidgetBuilderLibrary::CompileWidgetBlueprint(UWidgetBlueprint* WidgetBlueprint)
{
	if (!WidgetBlueprint) return false;
	FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(WidgetBlueprint);
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);
	WidgetBlueprint->MarkPackageDirty();
	return WidgetBlueprint->Status != BS_Error;
}
