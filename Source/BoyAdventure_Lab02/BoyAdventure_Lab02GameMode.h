// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BoyAdventure_Lab02GameMode.generated.h"

UCLASS(minimalapi)
class ABoyAdventure_Lab02GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABoyAdventure_Lab02GameMode();

protected:
	// ?? Necesario para poder implementarlo en el .cpp
	virtual void BeginPlay() override;
};


