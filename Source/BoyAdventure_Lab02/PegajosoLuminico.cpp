#include "PegajosoLuminico.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Materials/Material.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Components/TextRenderComponent.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"

APegajosoLuminico::APegajosoLuminico()
{
	PrimaryActorTick.bCanEverTick = true;

	// Cambiar mesh
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_QuadPyramid.Shape_QuadPyramid'"));
	if (MeshAsset.Succeeded())
	{
		MeshObstaculo->SetStaticMesh(MeshAsset.Object);
	}

	// Cambiar material
	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("Material'/Game/StarterContent/Materials/M_Wood_Oak.M_Wood_Oak'"));
	if (MaterialAsset.Succeeded())
	{
		MeshObstaculo->SetMaterial(0, MaterialAsset.Object);
	}

	// Escalar malla
	MeshObstaculo->SetWorldScale3D(FVector(1.5f));

	// Configurar texto encima
	if (!NombreTexto)
	{
		NombreTexto = CreateDefaultSubobject<UTextRenderComponent>(TEXT("NombreTexto"));
		NombreTexto->SetupAttachment(RootComponent);
	}
	NombreTexto->SetText(FText::FromString("Pegajoso Luminico"));
	NombreTexto->SetHorizontalAlignment(EHTA_Center);
	NombreTexto->SetWorldSize(40.0f);
	NombreTexto->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));

	// Cargar partícula de explosión
	static ConstructorHelpers::FObjectFinder<UParticleSystem> ParticleAsset(TEXT("ParticleSystem'/Game/StarterContent/Particles/P_Explosion.P_Explosion'"));
	if (ParticleAsset.Succeeded())
	{
		ExplosionFX = ParticleAsset.Object;
	}
}

void APegajosoLuminico::Activar()
{
	UE_LOG(LogTemp, Warning, TEXT("Pegajoso Luminico activado: explotará al tocar al jugador"));
}

void APegajosoLuminico::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Detectar jugador
	ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (!Player) return;

	FVector PosJugador = Player->GetActorLocation();
	FVector PosObstaculo = GetActorLocation();
	float Distancia = FVector::Dist(PosJugador, PosObstaculo);

	if (Distancia <= RadioColisionJugador)
	{
		// Spawnear partícula de explosión
		if (ExplosionFX)
		{
			UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ExplosionFX, GetActorLocation(), FRotator::ZeroRotator, true);
		}

		// Destruir el obstáculo después de explotar
		//Destroy();
	}
}
