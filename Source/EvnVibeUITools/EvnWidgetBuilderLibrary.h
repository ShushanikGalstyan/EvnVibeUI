#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "EvnWidgetBuilderLibrary.generated.h"

class UWidget;
class UWidgetBlueprint;

/**
 * Editor-only: lets Python create Widget Blueprints and fill their widget tree
 * (WidgetTree is not exposed to Python).
 */
UCLASS()
class EVNVIBEUITOOLS_API UEvnWidgetBuilderLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** New WBP at PackagePath/AssetName. Returns nullptr if an asset already exists there (never overwrites). */
	UFUNCTION(BlueprintCallable, Category = "Evn|Widget Builder")
	static UWidgetBlueprint* CreateWidgetBlueprint(const FString& PackagePath, const FString& AssetName, UClass* ParentClass);

	/** Adds a widget named Name under ParentName (None = becomes the root). Returns the template widget to configure. */
	UFUNCTION(BlueprintCallable, Category = "Evn|Widget Builder")
	static UWidget* AddWidget(UWidgetBlueprint* WidgetBlueprint, UClass* WidgetClass, FName Name, FName ParentName);

	/** Adds a widget named Name into the same panel as SiblingName (appended last). Returns nullptr if Name already exists. */
	UFUNCTION(BlueprintCallable, Category = "Evn|Widget Builder")
	static UWidget* AddWidgetBeside(UWidgetBlueprint* WidgetBlueprint, UClass* WidgetClass, FName Name, FName SiblingName);

	/** Like AddWidgetBeside, but inserted right before SiblingName. */
	UFUNCTION(BlueprintCallable, Category = "Evn|Widget Builder")
	static UWidget* AddWidgetBefore(UWidgetBlueprint* WidgetBlueprint, UClass* WidgetClass, FName Name, FName SiblingName);

	/** Template widget by name (to edit its slot / properties). */
	UFUNCTION(BlueprintCallable, Category = "Evn|Widget Builder")
	static UWidget* FindWidget(UWidgetBlueprint* WidgetBlueprint, FName Name);

	/** Renames a widget of the tree. False if OldName is missing or NewName is taken. */
	UFUNCTION(BlueprintCallable, Category = "Evn|Widget Builder")
	static bool RenameWidget(UWidgetBlueprint* WidgetBlueprint, FName OldName, FName NewName);

	/** Marks the WBP modified and compiles it. */
	UFUNCTION(BlueprintCallable, Category = "Evn|Widget Builder")
	static bool CompileWidgetBlueprint(UWidgetBlueprint* WidgetBlueprint);
};
