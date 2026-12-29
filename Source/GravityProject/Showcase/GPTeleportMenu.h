// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "GPTeleportMenu.generated.h"

class AGPTeleportPoint;
class APlayerController;
class UGPTeleportMenuWidget;

/**
 * An on-screen menu that teleports the player to any Teleport Point in the level, to cross large test levels quickly.
 * Place one in the level. During play, press Toggle Key to open it, then click a place (or pick it with the arrow keys
 * and Enter). Press Toggle Key again or click outside the panel to close it. It lists every Teleport Point in the
 * level, in their Menu Order.
 */
UCLASS(meta = (DisplayName = "Teleport Menu"))
class GRAVITYPROJECT_API AGPTeleportMenu : public AActor
{
	GENERATED_BODY()

public:

	AGPTeleportMenu();

	/** Opens the menu with every Teleport Point in the level. While it is open, the mouse is free and the player does not move. */
	UFUNCTION(BlueprintCallable, Category = "Teleport Menu")
	void OpenMenu();

	/** Closes the menu and gives the controls back to the player. */
	UFUNCTION(BlueprintCallable, Category = "Teleport Menu")
	void CloseMenu();

	/** Opens the menu when it is closed, and closes it when it is open. */
	UFUNCTION(BlueprintCallable, Category = "Teleport Menu")
	void ToggleMenu();

	/**
	 * Whether the menu is on screen.
	 * @return True while the menu is open.
	 */
	UFUNCTION(BlueprintPure, Category = "Teleport Menu")
	bool IsMenuOpen() const { return bMenuOpen; }

protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** The key that opens and closes the menu during play. */
	UPROPERTY(EditAnywhere, Category = "Teleport Menu")
	FKey ToggleKey = EKeys::Tab;

	/** The heading shown at the top of the menu. */
	UPROPERTY(EditAnywhere, Category = "Teleport Menu")
	FText Title;

	/** How many buttons sit side by side in the menu. Fewer columns make a taller menu. */
	UPROPERTY(EditAnywhere, Category = "Teleport Menu", meta = (ClampMin = "1", ClampMax = "6", UIMin = "1", UIMax = "6"))
	int32 Columns = 3;

	/** Shows a small reminder of Toggle Key in the bottom left corner of the screen while the menu is closed. */
	UPROPERTY(EditAnywhere, Category = "Teleport Menu")
	bool bShowKeyHint = true;

private:

	/** Order of the menu among other widgets on screen: above the game's own HUD widgets. */
	static constexpr int32 MenuZOrder = 50;

	/** Creates the widget and binds Toggle Key once the local player controller exists. */
	void SetUpMenu();

	/** Every Teleport Point in the level, sorted by Menu Order and then by name. */
	TArray<AGPTeleportPoint*> FindTeleportPoints() const;

	void HandleDestinationChosen(AGPTeleportPoint* Destination);

	/** The menu on screen. */
	UPROPERTY(Transient)
	TObjectPtr<UGPTeleportMenuWidget> MenuWidget;

	/** The local player the menu belongs to. */
	UPROPERTY(Transient)
	TObjectPtr<APlayerController> MenuPlayer;

	bool bMenuOpen = false;
};
