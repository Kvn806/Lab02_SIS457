#include "ObstaculoPegajoso.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Materials/Material.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Components/TextRenderComponent.h"

AObstaculoPegajoso::AObstaculoPegajoso()
{
	PrimaryActorTick.bCanEverTick = true;

	// Cambiar el mesh
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/ThirdPerson/Meshes/Ramp_StaticMesh.Ramp_StaticMesh'"));
	if (MeshAsset.Succeeded())
	{
		MeshObstaculo->SetStaticMesh(MeshAsset.Object);
	}

	// Cambiar el material
	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("Material'/Game/StarterContent/Materials/M_Ground_Moss.M_Ground_Moss'"));
	if (MaterialAsset.Succeeded())
	{
		MeshObstaculo->SetMaterial(0, MaterialAsset.Object);
	}

	// Escalar la malla para que sea más pequeña
	MeshObstaculo->SetWorldScale3D(FVector(0.5f));

	// Crear y configurar el texto encima (si no existe del padre)
	if (!NombreTexto)
	{
		NombreTexto = CreateDefaultSubobject<UTextRenderComponent>(TEXT("NombreTexto"));
		NombreTexto->SetupAttachment(RootComponent);
	}

	NombreTexto->SetText(FText::FromString("Obstaculo Pegajoso"));
	NombreTexto->SetHorizontalAlignment(EHTA_Center);
	NombreTexto->SetWorldSize(160.0f);
	NombreTexto->SetRelativeLocation(FVector(0.0f, 0.0f, 400.0f));
}

void AObstaculoPegajoso::Activar()
{
	UE_LOG(LogTemp, Warning, TEXT("Obstáculo Pegajoso activado: perseguirá al jugador si está cerca"));
}

void AObstaculoPegajoso::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Obtener referencia al jugador
	ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (!Player) return;

	// Distancia al jugador
	FVector PosicionJugador = Player->GetActorLocation();
	FVector PosicionObstaculo = GetActorLocation();
	float Distancia = FVector::Dist(PosicionJugador, PosicionObstaculo);

	// Si el jugador está dentro del rango de detección
	if (Distancia <= RadioDeteccion)
	{
		// Mover hacia el jugador
		FVector Direccion = (PosicionJugador - PosicionObstaculo).GetSafeNormal();
		FVector NuevaPosicion = PosicionObstaculo + Direccion * VelocidadPersecucion * DeltaTime;
		SetActorLocation(NuevaPosicion);
	}
}
