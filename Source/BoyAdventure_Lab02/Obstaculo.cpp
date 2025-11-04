#include "Obstaculo.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Materials/Material.h"
#include "Components/TextRenderComponent.h"

// Sets default values
AObstaculo::AObstaculo()
{
	PrimaryActorTick.bCanEverTick = true;

	// Crear y asignar la malla
	MeshObstaculo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshObstaculo"));
	RootComponent = MeshObstaculo;

	// Asignar StaticMesh (Esfera del StarterContent)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Sphere.Shape_Sphere'"));
	if (MeshAsset.Succeeded())
	{
		MeshObstaculo->SetStaticMesh(MeshAsset.Object);
	}

	// Asignar Material
	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("Material'/Game/StarterContent/Materials/M_CobbleStone_Smooth.M_CobbleStone_Smooth'"));
	if (MaterialAsset.Succeeded())
	{
		MeshObstaculo->SetMaterial(0, MaterialAsset.Object);
	}

	// Crear el componente de texto
	NombreTexto = CreateDefaultSubobject<UTextRenderComponent>(TEXT("NombreTexto"));
	NombreTexto->SetupAttachment(RootComponent);

	// Configuración del texto
	NombreTexto->SetText(FText::FromString("Obstaculo"));
	NombreTexto->SetHorizontalAlignment(EHTA_Center);
	NombreTexto->SetWorldSize(50.0f);
	NombreTexto->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f)); // encima de la esfera

	// Valores de movimiento
	RangoMovimiento = 100.0f;
	VelocidadMovimiento = 2.0f;
}

void AObstaculo::BeginPlay()
{
	Super::BeginPlay();
	PosicionInicial = GetActorLocation();
}

void AObstaculo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Movimiento oscilatorio en eje Y
	FVector Posicion = GetActorLocation();
	float Desplazamiento = FMath::Sin(GetWorld()->TimeSeconds * VelocidadMovimiento) * RangoMovimiento;
	Posicion.Y = PosicionInicial.Y + Desplazamiento;
	SetActorLocation(Posicion);
}

void AObstaculo::Activar()
{
	UE_LOG(LogTemp, Warning, TEXT("Obstáculo activado: movimiento en eje Y"));
}
