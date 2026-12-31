#pragma once
#include "CoreMinimal.h"
#include "Module/GameWorldModule.h"
#include "FGActorRepresentation.h"
#include "FGMapMarker.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "RadarsSeeAllGameWorldModule.generated.h"

extern TAutoConsoleVariable<float> CVarRadarsCompassRange;

UCLASS()
class RADARSSEEALL_API URadarsSeeAllRepresentation : public UFGActorRepresentation
{
	GENERATED_BODY()
public:
	void InitRepresentation(UMaterialInterface* InMat, UTexture2D* InTex, FLinearColor InColor, const FText& InText, bool bShowInCompass)
	{
		mRepresentationCompassMaterial = InMat;
		mRepresentationTexture = InTex;
		mRepresentationColor = InColor;
		mRepresentationText = InText;
		mShouldShowOnMap = true;
		mShouldShowInCompass = bShowInCompass;
		mIsStatic = true;
		mCompassViewDistance = bShowInCompass ? ECompassViewDistance::CVD_Far : ECompassViewDistance::CVD_Off;
		mRepresentationType = ERepresentationType::RT_MapMarker;
	}

	void SetShouldShowInCompass(bool bShowInCompass)
	{
		mShouldShowInCompass = bShowInCompass;
		mCompassViewDistance = bShowInCompass ? ECompassViewDistance::CVD_Far : ECompassViewDistance::CVD_Off;
	}

	virtual UTexture2D* GetRepresentationTexture() const override { return mRepresentationTexture; }
	virtual UMaterialInterface* GetRepresentationCompassMaterial() const override { return mRepresentationCompassMaterial; }
	virtual FText GetRepresentationText() const override { return mRepresentationText; }
	virtual FLinearColor GetRepresentationColor() const override { return mRepresentationColor; }
	virtual ERepresentationType GetRepresentationType() const override { return mRepresentationType; }
	
	virtual bool GetShouldShowInCompass() const override 
	{ 
		if (!mShouldShowInCompass) return false;
		
		float MaxRange = CVarRadarsCompassRange.GetValueOnGameThread();
		if (MaxRange > 0.0f && GetWorld())
		{
			APlayerController* PC = GetWorld()->GetFirstPlayerController();
			if (PC && PC->GetPawn())
			{
				float Dist = FVector::Distance(PC->GetPawn()->GetActorLocation(), GetActorLocation());
				if (Dist > (MaxRange * 100.0f)) return false;
			}
		}
		return true;
	}
	
	virtual bool GetShouldShowOnMap() const override { return mShouldShowOnMap; }
	virtual ECompassViewDistance GetCompassViewDistance() const override { return mCompassViewDistance; }
	virtual bool CanBeHighlighted() const override { return true; }

	bool mIsHighlightedCustom = false;

	virtual void SetHighlighted(bool highlighted) override { mIsHighlightedCustom = highlighted; }
	virtual bool IsHighlighted() const override { return mIsHighlightedCustom; }
	virtual bool IsHighlighted(FLinearColor& out_highlightColor, bool& out_HighlightByLocalPlayer) const override 
	{ 
		out_highlightColor = FLinearColor(1.0f, 1.0f, 0.0f, 1.0f);
		out_HighlightByLocalPlayer = mIsHighlightedCustom;
		return mIsHighlightedCustom; 
	}

	virtual class UFGHighlightedMarker* CreateHighlightedMarker(UObject* owner) override
	{
		UFGHighlightedMarker* Marker = NewObject<UFGHighlightedMarker>(owner);
		Marker->mActorRepresentation = const_cast<URadarsSeeAllRepresentation*>(this);
		return Marker;
	}

	virtual void UpdateRepresentationCompassMaterial(UMaterialInstanceDynamic* compassMaterialInstance, APlayerController* ownerPlayerController) const override
	{
		Super::UpdateRepresentationCompassMaterial(compassMaterialInstance, ownerPlayerController);
		if (compassMaterialInstance && mRepresentationTexture)
		{
			const FName Params[] = {
				FName(TEXT("Texture")), FName(TEXT("Icon")), FName(TEXT("RepresentationTexture")),
				FName(TEXT("MapIcon")), FName(TEXT("Sprite")), FName(TEXT("IconTexture")),
				FName(TEXT("Image")), FName(TEXT("Mask")), FName(TEXT("mRepresentationTexture")),
				FName(TEXT("CompassTexture")), FName(TEXT("CompassIcon")), FName(TEXT("MapTexture")),
				FName(TEXT("IconMap")), FName(TEXT("Albedo")), FName(TEXT("Diffuse")), FName(TEXT("BaseColor"))
			};
			for (const FName& Param : Params)
			{
				compassMaterialInstance->SetTextureParameterValue(Param, mRepresentationTexture);
			}

			const FName ColorParams[] = {
				FName(TEXT("Color")), FName(TEXT("RepresentationColor")), FName(TEXT("IconColor")), FName(TEXT("Tint"))
			};
			for (const FName& Param : ColorParams)
			{
				compassMaterialInstance->SetVectorParameterValue(Param, mRepresentationColor);
			}
		}
	}
};

UCLASS(Blueprintable)
class RADARSSEEALL_API URadarsSeeAllGameWorldModule : public UGameWorldModule
{
	GENERATED_BODY()
public:
	URadarsSeeAllGameWorldModule();

	virtual void DispatchLifecycleEvent(ELifecyclePhase Phase) override;
	void ScanCollectibles();

private:
	FTimerHandle ScanTimerHandle;

	UPROPERTY()
	TMap<FGuid, TObjectPtr<class UFGActorRepresentation>> ActiveRepresentations;
};
