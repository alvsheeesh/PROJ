#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Line/LineController.h"
#include "IncidentDirectorComponent.generated.h"

class AIncident;

/**
 * Director de incidencias: provoca una incidencia al azar al cabo de un tiempo aleatorio
 * (ADR 0020). Generaliza «Averías aleatorias» (ADR 0017), que solo sabía provocar el atasco.
 *
 * Se añade al control de línea. Cada vez que la línea pasa a En marcha, elige una espera entre
 * MinDelay y MaxDelay segundos y, al acabar, empieza una de las Incidents que puedan empezar.
 * Si hay más de una, no repite la última. Si la línea deja de estar en marcha antes, cancela la
 * espera; al arreglarse la incidencia y arrancar la línea, programa la siguiente.
 *
 * Prueba sin gafas: `ke * TriggerIncident` provoca una ya.
 */
UCLASS(ClassGroup = (TAKT), meta = (BlueprintSpawnableComponent, DisplayName = "Director de incidencias"))
class TAKT_API UIncidentDirectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UIncidentDirectorComponent();

	/** Empieza ya una incidencia al azar. Devuelve la que ha empezado, o nada. */
	UFUNCTION(CallInEditor, BlueprintCallable, Category = "TAKT|Incidencias")
	AIncident* TriggerIncident();

	/** Segundos que faltan para la próxima incidencia, o -1 si no hay ninguna programada. */
	UFUNCTION(BlueprintPure, Category = "TAKT|Incidencias")
	float GetTimeToIncident() const;

	/** Añade una incidencia a la lista por código (los tests y quien cree incidencias al vuelo). */
	void AddIncident(AIncident* Incident);

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Incidencias entre las que elige. Se eligen en el nivel. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TAKT|Incidencias")
	TArray<TObjectPtr<AIncident>> Incidents;

	/** Si está desactivado, no provoca incidencias solo (TriggerIncident sigue funcionando). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TAKT|Incidencias")
	bool bIncidentsEnabled = true;

	/** Espera mínima, en segundos de línea en marcha, antes de la incidencia. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TAKT|Incidencias", meta = (ClampMin = "1.0", Units = "s"))
	float MinDelay = 20.f;

	/** Espera máxima. Si es menor que la mínima, se usa la mínima. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TAKT|Incidencias", meta = (ClampMin = "1.0", Units = "s"))
	float MaxDelay = 45.f;

private:
	UFUNCTION()
	void HandleStateChanged(ELineState OldState, ELineState NewState);

	/** Programa la próxima incidencia si la línea está en marcha. */
	void ScheduleIfRunning();

	void FireIncident();

	UPROPERTY(Transient)
	TObjectPtr<ALineController> Line;

	/** La última que empezó, para no repetirla si hay otras. */
	TWeakObjectPtr<AIncident> LastIncident;

	FTimerHandle IncidentTimer;
};
