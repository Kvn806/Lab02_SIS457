// Obstaculo.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Obstaculo.generated.h"

UCLASS()
class BOYADVENTURE_LAB02_API AObstaculo : public AActor
{
	GENERATED_BODY()

public:
	AObstaculo();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// Método polimórfico
	UFUNCTION(BlueprintCallable, Category = "Obstaculo")
	virtual void Activar();

protected:
	// Malla del obstáculo
	UPROPERTY(VisibleAnywhere, Category = "Obstaculo")
	UStaticMeshComponent* MeshObstaculo;

	// Texto sobre el obstáculo
	UPROPERTY(VisibleAnywhere, Category = "Obstaculo")
	class UTextRenderComponent* NombreTexto;

	// Material dinámico
	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;

	// Movimiento en eje Y
	FVector PosicionInicial;
	float RangoMovimiento;
	float VelocidadMovimiento;
};
