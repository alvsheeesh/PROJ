#include "Incidents/IncidentDirectorComponent.h"

#include "TAKT.h"

#include "Engine/World.h"
#include "Incidents/Incident.h"
#include "TimerManager.h"

UIncidentDirectorComponent::UIncidentDirectorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UIncidentDirectorComponent::BeginPlay()
{
	Super::BeginPlay();

	Line = Cast<ALineController>(GetOwner());
	if (!Line)
	{
		UE_LOG(LogTAKT, Warning, TEXT("%s: tiene que ir en un control de línea (está en %s)."),
			*GetName(), *GetNameSafe(GetOwner()));
		return;
	}

	Line->OnStateChanged.AddDynamic(this, &UIncidentDirectorComponent::HandleStateChanged);

	if (Incidents.IsEmpty())
	{
		UE_LOG(LogTAKT, Warning, TEXT("%s: no tiene ninguna incidencia en la lista."), *GetNameSafe(Line));
	}

	// El control pone su estado inicial en su BeginPlay, después que el de sus componentes,
	// y sin emitir OnStateChanged: se mira en el siguiente tick.
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UIncidentDirectorComponent::ScheduleIfRunning);
}

void UIncidentDirectorComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(IncidentTimer);
	}
	Super::EndPlay(EndPlayReason);
}

void UIncidentDirectorComponent::AddIncident(AIncident* Incident)
{
	if (Incident)
	{
		Incidents.AddUnique(Incident);
	}
}

float UIncidentDirectorComponent::GetTimeToIncident() const
{
	const UWorld* World = GetWorld();
	return World ? World->GetTimerManager().GetTimerRemaining(IncidentTimer) : -1.f;
}

AIncident* UIncidentDirectorComponent::TriggerIncident()
{
	TArray<AIncident*> Candidates;
	for (AIncident* Incident : Incidents)
	{
		if (Incident && Incident->CanStart())
		{
			Candidates.Add(Incident);
		}
	}
	if (Candidates.Num() > 1)
	{
		Candidates.Remove(LastIncident.Get());
	}
	if (Candidates.IsEmpty())
	{
		UE_LOG(LogTAKT, Log, TEXT("%s: ninguna incidencia puede empezar ahora."), *GetNameSafe(Line));
		return nullptr;
	}

	AIncident* Chosen = Candidates[FMath::RandRange(0, Candidates.Num() - 1)];
	if (!Chosen->StartIncident())
	{
		return nullptr;
	}
	LastIncident = Chosen;
	return Chosen;
}

void UIncidentDirectorComponent::HandleStateChanged(ELineState OldState, ELineState NewState)
{
	GetWorld()->GetTimerManager().ClearTimer(IncidentTimer);
	ScheduleIfRunning();
}

void UIncidentDirectorComponent::ScheduleIfRunning()
{
	if (!bIncidentsEnabled || !Line || !Line->IsRunning() || Incidents.IsEmpty())
	{
		return;
	}

	const float Delay = FMath::FRandRange(MinDelay, FMath::Max(MinDelay, MaxDelay));
	GetWorld()->GetTimerManager().SetTimer(IncidentTimer, this, &UIncidentDirectorComponent::FireIncident, Delay, false);
	UE_LOG(LogTAKT, Log, TEXT("%s: incidencia dentro de %.1f s."), *GetNameSafe(Line), Delay);
}

void UIncidentDirectorComponent::FireIncident()
{
	TriggerIncident();
}
