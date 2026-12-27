// HelmDiveStationTests — automation tests for the M1-04 operable helm and dive
// stations: orders given to AHelmStation / ADiveStation reach the boat
// (ASubmarinePawn / ANautilusPawn) and the boat's actor transform moves.
//
// Runs fully headless: spawns a boat, helm and dive station in a transient
// world (no map needed), drives the dive model through the stations with a
// flat sea and checks the boat state and the actor location.
//
// Verified on UE 5.9.0 (Linux), 2026-12-24.
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Components/SceneComponent.h"
#include "Submarine/SubmarinePawn.h"
#include "Submarine/NautilusPawn.h"
#include "Stations/HelmStation.h"
#include "Stations/DiveStation.h"

namespace
{
	// Small transient world helper: creates UWorld objects via the engine
	// (no editor map required) and tears them down at scope exit.
	struct FHeadlessTestWorld
	{
		UWorld* World = nullptr;

		FHeadlessTestWorld()
		{
			if (!GEngine)
			{
				return;
			}
			UWorld* NewWorld = UWorld::CreateWorld(EWorldType::Game, false, FName(TEXT("ColdWarStationTestWorld")));
			if (NewWorld)
			{
				World = NewWorld;
			}
		}

		~FHeadlessTestWorld()
		{
			if (World)
			{
				World->DestroyWorld(false);
				World = nullptr;
			}
		}
	};

	template <typename T>
	T* Spawn(UWorld* World, const FVector& Location)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		return World->SpawnActor<T>(T::StaticClass(), Location, FRotator::ZeroRotator, Params);
	}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHelmDiveStationOrdersTest,
	"ColdWarSubSim.Boat.StationOrders",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::CommandletContext | EAutomationTestFlags::EngineFilter)

bool FHelmDiveStationOrdersTest::RunTest(const FString& Parameters)
{
	FHeadlessTestWorld Test;
	if (!Test.World)
	{
		AddError(TEXT("Could not create a transient test world"));
		return false;
	}
	UWorld* World = Test.World;
	// Actors don't tick (and are not considered 'begun play') until the
	// world's BeginPlay runs; a transient world needs this to behave like a
	// real play world.
	World->InitializeActorsForPlay(FURL());
	World->BeginPlay();
	// Anchor the boat at its spawn location: without the physics scene the
	// spawn location is the actor's, and TickDiveModel moves it from the
	// dynamics state, which we seed from the spawn point.
	ANautilusPawn* Boat = Spawn<ANautilusPawn>(World, FVector(0.0, 0.0, 0.0));
	if (Boat)
	{
		// In a transient world the actor's root is null until one is set; a
		// real map boat has a root component, so give the test boat one too
		// (the move then goes through SetActorTransform like in game).
		USceneComponent* Root = NewObject<USceneComponent>(Boat, TEXT("Root"));
		Boat->SetRootComponent(Root);
		Root->RegisterComponent();
	}
	AHelmStation* Helm = Spawn<AHelmStation>(World, FVector(800.0, 0.0, 0.0));
	ADiveStation* Dive = Spawn<ADiveStation>(World, FVector(900.0, 0.0, 0.0));
	if (!Boat || !Helm || !Dive)
	{
		AddError(TEXT("Spawn failed (boat/helm/dive)"));
		return false;
	}
	TestTrue(TEXT("nuclear boat cannot snorkel"), !Boat->CanSnorkel());
	TestEqual(TEXT("Nautilus has six bow tubes"), Boat->TorpedoTubesBow, 6);

	// Boats find the stations' controlled boat; the stations forward orders.
	TestTrue(TEXT("helm finds the boat"), Helm->GetControlledBoat() == static_cast<ASubmarinePawn*>(Boat));
	TestTrue(TEXT("dive station finds the boat"), Dive->GetControlledBoat() == static_cast<ASubmarinePawn*>(Boat));

	Helm->SetSpeed(10.0f);
	Helm->SetRudder(20.0f);
	TestEqual(TEXT("boat received speed order"), Boat->OrderedSpeedKnots, 10.0f, 0.01f);
	TestEqual(TEXT("boat received rudder order"), Boat->RudderAngleDeg, 20.0f, 0.01f);
	TestEqual(TEXT("helm clamps rudder to +-35"), (Helm->SetRudder(80.0f), Boat->RudderAngleDeg), 35.0f, 0.01f);
	Helm->SetRudder(0.0f);

	// Tick the model directly (flat sea, 30 m deep) as the pawn's Tick does.
	const FVector StartLoc = Boat->GetActorLocation();
	const float Dt = 1.0f / 30.0f;
	for (int32 i = 0; i < 30 * 10; ++i)
	{
		Boat->TickDiveModel(Dt, 0.0f, 30.0f);
	}
	AddInfo(FString::Printf(TEXT("after 10 s @10 kn: speed=%.2f kn pos=(%.0f, %.0f) depth=%.2f m onSurface=%d"),
		Boat->SpeedKnots, Boat->GetActorLocation().X, Boat->GetActorLocation().Y, Boat->DepthMeters, Boat->bOnSurface ? 1 : 0));
	TestTrue(TEXT("boat accelerated toward 10 kn"), Boat->SpeedKnots > 8.0f && Boat->SpeedKnots <= 10.05f);
	TestTrue(TEXT("boat moved forward"), Boat->GetActorLocation().X > StartLoc.X + 1000.0);
	TestTrue(TEXT("boat stayed surfaced"), Boat->bOnSurface);

	// Dive station: periscope depth.
	Dive->OrderPeriscopeDepth();
	TestEqual(TEXT("boat ordered periscope depth"), Boat->OrderedDepthMeters, Boat->GetDynamicsTuning().PeriscopeDepthMeters, 0.01f);
	for (int32 i = 0; i < 30 * 90; ++i)
	{
		Boat->TickDiveModel(Dt, 0.0f, 30.0f);
	}
	AddInfo(FString::Printf(TEXT("periscope: depth=%.2f m target=%.1f z=%.1f onSurface=%d"),
		Boat->DepthMeters, Boat->OrderedDepthMeters, Boat->GetActorLocation().Z, Boat->bOnSurface ? 1 : 0));
	TestTrue(TEXT("boat at periscope depth"), FMath::Abs(Boat->DepthMeters - Boat->OrderedDepthMeters) <= 0.6f);
	TestFalse(TEXT("boat no longer on the surface"), Boat->bOnSurface);
	TestTrue(TEXT("actor moved down"), Boat->GetActorLocation().Z < -1000.0);

	// Dive station: arbitrary depth, then surface.
	Dive->OrderDepth(25.0f);
	for (int32 i = 0; i < 30 * 120; ++i)
	{
		Boat->TickDiveModel(Dt, 0.0f, 30.0f);
	}
	AddInfo(FString::Printf(TEXT("25 m: depth=%.2f m"), Boat->DepthMeters));
	TestTrue(TEXT("boat at 25 m"), FMath::Abs(Boat->DepthMeters - 25.0f) <= 0.6f);

	Dive->OrderSurfaced();
	for (int32 i = 0; i < 30 * 180; ++i)
	{
		Boat->TickDiveModel(Dt, 0.0f, 30.0f);
	}
	AddInfo(FString::Printf(TEXT("surfaced: depth=%.2f m onSurface=%d z=%.1f"), Boat->DepthMeters, Boat->bOnSurface ? 1 : 0, Boat->GetActorLocation().Z));
	TestTrue(TEXT("boat back on the surface"), Boat->bOnSurface);
	TestEqual(TEXT("depth 0 on the surface"), Boat->DepthMeters, 0.0f, 0.01f);

	// Helm: course order turns the boat toward 90 deg over time. Call the
	// pawn's real Tick (flat sea: no water body in this transient world, so
	// the ocean query returns wave 0); the actor ticks at 1/30 s steps for
	// 120 s -> the boat should be on course well before that.
	Helm->SetCourse(90.0f);
	Boat->SetActorTickEnabled(true);
	for (int32 i = 0; i < 30 * 120; ++i)
	{
		Boat->Tick(Dt);
	}
	AddInfo(FString::Printf(TEXT("course 90: heading=%.1f"), Boat->CourseDegrees));
	TestTrue(TEXT("boat turned to the ordered course"), FMath::Abs(FMath::FindDeltaAngleDegrees(Boat->CourseDegrees, 90.0f)) < 2.0f);
	return true;
}
