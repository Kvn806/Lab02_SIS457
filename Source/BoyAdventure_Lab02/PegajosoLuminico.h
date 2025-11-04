#pragma once

#include "CoreMinimal.h"
#include "ObstaculoPegajoso.h"
#include "Particles/ParticleSystem.h"
#include "PegajosoLuminico.generated.h"

UCLASS()
class BOYADVENTURE_LAB02_API APegajosoLuminico : public AObstaculoPegajoso
{
	GENERATED_BODY()

public:
	APegajosoLuminico();

protected:
	virtual void Tick(float DeltaTime) override;

public:
	// Reescribir Activar
	virtual void Activar() override;

private:
	// Distancia para detectar colisión con el jugador
	UPROPERTY(EditAnywhere, Category = "Interaccion")
	float RadioColisionJugador = 100.0f;

	// Material dinámico (opcional, si se quiere cambiar color)
	UPROPERTY()
	UMaterialInstanceDynamic* MaterialDinamico;

	// Partícula de explosión
	UPROPERTY()
	UParticleSystem* ExplosionFX;
};
