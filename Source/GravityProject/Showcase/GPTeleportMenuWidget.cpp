// Fill out your copyright notice in the Description page of Project Settings.

#include "Showcase/GPTeleportMenuWidget.h"
#include "Showcase/GPTeleportPoint.h"
#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Components/Border.h"
#include "Components/ButtonSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/TextBlock.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Styling/SlateTypes.h"

#define LOCTEXT_NAMESPACE "GPTeleportMenu"

void UGPTeleportMenuButton::SetDestination(AGPTeleportPoint* NewDestination)
{
	Destination = NewDestination;
	OnClicked.AddUniqueDynamic(this, &UGPTeleportMenuButton::HandleClicked);
}

void UGPTeleportMenuButton::HandleClicked()
{
	if (AGPTeleportPoint* ChosenDestination = Destination.Get())
	{
		OnDestinationClicked.ExecuteIfBound(ChosenDestination);
	}
}

void UGPTeleportMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// Focusable so the menu still gets the menu key when it opens with no buttons.
	SetIsFocusable(true);

	UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("Root"));
	Root->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	WidgetTree->RootWidget = Root;

	ClosedHintText = MakeText(FText::GetEmpty(), HintFontSize, HintColor);
	if (UOverlaySlot* HintSlot = Root->AddChildToOverlay(ClosedHintText))
	{
		HintSlot->SetHorizontalAlignment(HAlign_Left);
		HintSlot->SetVerticalAlignment(VAlign_Bottom);
		HintSlot->SetPadding(FMargin(24.f, 0.f, 0.f, 20.f));
	}

	MenuPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("MenuPanel"));
	MenuPanel->SetBrush(FSlateRoundedBoxBrush(PanelColor, CornerRadius));
	MenuPanel->SetPadding(FMargin(28.f, 22.f));
	if (UOverlaySlot* PanelSlot = Root->AddChildToOverlay(MenuPanel))
	{
		PanelSlot->SetHorizontalAlignment(HAlign_Center);
		PanelSlot->SetVerticalAlignment(VAlign_Center);
	}

	UVerticalBox* PanelContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("PanelContent"));
	MenuPanel->SetContent(PanelContent);

	TitleText = MakeText(FText::GetEmpty(), TitleFontSize, FLinearColor::White);
	if (UVerticalBoxSlot* TitleSlot = PanelContent->AddChildToVerticalBox(TitleText))
	{
		TitleSlot->SetHorizontalAlignment(HAlign_Center);
		TitleSlot->SetPadding(FMargin(0.f, 0.f, 0.f, 16.f));
	}

	DestinationGrid = WidgetTree->ConstructWidget<UUniformGridPanel>(UUniformGridPanel::StaticClass(), TEXT("DestinationGrid"));
	DestinationGrid->SetSlotPadding(FMargin(5.f));
	DestinationGrid->SetMinDesiredSlotWidth(MinimumButtonWidth);
	if (UVerticalBoxSlot* GridSlot = PanelContent->AddChildToVerticalBox(DestinationGrid))
	{
		GridSlot->SetHorizontalAlignment(HAlign_Center);
	}

	OpenHintText = MakeText(FText::GetEmpty(), HintFontSize, HintColor);
	if (UVerticalBoxSlot* OpenHintSlot = PanelContent->AddChildToVerticalBox(OpenHintText))
	{
		OpenHintSlot->SetHorizontalAlignment(HAlign_Center);
		OpenHintSlot->SetPadding(FMargin(0.f, 16.f, 0.f, 0.f));
	}

	RefreshHints();
	SetMenuOpen(false);
}

void UGPTeleportMenuWidget::SetUpMenu(const FText& NewTitle, const FKey& NewToggleKey, int32 NewColumns, bool bNewShowKeyHint)
{
	ToggleKey = NewToggleKey;
	Columns = FMath::Max(1, NewColumns);
	bShowKeyHint = bNewShowKeyHint;
	if (TitleText)
	{
		TitleText->SetText(NewTitle);
	}
	RefreshHints();
	SetMenuOpen(bMenuOpen);
}

void UGPTeleportMenuWidget::SetDestinations(const TArray<AGPTeleportPoint*>& Destinations)
{
	if (!DestinationGrid)
	{
		return;
	}

	DestinationGrid->ClearChildren();
	DestinationButtons.Reset();

	if (Destinations.IsEmpty())
	{
		DestinationGrid->AddChildToUniformGrid(MakeText(LOCTEXT("NoDestinations", "No Teleport Points in this level."), ButtonFontSize, HintColor));
		return;
	}

	for (int32 Index = 0; Index < Destinations.Num(); ++Index)
	{
		UGPTeleportMenuButton* Button = MakeDestinationButton(Destinations[Index]);
		DestinationButtons.Add(Button);
		if (UUniformGridSlot* ButtonSlot = DestinationGrid->AddChildToUniformGrid(Button, Index / Columns, Index % Columns))
		{
			ButtonSlot->SetHorizontalAlignment(HAlign_Fill);
			ButtonSlot->SetVerticalAlignment(VAlign_Fill);
		}
	}
}

void UGPTeleportMenuWidget::SetMenuOpen(bool bOpen)
{
	bMenuOpen = bOpen;
	// While open, the menu covers the whole screen: clicks outside the panel reach it instead of the game viewport,
	// which would take the keyboard focus and, ignoring input in the menu's input mode, swallow the menu key.
	SetVisibility(bOpen ? ESlateVisibility::Visible : ESlateVisibility::SelfHitTestInvisible);
	if (MenuPanel)
	{
		MenuPanel->SetVisibility(bOpen ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
	if (ClosedHintText)
	{
		ClosedHintText->SetVisibility(!bOpen && bShowKeyHint ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}

TSharedPtr<SWidget> UGPTeleportMenuWidget::GetFocusTarget()
{
	if (!DestinationButtons.IsEmpty() && DestinationButtons[0])
	{
		return DestinationButtons[0]->TakeWidget();
	}
	return TakeWidget();
}

FReply UGPTeleportMenuWidget::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// While the menu is open the game gets no input, so the menu key is caught here to close it again. The preview
	// pass reaches the menu before the focused button, which would otherwise use Tab to move the focus.
	if (bMenuOpen && InKeyEvent.GetKey() == ToggleKey && !InKeyEvent.IsRepeat())
	{
		OnCloseRequested.ExecuteIfBound();
		return FReply::Handled();
	}
	return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
}

FReply UGPTeleportMenuWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bMenuOpen)
	{
		return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
	}

	// Buttons handle their own clicks, so only clicks on the panel's background or outside it get here.
	if (!MenuPanel || !MenuPanel->GetCachedGeometry().IsUnderLocation(InMouseEvent.GetScreenSpacePosition()))
	{
		OnCloseRequested.ExecuteIfBound();
	}
	return FReply::Handled();
}

UTextBlock* UGPTeleportMenuWidget::MakeText(const FText& Text, int32 FontSize, const FLinearColor& Color) const
{
	UTextBlock* TextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	TextBlock->SetText(Text);
	TextBlock->SetColorAndOpacity(FSlateColor(Color));
	TextBlock->SetShadowOffset(FVector2D(1.0, 1.0));
	TextBlock->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.8f));
	TextBlock->SetJustification(ETextJustify::Center);

	FSlateFontInfo Font = TextBlock->GetFont();
	Font.Size = FontSize;
	TextBlock->SetFont(Font);
	return TextBlock;
}

UGPTeleportMenuButton* UGPTeleportMenuWidget::MakeDestinationButton(AGPTeleportPoint* Destination)
{
	UGPTeleportMenuButton* Button = WidgetTree->ConstructWidget<UGPTeleportMenuButton>(UGPTeleportMenuButton::StaticClass());

	FButtonStyle ButtonStyle;
	ButtonStyle.SetNormal(FSlateRoundedBoxBrush(ButtonColor, CornerRadius));
	ButtonStyle.SetHovered(FSlateRoundedBoxBrush(ButtonHoveredColor, CornerRadius));
	ButtonStyle.SetPressed(FSlateRoundedBoxBrush(ButtonPressedColor, CornerRadius));
	ButtonStyle.SetDisabled(FSlateRoundedBoxBrush(ButtonColor, CornerRadius));
	ButtonStyle.SetNormalPadding(FMargin(14.f, 10.f));
	ButtonStyle.SetPressedPadding(FMargin(14.f, 11.f, 14.f, 9.f));
	Button->SetStyle(ButtonStyle);

	if (UButtonSlot* LabelSlot = Cast<UButtonSlot>(Button->SetContent(MakeText(Destination->GetMenuName(), ButtonFontSize, FLinearColor::White))))
	{
		LabelSlot->SetHorizontalAlignment(HAlign_Center);
		LabelSlot->SetVerticalAlignment(VAlign_Center);
	}

	Button->SetDestination(Destination);
	Button->OnDestinationClicked.BindUObject(this, &UGPTeleportMenuWidget::HandleButtonClicked);
	return Button;
}

void UGPTeleportMenuWidget::HandleButtonClicked(AGPTeleportPoint* Destination)
{
	OnDestinationChosen.ExecuteIfBound(Destination);
}

void UGPTeleportMenuWidget::RefreshHints()
{
	const FText KeyName = ToggleKey.GetDisplayName();
	if (ClosedHintText)
	{
		ClosedHintText->SetText(FText::Format(LOCTEXT("ClosedHint", "{0}: teleport menu"), KeyName));
	}
	if (OpenHintText)
	{
		OpenHintText->SetText(FText::Format(LOCTEXT("OpenHint", "Click a place to go there.  {0}: close"), KeyName));
	}
}

#undef LOCTEXT_NAMESPACE
