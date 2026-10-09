#include "CoreMinimal.h"
#include "Module/GameWorldModule.h"
#include "FGActorRepresentation.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "RadarsSeeAllGameWorldModule.generated.h"

UCLASS()
class RADARSSEEALL_API URadarsSeeAllRepresentation : public UFGActorRepresentation
{
	GENERATED_BODY()
public:
	void InitRepresentation(UMaterialInterface* InMat, UTexture2D* InTex, FLinearColor InColor, const FText& InText)
	{
		mRepresentationCompassMaterial = InMat;
		mRepresentationTexture = InTex;
		mRepresentationColor = InColor;
		mRepresentationText = InText;
		mShouldShowOnMap = true;
		mShouldShowInCompass = false;
		mIsStatic = true;
		mCompassViewDistance = ECompassViewDistance::CVD_Off;
		mRepresentationType = ERepresentationType::RT_Default;
	}

	virtual UTexture2D* GetRepresentationTexture() const override { return mRepresentationTexture; }
	virtual UMaterialInterface* GetRepresentationCompassMaterial() const override { return mRepresentationCompassMaterial; }
	virtual FText GetRepresentationText() const override { return mRepresentationText; }
	virtual FLinearColor GetRepresentationColor() const override { return mRepresentationColor; }
	virtual ERepresentationType GetRepresentationType() const override { return ERepresentationType::RT_Default; }
	virtual bool GetShouldShowInCompass() const override { return mShouldShowInCompass; }
	virtual bool GetShouldShowOnMap() const override { return mShouldShowOnMap; }
	virtual ECompassViewDistance GetCompassViewDistance() const override { return mCompassViewDistance; }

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
