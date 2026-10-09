// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "RadarsSeeAllGameWorldModule.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeRadarsSeeAllGameWorldModule() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FGuid();
FACTORYGAME_API UClass* Z_Construct_UClass_UFGActorRepresentation();
FACTORYGAME_API UClass* Z_Construct_UClass_UFGActorRepresentation_NoRegister();
RADARSSEEALL_API UClass* Z_Construct_UClass_URadarsSeeAllGameWorldModule();
RADARSSEEALL_API UClass* Z_Construct_UClass_URadarsSeeAllGameWorldModule_NoRegister();
RADARSSEEALL_API UClass* Z_Construct_UClass_URadarsSeeAllRepresentation();
RADARSSEEALL_API UClass* Z_Construct_UClass_URadarsSeeAllRepresentation_NoRegister();
SML_API UClass* Z_Construct_UClass_UGameWorldModule();
UPackage* Z_Construct_UPackage__Script_RadarsSeeAll();
// ********** End Cross Module References **********************************************************

// ********** Begin Class URadarsSeeAllRepresentation **********************************************
void URadarsSeeAllRepresentation::StaticRegisterNativesURadarsSeeAllRepresentation()
{
}
FClassRegistrationInfo Z_Registration_Info_UClass_URadarsSeeAllRepresentation;
UClass* URadarsSeeAllRepresentation::GetPrivateStaticClass()
{
	using TClass = URadarsSeeAllRepresentation;
	if (!Z_Registration_Info_UClass_URadarsSeeAllRepresentation.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("RadarsSeeAllRepresentation"),
			Z_Registration_Info_UClass_URadarsSeeAllRepresentation.InnerSingleton,
			StaticRegisterNativesURadarsSeeAllRepresentation,
			sizeof(TClass),
			alignof(TClass),
			TClass::StaticClassFlags,
			TClass::StaticClassCastFlags(),
			TClass::StaticConfigName(),
			(UClass::ClassConstructorType)InternalConstructor<TClass>,
			(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
			UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
			&TClass::Super::StaticClass,
			&TClass::WithinClass::StaticClass
		);
	}
	return Z_Registration_Info_UClass_URadarsSeeAllRepresentation.InnerSingleton;
}
UClass* Z_Construct_UClass_URadarsSeeAllRepresentation_NoRegister()
{
	return URadarsSeeAllRepresentation::GetPrivateStaticClass();
}
struct Z_Construct_UClass_URadarsSeeAllRepresentation_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "IncludePath", "RadarsSeeAllGameWorldModule.h" },
		{ "ModuleRelativePath", "Public/RadarsSeeAllGameWorldModule.h" },
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<URadarsSeeAllRepresentation>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_URadarsSeeAllRepresentation_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UFGActorRepresentation,
	(UObject* (*)())Z_Construct_UPackage__Script_RadarsSeeAll,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_URadarsSeeAllRepresentation_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_URadarsSeeAllRepresentation_Statics::ClassParams = {
	&URadarsSeeAllRepresentation::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_URadarsSeeAllRepresentation_Statics::Class_MetaDataParams), Z_Construct_UClass_URadarsSeeAllRepresentation_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_URadarsSeeAllRepresentation()
{
	if (!Z_Registration_Info_UClass_URadarsSeeAllRepresentation.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_URadarsSeeAllRepresentation.OuterSingleton, Z_Construct_UClass_URadarsSeeAllRepresentation_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_URadarsSeeAllRepresentation.OuterSingleton;
}
URadarsSeeAllRepresentation::URadarsSeeAllRepresentation() {}
DEFINE_VTABLE_PTR_HELPER_CTOR(URadarsSeeAllRepresentation);
URadarsSeeAllRepresentation::~URadarsSeeAllRepresentation() {}
// ********** End Class URadarsSeeAllRepresentation ************************************************

// ********** Begin Class URadarsSeeAllGameWorldModule *********************************************
void URadarsSeeAllGameWorldModule::StaticRegisterNativesURadarsSeeAllGameWorldModule()
{
}
FClassRegistrationInfo Z_Registration_Info_UClass_URadarsSeeAllGameWorldModule;
UClass* URadarsSeeAllGameWorldModule::GetPrivateStaticClass()
{
	using TClass = URadarsSeeAllGameWorldModule;
	if (!Z_Registration_Info_UClass_URadarsSeeAllGameWorldModule.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("RadarsSeeAllGameWorldModule"),
			Z_Registration_Info_UClass_URadarsSeeAllGameWorldModule.InnerSingleton,
			StaticRegisterNativesURadarsSeeAllGameWorldModule,
			sizeof(TClass),
			alignof(TClass),
			TClass::StaticClassFlags,
			TClass::StaticClassCastFlags(),
			TClass::StaticConfigName(),
			(UClass::ClassConstructorType)InternalConstructor<TClass>,
			(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
			UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
			&TClass::Super::StaticClass,
			&TClass::WithinClass::StaticClass
		);
	}
	return Z_Registration_Info_UClass_URadarsSeeAllGameWorldModule.InnerSingleton;
}
UClass* Z_Construct_UClass_URadarsSeeAllGameWorldModule_NoRegister()
{
	return URadarsSeeAllGameWorldModule::GetPrivateStaticClass();
}
struct Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "IncludePath", "RadarsSeeAllGameWorldModule.h" },
		{ "IsBlueprintBase", "true" },
		{ "ModuleRelativePath", "Public/RadarsSeeAllGameWorldModule.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ActiveRepresentations_MetaData[] = {
		{ "ModuleRelativePath", "Public/RadarsSeeAllGameWorldModule.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ActiveRepresentations_ValueProp;
	static const UECodeGen_Private::FStructPropertyParams NewProp_ActiveRepresentations_Key_KeyProp;
	static const UECodeGen_Private::FMapPropertyParams NewProp_ActiveRepresentations;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<URadarsSeeAllGameWorldModule>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::NewProp_ActiveRepresentations_ValueProp = { "ActiveRepresentations", nullptr, (EPropertyFlags)0x0104000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 1, Z_Construct_UClass_UFGActorRepresentation_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::NewProp_ActiveRepresentations_Key_KeyProp = { "ActiveRepresentations_Key", nullptr, (EPropertyFlags)0x0100000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FGuid, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FMapPropertyParams Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::NewProp_ActiveRepresentations = { "ActiveRepresentations", nullptr, (EPropertyFlags)0x0144000000000000, UECodeGen_Private::EPropertyGenFlags::Map, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(URadarsSeeAllGameWorldModule, ActiveRepresentations), EMapPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ActiveRepresentations_MetaData), NewProp_ActiveRepresentations_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::NewProp_ActiveRepresentations_ValueProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::NewProp_ActiveRepresentations_Key_KeyProp,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::NewProp_ActiveRepresentations,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UGameWorldModule,
	(UObject* (*)())Z_Construct_UPackage__Script_RadarsSeeAll,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::ClassParams = {
	&URadarsSeeAllGameWorldModule::StaticClass,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::PropPointers),
	0,
	0x001000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::Class_MetaDataParams), Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_URadarsSeeAllGameWorldModule()
{
	if (!Z_Registration_Info_UClass_URadarsSeeAllGameWorldModule.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_URadarsSeeAllGameWorldModule.OuterSingleton, Z_Construct_UClass_URadarsSeeAllGameWorldModule_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_URadarsSeeAllGameWorldModule.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR(URadarsSeeAllGameWorldModule);
URadarsSeeAllGameWorldModule::~URadarsSeeAllGameWorldModule() {}
// ********** End Class URadarsSeeAllGameWorldModule ***********************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Users_brian_Downloads_SatisfactoryModLoader_Mods_Radars_See_All_Source_RadarsSeeAll_Public_RadarsSeeAllGameWorldModule_h__Script_RadarsSeeAll_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_URadarsSeeAllRepresentation, URadarsSeeAllRepresentation::StaticClass, TEXT("URadarsSeeAllRepresentation"), &Z_Registration_Info_UClass_URadarsSeeAllRepresentation, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(URadarsSeeAllRepresentation), 3204580809U) },
		{ Z_Construct_UClass_URadarsSeeAllGameWorldModule, URadarsSeeAllGameWorldModule::StaticClass, TEXT("URadarsSeeAllGameWorldModule"), &Z_Registration_Info_UClass_URadarsSeeAllGameWorldModule, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(URadarsSeeAllGameWorldModule), 2774690000U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Users_brian_Downloads_SatisfactoryModLoader_Mods_Radars_See_All_Source_RadarsSeeAll_Public_RadarsSeeAllGameWorldModule_h__Script_RadarsSeeAll_1121875968(TEXT("/Script/RadarsSeeAll"),
	Z_CompiledInDeferFile_FID_Users_brian_Downloads_SatisfactoryModLoader_Mods_Radars_See_All_Source_RadarsSeeAll_Public_RadarsSeeAllGameWorldModule_h__Script_RadarsSeeAll_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Users_brian_Downloads_SatisfactoryModLoader_Mods_Radars_See_All_Source_RadarsSeeAll_Public_RadarsSeeAllGameWorldModule_h__Script_RadarsSeeAll_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
