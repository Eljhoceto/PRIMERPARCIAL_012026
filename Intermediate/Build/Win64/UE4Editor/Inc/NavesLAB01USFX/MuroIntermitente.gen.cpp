// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "NavesLAB01USFX/MuroIntermitente.h"
#ifdef _MSC_VER
#pragma warning (push)
#pragma warning (disable : 4883)
#endif
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeMuroIntermitente() {}
// Cross Module References
	NAVESLAB01USFX_API UClass* Z_Construct_UClass_AMuroIntermitente_NoRegister();
	NAVESLAB01USFX_API UClass* Z_Construct_UClass_AMuroIntermitente();
	NAVESLAB01USFX_API UClass* Z_Construct_UClass_AMuroBase();
	UPackage* Z_Construct_UPackage__Script_NavesLAB01USFX();
// End Cross Module References
	void AMuroIntermitente::StaticRegisterNativesAMuroIntermitente()
	{
	}
	UClass* Z_Construct_UClass_AMuroIntermitente_NoRegister()
	{
		return AMuroIntermitente::StaticClass();
	}
	struct Z_Construct_UClass_AMuroIntermitente_Statics
	{
		static UObject* (*const DependentSingletons[])();
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Class_MetaDataParams[];
#endif
		static const FCppClassTypeInfoStatic StaticCppClassTypeInfo;
		static const UE4CodeGen_Private::FClassParams ClassParams;
	};
	UObject* (*const Z_Construct_UClass_AMuroIntermitente_Statics::DependentSingletons[])() = {
		(UObject* (*)())Z_Construct_UClass_AMuroBase,
		(UObject* (*)())Z_Construct_UPackage__Script_NavesLAB01USFX,
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UClass_AMuroIntermitente_Statics::Class_MetaDataParams[] = {
		{ "IncludePath", "MuroIntermitente.h" },
		{ "ModuleRelativePath", "MuroIntermitente.h" },
	};
#endif
	const FCppClassTypeInfoStatic Z_Construct_UClass_AMuroIntermitente_Statics::StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AMuroIntermitente>::IsAbstract,
	};
	const UE4CodeGen_Private::FClassParams Z_Construct_UClass_AMuroIntermitente_Statics::ClassParams = {
		&AMuroIntermitente::StaticClass,
		"Engine",
		&StaticCppClassTypeInfo,
		DependentSingletons,
		nullptr,
		nullptr,
		nullptr,
		UE_ARRAY_COUNT(DependentSingletons),
		0,
		0,
		0,
		0x009000A4u,
		METADATA_PARAMS(Z_Construct_UClass_AMuroIntermitente_Statics::Class_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UClass_AMuroIntermitente_Statics::Class_MetaDataParams))
	};
	UClass* Z_Construct_UClass_AMuroIntermitente()
	{
		static UClass* OuterClass = nullptr;
		if (!OuterClass)
		{
			UE4CodeGen_Private::ConstructUClass(OuterClass, Z_Construct_UClass_AMuroIntermitente_Statics::ClassParams);
		}
		return OuterClass;
	}
	IMPLEMENT_CLASS(AMuroIntermitente, 101161730);
	template<> NAVESLAB01USFX_API UClass* StaticClass<AMuroIntermitente>()
	{
		return AMuroIntermitente::StaticClass();
	}
	static FCompiledInDefer Z_CompiledInDefer_UClass_AMuroIntermitente(Z_Construct_UClass_AMuroIntermitente, &AMuroIntermitente::StaticClass, TEXT("/Script/NavesLAB01USFX"), TEXT("AMuroIntermitente"), false, nullptr, nullptr, nullptr);
	DEFINE_VTABLE_PTR_HELPER_CTOR(AMuroIntermitente);
PRAGMA_ENABLE_DEPRECATION_WARNINGS
#ifdef _MSC_VER
#pragma warning (pop)
#endif
