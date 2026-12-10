// Tests del sistema de incidencias (ADR 0020). Se lanzan sin gafas:
//   UnrealEditor-Cmd TAKT.uproject -ExecCmds="Automation RunTests TAKT.Incidencias;Quit" -nullrhi -unattended
// o desde Tools > Session Frontend > Automation, filtrando por TAKT.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/WorldSettings.h"
#include "Incidents/Incident.h"
#include "Incidents/IncidentDirectorComponent.h"
#include "Line/Lever.h"
#include "Line/LineController.h"

namespace TAKTIncidentTests
{
	/** Un mundo de juego vacío que ya ha empezado: lo que se crea en él hace su BeginPlay. */
	struct FTestWorld
	{
		UWorld* World = nullptr;

		FTestWorld()
		{
			World = UWorld::CreateWorld(EWorldType::Game, false, TEXT("TAKT_TestIncidencias"));
			GEngine->CreateNewWorldContext(EWorldType::Game).SetCurrentWorld(World);
			World->InitializeActorsForPlay(FURL());
			World->BeginPlay();
			// Sin modo de juego nadie lanza el BeginPlay de los actores: se pide a mano.
			if (!World->GetBegunPlay())
			{
				World->GetWorldSettings()->NotifyBeginPlay();
			}
		}

		~FTestWorld()
		{
			GEngine->DestroyWorldContext(World);
			World->DestroyWorld(false);
		}

		/** Avanza el mundo (y sus temporizadores) los segundos pedidos, en pasos de 0,1 s. */
		void Advance(float Seconds)
		{
			for (float T = 0.f; T < Seconds; T += 0.1f)
			{
				++GFrameCounter; // Los temporizadores avanzan una vez por fotograma.
				World->Tick(LEVELTICK_All, 0.1f);
			}
		}

		/** Control de línea sin cintas, en marcha. */
		ALineController* SpawnLine(FAutomationTestBase& Test)
		{
			Test.AddExpectedMessagePlain(TEXT("no tiene ninguna cinta asignada"), ELogVerbosity::Warning);
			return World->SpawnActor<ALineController>();
		}

		/** Incidencia de la línea; si se da, se arregla accionando ese actor. */
		AIncident* SpawnIncident(ALineController* Line, AActor* ResolveBy = nullptr)
		{
			AIncident* Incident = World->SpawnActorDeferred<AIncident>(AIncident::StaticClass(), FTransform::Identity);
			Incident->SetLine(Line);
			Incident->SetResolveByActuating(ResolveBy);
			Incident->FinishSpawning(FTransform::Identity);
			return Incident;
		}
	};
}

using namespace TAKTIncidentTests;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTAKTIncidentStartResolve, "TAKT.Incidencias.EmpiezaYSeArregla",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTAKTIncidentStartResolve::RunTest(const FString& Parameters)
{
	FTestWorld W;
	ALineController* Line = W.SpawnLine(*this);
	AIncident* Incident = W.SpawnIncident(Line);

	TestTrue(TEXT("La línea empieza en marcha"), Line->IsRunning());
	TestTrue(TEXT("Empieza"), Incident->StartIncident());
	TestTrue(TEXT("Está en curso"), Incident->IsActive());
	TestEqual(TEXT("La línea queda averiada"), Line->GetState(), ELineState::Faulted);
	TestFalse(TEXT("No empieza dos veces"), Incident->StartIncident());

	TestTrue(TEXT("Se arregla"), Incident->ResolveIncident());
	TestFalse(TEXT("Ya no está en curso"), Incident->IsActive());
	TestTrue(TEXT("La línea vuelve a estar en marcha"), Line->IsRunning());
	TestFalse(TEXT("No se arregla dos veces"), Incident->ResolveIncident());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTAKTIncidentNeedsRunningLine, "TAKT.Incidencias.NoEmpiezaConLaLineaParada",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTAKTIncidentNeedsRunningLine::RunTest(const FString& Parameters)
{
	FTestWorld W;
	ALineController* Line = W.SpawnLine(*this);
	AIncident* Incident = W.SpawnIncident(Line);

	Line->Stop();
	TestFalse(TEXT("No puede empezar"), Incident->CanStart());
	TestFalse(TEXT("No empieza"), Incident->StartIncident());
	TestEqual(TEXT("La línea sigue parada, sin avería"), Line->GetState(), ELineState::Stopped);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTAKTIncidentLever, "TAKT.Incidencias.LaPalancaArreglaElAtasco",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTAKTIncidentLever::RunTest(const FString& Parameters)
{
	FTestWorld W;
	ALineController* Line = W.SpawnLine(*this);
	ALever* Lever = W.World->SpawnActor<ALever>();
	AIncident* Jam = W.SpawnIncident(Line, Lever);

	Lever->Actuate();
	TestTrue(TEXT("Accionarla sin incidencia no para la línea"), Line->IsRunning());

	W.Advance(1.f); // Pasa el tiempo de espera del «Accionable».
	TestTrue(TEXT("Empieza el atasco"), Jam->StartIncident());
	Lever->Actuate();
	TestFalse(TEXT("La palanca arregla el atasco"), Jam->IsActive());
	TestTrue(TEXT("La línea vuelve a estar en marcha"), Line->IsRunning());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTAKTIncidentDirector, "TAKT.Incidencias.ElDirectorLasProvoca",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTAKTIncidentDirector::RunTest(const FString& Parameters)
{
	FTestWorld W;
	ALineController* Line = W.SpawnLine(*this);
	AIncident* First = W.SpawnIncident(Line);
	AIncident* Second = W.SpawnIncident(Line);

	UIncidentDirectorComponent* Director = NewObject<UIncidentDirectorComponent>(Line);
	Director->AddIncident(First);
	Director->AddIncident(Second);
	Director->RegisterComponent();

	// A mano: empieza una y la línea se para.
	AIncident* Started = Director->TriggerIncident();
	if (!TestNotNull(TEXT("Provoca una incidencia"), Started))
	{
		return false;
	}
	TestEqual(TEXT("La línea queda averiada"), Line->GetState(), ELineState::Faulted);
	TestNull(TEXT("Con la línea averiada no provoca otra"), Director->TriggerIncident());

	// Sola: al arreglarla programa la siguiente, que no repite la última.
	Started->ResolveIncident();
	W.Advance(0.2f);
	TestTrue(TEXT("Hay una incidencia programada"), Director->GetTimeToIncident() > 0.f);
	W.Advance(46.f); // MaxDelay por defecto: 45 s.
	TestEqual(TEXT("La línea se ha vuelto a averiar sola"), Line->GetState(), ELineState::Faulted);
	AIncident* Other = Started == First ? Second : First;
	TestTrue(TEXT("La segunda vez es la otra incidencia"), Other->IsActive());
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
