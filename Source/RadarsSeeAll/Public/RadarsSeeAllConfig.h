#pragma once
#include "CoreMinimal.h"
#include "Configuration/ModConfiguration.h"
#include "Configuration/Properties/ConfigPropertySection.h"
#include "Configuration/Properties/ConfigPropertyBool.h"
#include "RadarsSeeAllConfig.generated.h"

UCLASS(Blueprintable)
class RADARSSEEALL_API URadarsSeeAllConfig : public UModConfiguration
{
    GENERATED_BODY()
public:
    URadarsSeeAllConfig(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
