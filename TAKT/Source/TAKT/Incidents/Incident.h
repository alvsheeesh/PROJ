#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Incident.generated.h"

class AIncident;
class ALineController;
class UActuatableComponent;
class UHandComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnIncidentChanged, AIncident*, Incident);

/**
 * Incidencia que para una línea hasta que el jugador la arregla (ADR 0020).
 *
 * Es la base de todas las incidencias: al empezar (StartIncident) avería la línea con
 * TriggerFault; al resolverse (ResolveIncident) la repara con Repair y, si bStartLineOnResolve,
 * la vuelve a arrancar con Start. Cada incidencia concreta (el atasco, el NPC con bate, la
 * diana...) es un Blueprint hijo que decide cómo aparece (evento «Al empezar») y cuándo se ha
 * arreglado (llamando a ResolveIncident).
 *
 * Para las que se arreglan accionando algo (la palanca del atasco) no hace falta lógica en el
 * Blueprint: basta con elegir ese actor en ResolveByActuating.
 *
 * Prueba sin gafas: `ke * TriggerIncident` (director) o `ke * StartIncident`, y después
 * `ke * ResolveIncident` o `ke * Actuate` sobre la palanca.
 */
UCLASS(Blueprintable, ClassGroup = (TAKT), meta = (DisplayName = "Incidencia"))
class TAKT_API AIncident : public AActor
{
	GENERATED_BODY()

public:
	AIncident();

	/** Se emite cuando la incidencia empieza y la línea se para. */
	UPROPERTY(BlueprintAssignable, Category = "TAKT|Incidencia")
	FOnIncidentChanged OnIncidentStarted;

	/** Se emite cuando la incidencia se arregla y la línea se repara. */
	UPROPERTY(BlueprintAssignable, Category = "TAKT|Incidencia")
	FOnIncidentChanged OnIncidentResolved;

	/** Empieza la incidencia si su línea está en marcha. Devuelve si ha empezado. */
	UFUNCTION(CallInEditor, BlueprintCallable, Category = "TAKT|Incidencia")
	bool StartIncident();

	/** Da la incidencia por arreglada y repara la línea. Devuelve si estaba en curso. */
	UFUNCTION(CallInEditor, BlueprintCallable, Category = "TAKT|Incidencia")
	bool ResolveIncident();

	/** Si la incidencia está en curso (ha empezado y no se ha arreglado). */
	UFUNCTION(BlueprintPure, Category = "TAKT|Incidencia")
	bool IsActive() const { return bActive; }

	/** Si ahora mismo podría empezar: no está en curso y su línea está en marcha. */
	UFUNCTION(BlueprintPure, Category = "TAKT|Incidencia")
	bool CanStart() const;

	UFUNCTION(BlueprintPure, Category = "TAKT|Incidencia")
	ALineController* GetLine() const { return Line; }

	/** Elige la línea por código (tests, incidencias creadas al vuelo). Antes de BeginPlay. */
	void SetLine(ALineController* InLine) { Line = InLine; }

	/** Elige por código el actor que la arregla al accionarlo. Antes de BeginPlay. */
	void SetResolveByActuating(AActor* InActor) { ResolveByActuating = InActor; }

	UFUNCTION(BlueprintPure, Category = "TAKT|Incidencia")
	const FText& GetDisplayName() const { return DisplayName; }

protected:
	virtual void BeginPlay() override;

	/** Lo que hace la incidencia al aparecer (enseñar el NPC, encender la diana...). */
	UFUNCTION(BlueprintImplementableEvent, Category = "TAKT|Incidencia", meta = (DisplayName = "Al empezar"))
	void ReceiveIncidentStarted();

	/** Lo que hace la incidencia al arreglarse (esconder el NPC, apagar la diana...). */
	UFUNCTION(BlueprintImplementableEvent, Category = "TAKT|Incidencia", meta = (DisplayName = "Al resolverse"))
	void ReceiveIncidentResolved();

	/** Nombre que se enseña al jugador (pantalla del turno, resultados). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TAKT|Incidencia")
	FText DisplayName;

	/** Línea que para. Se elige en el nivel. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "TAKT|Incidencia")
	TObjectPtr<ALineController> Line;

	/** Si después de arreglarla la línea vuelve a arrancar sola. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TAKT|Incidencia")
	bool bStartLineOnResolve = true;

	/**
	 * Actor con un «Accionable» que arregla la incidencia al accionarlo (la palanca del atasco).
	 * Vacío si la incidencia decide en su Blueprint cuándo se ha arreglado.
	 */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "TAKT|Incidencia")
	TObjectPtr<AActor> ResolveByActuating;

private:
	UFUNCTION()
	void HandleActuated(UHandComponent* Hand);

	bool bActive = false;
};
