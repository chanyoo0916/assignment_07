// Copyright Epic Games, Inc. All Rights Reserved.

#include "MovingPawnCharacterGameMode.h"
#include "MovingPawnCharacterCharacter.h"
#include "UObject/ConstructorHelpers.h"

AMovingPawnCharacterGameMode::AMovingPawnCharacterGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
