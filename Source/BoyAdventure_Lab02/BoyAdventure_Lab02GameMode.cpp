#include "BoyAdventure_Lab02GameMode.h"
#include "BoyAdventure_Lab02Character.h"
#include "UObject/ConstructorHelpers.h"
#include "Obstaculo.h"
#include "ObstaculoPegajoso.h"
#include "PegajosoLuminico.h"
#include "Engine/World.h"

ABoyAdventure_Lab02GameMode::ABoyAdventure_Lab02GameMode()
{
	// Set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPersonCPP/Blueprints/ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

void ABoyAdventure_Lab02GameMode::BeginPlay()
{
	Super::BeginPlay();

	// --- Spawnear obstáculo base ---
	FVector SpawnLocationBase(-600.0f, 0.0f, 200.0f);
	FRotator SpawnRotationBase(0.0f, 0.0f, 0.0f);

	AObstaculo* NuevoObstaculo = GetWorld()->SpawnActor<AObstaculo>(AObstaculo::StaticClass(), SpawnLocationBase, SpawnRotationBase);
	if (NuevoObstaculo)
	{
		NuevoObstaculo->Activar();
	}

	// --- Spawnear obstáculo pegajoso ---
	FVector SpawnLocationPegajoso(-600.0f, 400.0f, 200.0f);
	FRotator SpawnRotationPegajoso(0.0f, 0.0f, 0.0f);

	AObstaculoPegajoso* NuevoPegajoso = GetWorld()->SpawnActor<AObstaculoPegajoso>(AObstaculoPegajoso::StaticClass(), SpawnLocationPegajoso, SpawnRotationPegajoso);
	if (NuevoPegajoso)
	{
		NuevoPegajoso->Activar();
	}

	// --- Spawnear obstáculo pegajoso luminico ---
	FVector SpawnLocationLuminico(-600.0f, 700.0f, 200.0f);
	FRotator SpawnRotationLuminico(0.0f, 0.0f, 0.0f);

	APegajosoLuminico* NuevoLuminico = GetWorld()->SpawnActor<APegajosoLuminico>(APegajosoLuminico::StaticClass(), SpawnLocationLuminico, SpawnRotationLuminico);
	if (NuevoLuminico)
	{
		NuevoLuminico->Activar();
	}
}
