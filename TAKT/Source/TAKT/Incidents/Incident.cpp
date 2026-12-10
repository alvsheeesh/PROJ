#include "Incidents/Incident.h"

#include "TAKT.h"

#include "Engine/Engine.h"
#include "Interaction/ActuatableComponent.h"
#include "Line/LineController.h"

AIncident::AIncident()
{
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AIncident::BeginPlay()
{
	Super::BeginPlay();

	if (!Line)
	{
		UE_LOG(LogTAKT, Warning, TEXT("%s: no tiene ninguna línea asignada."), *GetName());
	}

	if (ResolveByActuating)
	{
		if (UActuatableComponent* Actuatable = ResolveByActuating->FindComponentByClass<UActuatableComponent>())
		{
			Actuatable->OnActuated.AddDynamic(this, &AIncident::HandleActuated);
		}
		else
		{
			UE_LOG(LogTAKT, Warning, TEXT("%s: %s no tiene ningún «Accionable»; no podrá arreglarla."),
				*GetName(), *ResolveByActuating->GetName());
		}
	}
}

bool AIncident::CanStart() const
{
	return !bActive && Line && Line->IsRunning();
}

bool AIncident::StartIncident()
{
	if (!CanStart() || !Line->TriggerFault())
	{
		UE_LOG(LogTAKT, Log, TEXT("%s: no puede empezar (en curso: %s, línea en marcha: %s)."), *GetName(),
			bActive ? TEXT("sí") : TEXT("no"), Line && Line->IsRunning() ? TEXT("sí") : TEXT("no"));
		return false;
	}

	bActive = true;
	UE_LOG(LogTAKT, Log, TEXT("%s: empieza y para %s."), *GetName(), *Line->GetName());
	ReceiveIncidentStarted();
	OnIncidentStarted.Broadcast(this);
	return true;
}

bool AIncident::ResolveIncident()
{
	if (!bActive)
	{
		return false;
	}

	bActive = false;
	UE_LOG(LogTAKT, Log, TEXT("%s: arreglada."), *GetName());
	if (Line)
	{
		Line->Repair();
		if (bStartLineOnResolve)
		{
			Line->Start();
		}
	}
	ReceiveIncidentResolved();
	OnIncidentResolved.Broadcast(this);
	return true;
}

void AIncident::HandleActuated(UHandComponent* Hand)
{
	if (!ResolveIncident())
	{
		UE_LOG(LogTAKT, Log, TEXT("%s: han accionado %s, pero no está en curso."), *GetName(),
			*GetNameSafe(ResolveByActuating));
	}
}
