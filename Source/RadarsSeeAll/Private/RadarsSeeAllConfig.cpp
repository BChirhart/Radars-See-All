#include "RadarsSeeAllConfig.h"

URadarsSeeAllConfig::URadarsSeeAllConfig(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
    ConfigId.ModReference = TEXT("RadarsSeeAll");
    DisplayName = FText::FromString(TEXT("Radars See All"));
    Description = FText::FromString(TEXT("Global Settings for Radars See All."));
    
    RootSection = CreateDefaultSubobject<UConfigPropertySection>(TEXT("RootSection"));
    
    UConfigPropertyBool* Spheres = CreateDefaultSubobject<UConfigPropertyBool>(TEXT("Spheres"));
    Spheres->DefaultValue = false;
    Spheres->Value = false;
    Spheres->DisplayName = FText::FromString(TEXT("Show Spheres on Compass"));
    RootSection->SectionProperties.Add(TEXT("Spheres"), Spheres);
    
    UConfigPropertyBool* Sloops = CreateDefaultSubobject<UConfigPropertyBool>(TEXT("Sloops"));
    Sloops->DefaultValue = false;
    Sloops->Value = false;
    Sloops->DisplayName = FText::FromString(TEXT("Show Sloops on Compass"));
    RootSection->SectionProperties.Add(TEXT("Sloops"), Sloops);
    
    UConfigPropertyBool* CrashSites = CreateDefaultSubobject<UConfigPropertyBool>(TEXT("CrashSites"));
    CrashSites->DefaultValue = false;
    CrashSites->Value = false;
    CrashSites->DisplayName = FText::FromString(TEXT("Show Crash Sites on Compass"));
    RootSection->SectionProperties.Add(TEXT("CrashSites"), CrashSites);
}
