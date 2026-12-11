#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Engine/DataTable.h"
#include "Input/UIActionBindingHandle.h"
#include "CustomizeUserWidget.generated.h"

class UWidgetSwitcher;
class UGarageVM;
class UCarBuildVM;
class UGlobalHeaderUserWidget;
class UCurrentBuildUserWidget;
class UTabButtonBase;
class UKeyHintUserWidget;
class UPaintPanelUserWidget;
class UCustomColorPopupUserWidget;

/**
 * CUSTOMIZE screen: header, current build panel, PAINT / VINYLS tabs, paint panel, key hints, custom color popup.
 * E = choose a color, ESC = back (or closes the popup), A / D = browse colors.
 */
UCLASS(Abstract)
class EVNVIBEUI_API UCustomizeUserWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	/** Header stats + current build panel. Call before ActivateWidget(). */
	UFUNCTION(BlueprintCallable) void SetVMs(UGarageVM* InGarageVM, UCarBuildVM* InCarBuildVM);

	DECLARE_MULTICAST_DELEGATE(FOnCustomizeClosed);
	FOnCustomizeClosed OnClosed;

protected:
	virtual void NativePreConstruct() override;
	/** Writes the texts below into the child widgets. */
	void ApplyLabels();
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	void ShowTab(int32 InIndex);
	bool IsPopupOpen() const;
	void OpenCustomColorPopup();
	// NativeOnInitialized steps
	void BindInputActions();
	void SetupKeyHints();
	/** Tabs, paint panel, custom color popup. */
	void BindChildEvents();

	void HandleSelectAction();
	/** A / D: Dir = -1 / +1 */
	void HandleBrowse(int32 Dir);


	// --- Input (rows in DT_CommonInputActions)
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle SelectAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BackAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BrowseLeftAction;
	UPROPERTY(EditAnywhere, Category = "Input") FDataTableRowHandle BrowseRightAction;

	TArray<FUIActionBindingHandle> ActionHandles;

	UPROPERTY(Transient) TObjectPtr<UGarageVM> GarageVM;
	UPROPERTY(Transient) TObjectPtr<UCarBuildVM> CarBuildVM;

	// --- Widgets
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UGlobalHeaderUserWidget> GlobalHeader;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCurrentBuildUserWidget> CurrentBuild;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTabButtonBase> PaintTab;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTabButtonBase> VinylsTab;
	/** 0 = paint panel, 1 = vinyls (placeholder). */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UWidgetSwitcher> WidgetSwitcherTabs;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UPaintPanelUserWidget> PaintPanel;
	/** "[E] Choose a color" / "[ESC] Back" / "[A / D] Browse colors" */
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> KeyHintSelect;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> KeyHintBack;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UKeyHintUserWidget> KeyHintBrowse;
	UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UCustomColorPopupUserWidget> CustomColorPopup;

	// --- Texts
	UPROPERTY(EditAnywhere, Category = "Texts") FText TitleText = NSLOCTEXT("Customize", "Title", "CUSTOMIZE");
	UPROPERTY(EditAnywhere, Category = "Texts") FText SelectHintText = NSLOCTEXT("Customize", "KeySelect", "Choose a color");
	UPROPERTY(EditAnywhere, Category = "Texts") FText BackHintText = NSLOCTEXT("Customize", "KeyBack", "Back");
	UPROPERTY(EditAnywhere, Category = "Texts") FText BrowseHintText = NSLOCTEXT("Customize", "KeyBrowse", "Browse colors");

	// --- Indices in WidgetSwitcherTabs
	UPROPERTY(EditAnywhere, Category = "Tabs", meta = (ClampMin = "0")) int32 PaintTabIndex = 0;
	UPROPERTY(EditAnywhere, Category = "Tabs", meta = (ClampMin = "0")) int32 VinylsTabIndex = 1;

	// --- Labels of the child widgets
	UPROPERTY(EditAnywhere, Category = "Texts") FText PaintTabText = NSLOCTEXT("Customize", "PaintTab", "PAINT");
	UPROPERTY(EditAnywhere, Category = "Texts") FText VinylsTabText = NSLOCTEXT("Customize", "VinylsTab", "VINYLS");
};
