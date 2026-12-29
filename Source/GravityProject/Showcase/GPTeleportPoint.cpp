// Fill out your copyright notice in the Description page of Project Settings.

#include "Showcase/GPTeleportPoint.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/CollisionProfile.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Movement/GFCharacterMovementComponent.h"

AGPTeleportPoint::AGPTeleportPoint()
{
	PrimaryActorTick.bCanEverTick = false;
	SetCanBeDamaged(false);

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	PlayerPreview = CreateDefaultSubobject<UCapsuleComponent>(TEXT("PlayerPreview"));
	PlayerPreview->SetupAttachment(RootComponent);
	PlayerPreview->InitCapsuleSize(PreviewRadius, PreviewHalfHeight);
	PlayerPreview->SetRelativeLocation(FVector(0.0, 0.0, PreviewHalfHeight + GroundClearance));
	PlayerPreview->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	PlayerPreview->SetGenerateOverlapEvents(false);
	PlayerPreview->SetCanEverAffectNavigation(false);
	PlayerPreview->ShapeColor = FColor(40, 200, 255);
	PlayerPreview->SetHiddenInGame(true);
	PlayerPreview->bIsEditorOnly = true;

#if WITH_EDITORONLY_DATA
	FacingArrow = CreateEditorOnlyDefaultSubobject<UArrowComponent>(TEXT("FacingArrow"));
	if (FacingArrow)
	{
		FacingArrow->SetupAttachment(RootComponent);
		FacingArrow->SetRelativeLocation(FVector(0.0, 0.0, PreviewHalfHeight + GroundClearance));
		FacingArrow->ArrowColor = FColor(40, 200, 255);
		FacingArrow->ArrowSize = 1.5f;
	}
#endif
}

bool AGPTeleportPoint::TeleportPawn(APawn* Pawn) const
{
	if (!Pawn)
	{
		return false;
	}

	// The pawn's center goes half its height above the ground along the point's up, so its feet land on the point.
	const FVector Up = GetActorUpVector();
	const FVector Destination = GetActorLocation() + Up * (Pawn->GetSimpleCollisionHalfHeight() + GroundClearance);
	const FRotator Facing = GetActorRotation();

	if (const ACharacter* Character = Cast<ACharacter>(Pawn))
	{
		if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
		{
			// Drop any fall or launch speed, and start with the point's own down: a pawn that was upside down on a planet
			// would otherwise keep that gravity for a frame. The gravity fields take over on the next movement update.
			Movement->StopMovementImmediately();
			Movement->SetGravityDirection(-Up);

			// Gravity kept from a field, such as a wall's, must not follow the pawn to the destination.
			if (UGFCharacterMovementComponent* GravityMovement = Cast<UGFCharacterMovementComponent>(Movement))
			{
				GravityMovement->ReleaseKeptGravity();
			}
		}
	}

	if (!Pawn->TeleportTo(Destination, Facing))
	{
		return false;
	}

	if (AController* Controller = Pawn->GetController())
	{
		Controller->SetControlRotation(Facing);
	}
	return true;
}

FText AGPTeleportPoint::GetMenuName() const
{
	if (!DisplayName.IsEmpty())
	{
		return DisplayName;
	}
#if WITH_EDITOR
	return FText::FromString(GetActorLabel());
#else
	return FText::FromString(GetName());
#endif
}
