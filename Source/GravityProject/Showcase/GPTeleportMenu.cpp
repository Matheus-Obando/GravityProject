// Fill out your copyright notice in the Description page of Project Settings.

#include "Showcase/GPTeleportMenu.h"
#include "Showcase/GPTeleportMenuWidget.h"
#include "Showcase/GPTeleportPoint.h"
#include "Components/BillboardComponent.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

AGPTeleportMenu::AGPTeleportMenu()
{
	PrimaryActorTick.bCanEverTick = false;
	SetCanBeDamaged(false);

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

#if WITH_EDITORONLY_DATA
	// An icon, so the actor can be found and selected in the level.
	if (UBillboardComponent* EditorIcon = CreateEditorOnlyDefaultSubobject<UBillboardComponent>(TEXT("EditorIcon")))
	{
		EditorIcon->SetupAttachment(RootComponent);
	}
#endif

	Title = NSLOCTEXT("GPTeleportMenu", "DefaultTitle", "Teleport");
}

void AGPTeleportMenu::BeginPlay()
{
	Super::BeginPlay();
	SetUpMenu();
}

void AGPTeleportMenu::SetUpMenu()
{
	UWorld* World = GetWorld();
	APlayerController* PlayerController = World ? World->GetFirstPlayerController() : nullptr;
	if (!PlayerController)
	{
		// The local player may join after the level starts playing: try again on the next frame.
		GetWorldTimerManager().SetTimerForNextTick(this, &AGPTeleportMenu::SetUpMenu);
		return;
	}
	if (!PlayerController->IsLocalController())
	{
		return;
	}

	MenuPlayer = PlayerController;

	// Toggle Key goes through this actor's own input component, so the project's input mappings need no change.
	EnableInput(MenuPlayer);
	if (InputComponent)
	{
		InputComponent->BindKey(ToggleKey, IE_Pressed, this, &AGPTeleportMenu::ToggleMenu);
	}

	MenuWidget = CreateWidget<UGPTeleportMenuWidget>(MenuPlayer, UGPTeleportMenuWidget::StaticClass());
	if (!MenuWidget)
	{
		return;
	}
	MenuWidget->SetUpMenu(Title, ToggleKey, Columns, bShowKeyHint);
	MenuWidget->OnDestinationChosen.BindUObject(this, &AGPTeleportMenu::HandleDestinationChosen);
	MenuWidget->OnCloseRequested.BindUObject(this, &AGPTeleportMenu::CloseMenu);
	MenuWidget->AddToViewport(MenuZOrder);
}

void AGPTeleportMenu::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	CloseMenu();
	if (MenuWidget)
	{
		MenuWidget->RemoveFromParent();
		MenuWidget = nullptr;
	}
	if (IsValid(MenuPlayer))
	{
		DisableInput(MenuPlayer);
	}
	MenuPlayer = nullptr;
	Super::EndPlay(EndPlayReason);
}

void AGPTeleportMenu::OpenMenu()
{
	if (bMenuOpen || !MenuWidget || !MenuPlayer)
	{
		return;
	}

	// The list is gathered every time the menu opens, so points added or streamed in later are included.
	MenuWidget->SetDestinations(FindTeleportPoints());
	MenuWidget->SetMenuOpen(true);
	bMenuOpen = true;

	// Keys held when the menu opens would otherwise stay pressed for the game until they are pressed again.
	MenuPlayer->FlushPressedKeys();

	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(MenuWidget->GetFocusTarget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	MenuPlayer->SetInputMode(InputMode);
	MenuPlayer->SetShowMouseCursor(true);
}

void AGPTeleportMenu::CloseMenu()
{
	if (!bMenuOpen)
	{
		return;
	}

	bMenuOpen = false;
	if (MenuWidget)
	{
		MenuWidget->SetMenuOpen(false);
	}
	if (IsValid(MenuPlayer))
	{
		MenuPlayer->SetInputMode(FInputModeGameOnly());
		MenuPlayer->SetShowMouseCursor(false);
	}
}

void AGPTeleportMenu::ToggleMenu()
{
	if (bMenuOpen)
	{
		CloseMenu();
	}
	else
	{
		OpenMenu();
	}
}

TArray<AGPTeleportPoint*> AGPTeleportMenu::FindTeleportPoints() const
{
	TArray<AGPTeleportPoint*> TeleportPoints;
	for (TActorIterator<AGPTeleportPoint> Iterator(GetWorld()); Iterator; ++Iterator)
	{
		TeleportPoints.Add(*Iterator);
	}

	TeleportPoints.Sort([](const AGPTeleportPoint& First, const AGPTeleportPoint& Second)
	{
		if (First.GetMenuOrder() != Second.GetMenuOrder())
		{
			return First.GetMenuOrder() < Second.GetMenuOrder();
		}
		return First.GetMenuName().CompareTo(Second.GetMenuName()) < 0;
	});
	return TeleportPoints;
}

void AGPTeleportMenu::HandleDestinationChosen(AGPTeleportPoint* Destination)
{
	CloseMenu();
	if (Destination && MenuPlayer)
	{
		Destination->TeleportPawn(MenuPlayer->GetPawn());
	}
}
