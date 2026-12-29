// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GPTeleportPoint.generated.h"

class UArrowComponent;
class UCapsuleComponent;

/**
 * A place the Teleport Menu can send the player to. Put it on the ground where the player should appear, with its arrow
 * pointing the way the player should face. Every Teleport Point in the level gets a button in the Teleport Menu.
 */
UCLASS(meta = (DisplayName = "Teleport Point"))
class GRAVITYPROJECT_API AGPTeleportPoint : public AActor
{
	GENERATED_BODY()

public:

	AGPTeleportPoint();

	/**
	 * Moves a pawn here: standing on the ground at this point, facing along the arrow, with its movement stopped.
	 * @param Pawn The pawn to move. Nothing happens when it is empty.
	 * @return True if the pawn was moved.
	 */
	UFUNCTION(BlueprintCallable, Category = "Teleport")
	bool TeleportPawn(APawn* Pawn) const;

	/**
	 * The name shown on this point's button in the Teleport Menu.
	 * @return Display Name, or the actor's name when Display Name is empty.
	 */
	UFUNCTION(BlueprintPure, Category = "Teleport")
	FText GetMenuName() const;

	/**
	 * Where this point's button sits in the Teleport Menu.
	 * @return Menu Order: lower numbers come first.
	 */
	UFUNCTION(BlueprintPure, Category = "Teleport")
	int32 GetMenuOrder() const { return MenuOrder; }

protected:

	/** The name shown on this point's button in the Teleport Menu. Leave it empty to use the actor's name. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Teleport")
	FText DisplayName;

	/** Where this point's button sits in the Teleport Menu: lower numbers come first. Equal numbers are sorted by name. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Teleport")
	int32 MenuOrder = 0;

private:

	/** Space kept between the ground and the bottom of the pawn's capsule, in cm, so the pawn never starts inside the floor. */
	static constexpr float GroundClearance = 5.f;

	/** Size of the editor-only capsule that shows where the player appears, in cm (the template character's capsule). */
	static constexpr float PreviewRadius = 42.f;
	static constexpr float PreviewHalfHeight = 96.f;

	/** Editor-only outline of the player standing at this point. */
	UPROPERTY()
	TObjectPtr<UCapsuleComponent> PlayerPreview;

#if WITH_EDITORONLY_DATA
	/** Editor-only arrow showing the way the player faces after the teleport. */
	UPROPERTY()
	TObjectPtr<UArrowComponent> FacingArrow;
#endif
};
