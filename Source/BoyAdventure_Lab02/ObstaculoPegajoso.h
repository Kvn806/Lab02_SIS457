// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Obstaculo.h"
#include "ObstaculoPegajoso.generated.h"

UCLASS()
class BOYADVENTURE_LAB02_API AObstaculoPegajoso : public AObstaculo
{
	GENERATED_BODY()

public:
	AObstaculoPegajoso();

protected:
	virtual void Tick(float DeltaTime) override;

public:
	// Reescribir la función Activar
	virtual void Activar() override;

private:
	// Velocidad de persecución
	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float VelocidadPersecucion = 200.0f;

	// Radio de detección
	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float RadioDeteccion = 500.0f;
};
