#include "RadarsSeeAllGameWorldModule.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "EngineUtils.h"
#include "Buildables/FGBuildableRadarTower.h"
#include "FGScannableSubsystem.h"
#include "FGActorRepresentationManager.h"
#include "FGActorRepresentation.h"
#include "FGDropPod.h"
#include "Resources/FGItemDescriptor.h"
#include "Engine/Texture2D.h"
#include "UObject/UObjectIterator.h"
#include "EngineUtils.h"

URadarsSeeAllGameWorldModule::URadarsSeeAllGameWorldModule()
{
	bRootModule = false;
}

void URadarsSeeAllGameWorldModule::DispatchLifecycleEvent(ELifecyclePhase Phase)
{
	Super::DispatchLifecycleEvent(Phase);

	UWorld* World = GetWorld();
	if (World && !World->IsNetMode(NM_Client))
	{
		UE_LOG(LogTemp, Warning, TEXT("[RadarsSeeAll] DispatchLifecycleEvent Phase: %d"), (int32)Phase);
		if (!ScanTimerHandle.IsValid())
		{
			World->GetTimerManager().SetTimer(ScanTimerHandle, this, &URadarsSeeAllGameWorldModule::ScanCollectibles, 2.0f, true, 0.5f);
		}
	}
}

#include "Configuration/ConfigManager.h"
#include "Configuration/Properties/ConfigPropertyBool.h"
#include "Configuration/Properties/ConfigPropertySection.h"
#include "RadarsSeeAllConfig.h"
#include "HAL/IConsoleManager.h"

static TAutoConsoleVariable<int32> CVarRadarsShowSpheres(
	TEXT("Radars.ShowSpheres"),
	0,
	TEXT("Show Mercer Spheres on the compass. 0: Off, 1: On"),
	ECVF_Default);

static TAutoConsoleVariable<int32> CVarRadarsShowSloops(
	TEXT("Radars.ShowSloops"),
	0,
	TEXT("Show Somersloops on the compass. 0: Off, 1: On"),
	ECVF_Default);

static TAutoConsoleVariable<int32> CVarRadarsShowCrashSites(
	TEXT("Radars.ShowCrashSites"),
	0,
	TEXT("Show Crash Sites on the compass. 0: Off, 1: On"),
	ECVF_Default);

TAutoConsoleVariable<float> CVarRadarsCompassRange(
	TEXT("Radars.CompassRange"),
	0.0f,
	TEXT("Maximum distance in meters to show markers on the compass. 0 means infinite range."),
	ECVF_Default);

void URadarsSeeAllGameWorldModule::ScanCollectibles()
{
	if (!GetWorld()) return;

	AFGActorRepresentationManager* RepManager = AFGActorRepresentationManager::Get(GetWorld());
	AFGScannableSubsystem* ScannableSubsystem = AFGScannableSubsystem::Get(GetWorld());

	if (!RepManager || !ScannableSubsystem) return;

	bool bShowSpheres = CVarRadarsShowSpheres.GetValueOnGameThread() != 0;
	bool bShowSloops = CVarRadarsShowSloops.GetValueOnGameThread() != 0;
	bool bShowCrashSites = CVarRadarsShowCrashSites.GetValueOnGameThread() != 0;

	TArray<FVector> RadarLocations;
	TArray<float> RadarRadiuses;
	for (TActorIterator<AFGBuildableRadarTower> It(GetWorld()); It; ++It)
	{
		AFGBuildableRadarTower* Tower = *It;
		if (Tower && Tower->HasPower())
		{
			RadarLocations.Add(Tower->GetActorLocation());
			RadarRadiuses.Add(Tower->GetRevealRadius());
		}
	}

	if (RadarLocations.Num() == 0)
	{
		// No towers, clear everything
		for (auto& Pair : ActiveRepresentations)
		{
			if (Pair.Value) RepManager->RemoveRepresentation(Pair.Value);
		}
		ActiveRepresentations.Empty();
		return;
	}

	int32 MatchingPickups = 0;
	int32 MatchingPods = 0;
	int32 MarkersCreated = 0;

	static UTexture2D* SphereTex = nullptr;
	if (!SphereTex) { SphereTex = LoadObject<UTexture2D>(nullptr, TEXT("/Game/FactoryGame/Prototype/WAT/UI/Wat_2_256.Wat_2_256")); if (SphereTex) { SphereTex->AddToRoot(); } }

	static UTexture2D* SloopTex = nullptr;
	if (!SloopTex) { SloopTex = LoadObject<UTexture2D>(nullptr, TEXT("/Game/FactoryGame/Prototype/WAT/UI/Wat_1_256.Wat_1_256")); if (SloopTex) { SloopTex->AddToRoot(); } }

	static UTexture2D* PodTex = nullptr;
	if (!PodTex) { PodTex = LoadObject<UTexture2D>(nullptr, TEXT("/Game/FactoryGame/Interface/UI/Assets/Map/MapCompass_Icon_pod.MapCompass_Icon_pod")); if (PodTex) { PodTex->AddToRoot(); } }

	static UTexture2D* LootCrateTex = nullptr;
	if (!LootCrateTex) { LootCrateTex = LoadObject<UTexture2D>(nullptr, TEXT("/Game/FactoryGame/Interface/UI/Assets/Map/MapCompass_Icon_lootcrate.MapCompass_Icon_lootcrate")); if (LootCrateTex) { LootCrateTex->AddToRoot(); } }
	
	static UTexture2D* HardDriveTex = nullptr;
	if (!HardDriveTex)
	{
		HardDriveTex = LoadObject<UTexture2D>(nullptr, TEXT("/Game/FactoryGame/Resource/Parts/HardDrive/UI/IconDesc_HardDrive_256.IconDesc_HardDrive_256"));
		if (!HardDriveTex)
		{
			UClass* HDClass = LoadClass<UFGItemDescriptor>(nullptr, TEXT("/Game/FactoryGame/Resource/Parts/HardDrive/Desc_HardDrive.Desc_HardDrive_C"));
			if (HDClass) HardDriveTex = UFGItemDescriptor::GetBigIcon(HDClass);
		}
		if (HardDriveTex) { HardDriveTex->AddToRoot(); }
	}

	static UMaterialInterface* MarkerMat = nullptr;
	if (!MarkerMat) { MarkerMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/FactoryGame/Interface/UI/Minimap/IconMaterials/MMI_CompassIcon_Marker.MMI_CompassIcon_Marker")); if (MarkerMat) { MarkerMat->AddToRoot(); } }

	static UMaterialInterface* StandardMat = nullptr;
	if (!StandardMat) { StandardMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/FactoryGame/Interface/UI/Minimap/IconMaterials/MMI_CompassIcon_Standard.MMI_CompassIcon_Standard")); if (StandardMat) { StandardMat->AddToRoot(); } }

	UMaterialInterface* CompassMat = MarkerMat ? MarkerMat : StandardMat;

	const TArray<FWorldScannableData>& Pickups = ScannableSubsystem->GetAvailableItemPickups();
	const TArray<FWorldScannableData>& DropPods = ScannableSubsystem->GetAvailableDropPods();

	TSet<FGuid> ItemsInRange;

	for (const FWorldScannableData& Pickup : Pickups)
	{
		if (!ScannableSubsystem->DoesPickupExist(Pickup.ActorGuid))
		{
			continue;
		}

		FVector RealLocation = Pickup.ActorLocation;
		AActor* LiveActor = Pickup.Actor.Get();
		if (LiveActor)
		{
			if (LiveActor->IsPendingKillPending())
			{
				continue;
			}
			RealLocation = LiveActor->GetActorLocation();
		}

		FString ClassName = Pickup.ActorClass ? Pickup.ActorClass->GetName() : TEXT("None");

		bool bIsSloop = ClassName.Contains(TEXT("WAT1"), ESearchCase::IgnoreCase) || ClassName.Contains(TEXT("Somersloop"), ESearchCase::IgnoreCase);
		bool bIsSphere = ClassName.Contains(TEXT("WAT2"), ESearchCase::IgnoreCase) || ClassName.Contains(TEXT("MercerSphere"), ESearchCase::IgnoreCase);

		if (!bIsSphere && !bIsSloop)
		{
			continue;
		}

		MatchingPickups++;
		bool bAdded = false;

		for (int32 i = 0; i < RadarLocations.Num(); ++i)
		{
			float MaxRadius = RadarRadiuses[i];
			if (MaxRadius <= 0.0f) MaxRadius = 1000000.0f;
			float Dist = FVector::Dist2D(RealLocation, RadarLocations[i]);

			if (Dist <= MaxRadius)
			{
				ItemsInRange.Add(Pickup.ActorGuid);
				if (!ActiveRepresentations.Contains(Pickup.ActorGuid))
				{
					UTexture2D* IconTex = bIsSphere ? SphereTex : SloopTex;
					FLinearColor PinColor = bIsSphere ? FLinearColor(0.8f, 0.0f, 1.0f) : FLinearColor(1.0f, 0.0f, 0.3f);

					UFGActorRepresentation* Rep = RepManager->CreateAndAddNewRepresentationNoActor(
						RealLocation,
						IconTex,
						PinColor,
						0.0f,
						false,
						true,
						ERepresentationType::RT_MapMarker,
						URadarsSeeAllRepresentation::StaticClass()
					);
					if (URadarsSeeAllRepresentation* CustomRep = Cast<URadarsSeeAllRepresentation>(Rep))
					{
						bool bShowInCompass = bIsSphere ? bShowSpheres : bShowSloops;
						CustomRep->InitRepresentation(CompassMat, IconTex, PinColor, bIsSphere ? FText::FromString(TEXT("Mercer Sphere")) : FText::FromString(TEXT("Somersloop")), bShowInCompass);
						ActiveRepresentations.Add(Pickup.ActorGuid, CustomRep);
						MarkersCreated++;
					}
					else if (Rep)
					{
						ActiveRepresentations.Add(Pickup.ActorGuid, Rep);
						MarkersCreated++;
					}
				}
				break;
			}
		}
	}

	for (const FWorldScannableData& Pod : DropPods)
	{
		if (ScannableSubsystem->HasDropPodBeenLooted(Pod.ActorGuid))
		{
			continue;
		}

		FVector RealLocation = Pod.ActorLocation;
		AActor* LiveActor = Pod.Actor.Get();
		if (LiveActor)
		{
			if (LiveActor->IsPendingKillPending())
			{
				continue;
			}
			RealLocation = LiveActor->GetActorLocation();
		}

		MatchingPods++;
		bool bAdded = false;

		for (int32 i = 0; i < RadarLocations.Num(); ++i)
		{
			float MaxRadius = RadarRadiuses[i];
			if (MaxRadius <= 0.0f) MaxRadius = 1000000.0f;
			float Dist = FVector::Dist2D(RealLocation, RadarLocations[i]);

			if (Dist <= MaxRadius)
			{
				ItemsInRange.Add(Pod.ActorGuid);
				if (!ActiveRepresentations.Contains(Pod.ActorGuid))
				{
					UTexture2D* IconTex = HardDriveTex ? HardDriveTex : (PodTex ? PodTex : LootCrateTex);
					FLinearColor PinColor = FLinearColor(1.0f, 0.65f, 0.1f); // Bright Gold/Amber

					UFGActorRepresentation* Rep = RepManager->CreateAndAddNewRepresentationNoActor(
						RealLocation,
						IconTex,
						PinColor,
						0.0f,
						false,
						true,
						ERepresentationType::RT_MapMarker,
						URadarsSeeAllRepresentation::StaticClass()
					);
					if (URadarsSeeAllRepresentation* CustomRep = Cast<URadarsSeeAllRepresentation>(Rep))
					{
						CustomRep->InitRepresentation(CompassMat, IconTex, PinColor, FText::FromString(TEXT("Crash Site (Hard Drive)")), bShowCrashSites);
						ActiveRepresentations.Add(Pod.ActorGuid, CustomRep);
						MarkersCreated++;
					}
					else if (Rep)
					{
						ActiveRepresentations.Add(Pod.ActorGuid, Rep);
						MarkersCreated++;
					}
				}
				break; // Only add it once even if in range of multiple towers
			}
		}
	}

	// Clean up markers that were harvested or are no longer in range, and update settings for surviving ones
	for (auto It = ActiveRepresentations.CreateIterator(); It; ++It)
	{
		if (!ItemsInRange.Contains(It.Key()))
		{
			if (It.Value())
			{
				RepManager->RemoveRepresentation(It.Value());
			}
			It.RemoveCurrent();
		}
		else if (URadarsSeeAllRepresentation* CustomRep = Cast<URadarsSeeAllRepresentation>(It.Value()))
		{
			// Update the compass visibility on existing markers in case the user just changed a CVar
			FText NameText = CustomRep->GetRepresentationText();
			if (NameText.ToString().Contains(TEXT("Sphere"))) CustomRep->SetShouldShowInCompass(bShowSpheres);
			else if (NameText.ToString().Contains(TEXT("Sloop"))) CustomRep->SetShouldShowInCompass(bShowSloops);
			else if (NameText.ToString().Contains(TEXT("Hard Drive"))) CustomRep->SetShouldShowInCompass(bShowCrashSites);

			// Force the UI to refresh every 2 seconds so the distance range limiter updates as the player walks
			RepManager->UpdateRepresentation(CustomRep);
		}
	}

	if (MarkersCreated > 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("[RadarsSeeAll Summary] Pickups: %d (Matched: %d) | DropPods: %d (Unlooted: %d) | Placed NEW Markers: %d"), Pickups.Num(), MatchingPickups, DropPods.Num(), MatchingPods, MarkersCreated);
	}
}
