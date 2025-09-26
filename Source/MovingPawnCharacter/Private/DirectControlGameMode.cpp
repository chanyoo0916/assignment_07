#include "DirectControlGameMode.h"
#include "DirectControlPawn.h"

ADirectControlGameMode::ADirectControlGameMode()
{
	DefaultPawnClass = ADirectControlPawn::StaticClass();
}