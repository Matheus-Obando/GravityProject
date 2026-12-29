// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "InputCoreTypes.h"
#include "GPTeleportMenuWidget.generated.h"

class AGPTeleportPoint;
class SWidget;
class UBorder;
class UTextBlock;
class UUniformGridPanel;

DECLARE_DELEGATE_OneParam(FGPTeleportDestinationDelegate, AGPTeleportPoint*);

/** A Teleport Menu button that remembers the Teleport Point it sends the player to. Created by the Teleport Menu only. */
UCLASS(NotBlueprintable, HideDropdown)
class GRAVITYPROJECT_API UGPTeleportMenuButton : public UButton
{
	GENERATED_BODY()

public:

	/** Sets the Teleport Point this button sends the player to. */
	void SetDestination(AGPTeleportPoint* NewDestination);

	/** Runs when the button is clicked, with the button's Teleport Point. */
	FGPTeleportDestinationDelegate OnDestinationClicked;

private:

	UFUNCTION()
	void HandleClicked();

	TWeakObjectPtr<AGPTeleportPoint> Destination;
};

/**
 * The screen of the Teleport Menu: a small key reminder while it is closed, and a panel with one button per Teleport
 * Point while it is open. It is built in code, so it needs no Widget Blueprint. The Teleport Menu actor creates it.
 */
UCLASS(NotBlueprintable, HideDropdown)
class GRAVITYPROJECT_API UGPTeleportMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** Sets the heading, the key shown in the hints, the number of button columns and whether the closed-menu hint shows. */
	void SetUpMenu(const FText& NewTitle, const FKey& NewToggleKey, int32 NewColumns, bool bNewShowKeyHint);

	/** Replaces the buttons with one button per Teleport Point, in the given order. */
	void SetDestinations(const TArray<AGPTeleportPoint*>& Destinations);

	/** Shows the panel (open) or only the key hint (closed). */
	void SetMenuOpen(bool bOpen);

	/** The widget that takes keyboard focus when the menu opens: the first button, or the menu itself when it has none. */
	TSharedPtr<SWidget> GetFocusTarget();

	/** Runs when the player picks a Teleport Point. */
	FGPTeleportDestinationDelegate OnDestinationChosen;

	/** Runs when the player presses the menu key or clicks outside the panel while the menu is open. */
	FSimpleDelegate OnCloseRequested;

protected:

	virtual void NativeOnInitialized() override;

	virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

private:

	/** Text sizes, in points. */
	static constexpr int32 TitleFontSize = 26;
	static constexpr int32 ButtonFontSize = 16;
	static constexpr int32 HintFontSize = 13;

	/** Corner radius of the panel and of the buttons, in pixels. */
	static constexpr float CornerRadius = 8.f;

	/** Narrowest a button can be, in pixels, so short names still give an easy target. */
	static constexpr float MinimumButtonWidth = 240.f;

	static constexpr FLinearColor PanelColor = FLinearColor(0.01f, 0.012f, 0.02f, 0.88f);
	static constexpr FLinearColor ButtonColor = FLinearColor(0.06f, 0.07f, 0.1f, 1.f);
	static constexpr FLinearColor ButtonHoveredColor = FLinearColor(0.75f, 0.25f, 0.02f, 1.f);
	static constexpr FLinearColor ButtonPressedColor = FLinearColor(0.45f, 0.14f, 0.01f, 1.f);
	static constexpr FLinearColor HintColor = FLinearColor(0.7f, 0.7f, 0.7f, 1.f);

	UTextBlock* MakeText(const FText& Text, int32 FontSize, const FLinearColor& Color) const;

	UGPTeleportMenuButton* MakeDestinationButton(AGPTeleportPoint* Destination);

	void HandleButtonClicked(AGPTeleportPoint* Destination);

	/** Updates the hint texts with the current Toggle Key. */
	void RefreshHints();

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> ClosedHintText;

	UPROPERTY(Transient)
	TObjectPtr<UBorder> MenuPanel;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(Transient)
	TObjectPtr<UUniformGridPanel> DestinationGrid;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> OpenHintText;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UGPTeleportMenuButton>> DestinationButtons;

	FKey ToggleKey = EKeys::Tab;

	int32 Columns = 3;

	bool bShowKeyHint = true;

	bool bMenuOpen = false;
};
