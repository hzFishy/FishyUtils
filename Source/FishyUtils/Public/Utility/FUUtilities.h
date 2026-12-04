// By hzFishy - 2026 - Do whatever you want with it.

#pragma once

#include "GameplayTagContainer.h"
#include "Engine/AssetManager.h"
#include "Misc/EngineVersionComparison.h"


namespace FU::Utils
{
	/** Wrap with WITH_EDITOR */
	#define FU_UTILS_EDITOR_RETURN_NOTGAMEWORLD if (!IsValid(GetWorld()) || !GetWorld()->IsGameWorld()) { return; }
	
	#define FU_UTILS_EDITOR_ISGAMEWORLD (IsValid(GetWorld()) && GetWorld()->IsGameWorld())

	template<std::derived_from<UActorComponent> ActorComponentType>
	ActorComponentType* SpawnRuntimeComponentForActor(AActor* Actor, TSubclassOf<ActorComponentType> ComponentClass = ActorComponentType::StaticClass(), EObjectFlags Flags = RF_Transient) 
	{
		if (!IsValid(Actor) || !IsValid(ComponentClass)) { return nullptr; }
	
		Flags |= RF_Transient;
		Flags &= ~RF_Transactional; // unset flag in case it was set
	
		ActorComponentType* NewComponent = NewObject<ActorComponentType>(Actor, ComponentClass, NAME_None, Flags);
		if (!IsValid(NewComponent)) { return nullptr; }
	
		NewComponent->RegisterComponent();
		Actor->AddInstanceComponent(NewComponent);
		
		return NewComponent;
	}
	
	FISHYUTILS_API void RemoveRuntimeComponent(UActorComponent* ActorComponent);

	/**
	 * @return "true" or "false"
	 */
	FISHYUTILS_API FString PrintBool(bool bVal);
	
	/* Print only the 2 decimals */
	FISHYUTILS_API FString PrintCompactFloat(float Value);
	
	FISHYUTILS_API FString PrintCompactFloat(const float* Value);
	
	FISHYUTILS_API FString PrintCompactVector(FVector Value);
	
	FISHYUTILS_API FString PrintCompactVector(FVector2f Value);

	FISHYUTILS_API FString PrintCompactRotator(FRotator Value);

	FISHYUTILS_API FString SafeGetName(const UObject* Object);
	
	/**
	 *
	 *  @return "ObjectName"
	 *		- if the Object is an actor the label can be used if available
	 *		- if the Object is an actor component the name will be printed as "OwningActorName-ActorComponentName"
	 */
	FISHYUTILS_API FString GetObjectDetailedName(const UObject* Object);
	

	/**
	 *  Returns the last child
	 *  @return 'My.Sub.Tag' will return 'Tag'
	 */
	FISHYUTILS_API FString GetLastTagChild(const FGameplayTag& Tag);

	/**
	 *  Returns the x last child
	 *  @return 'My.Sub.Tag' will return 'Sub.Tag' if Depth=2
	 */
	FISHYUTILS_API FString GetLastTagChilds(const FGameplayTag& Tag, uint8 Depth);

	
	/**
	 *	For the given TargetChildComponent get the full chain of attachements.
	 *	@returns {Parent, Child1, Child2, ..., TargetComponent}. Parent is usually the actor's default scene root component
	 */
	FISHYUTILS_API void GetAttachChain(USceneComponent* TargetChildComponent, TArray<USceneComponent*>& OutChain);
	FISHYUTILS_API void GetAttachChain(const USceneComponent* TargetChildComponent, TArray<const USceneComponent*>& OutChain);
	FISHYUTILS_API void GetAttachChain(USceneComponent* TargetChildComponent, TArray<TWeakObjectPtr<USceneComponent>>& OutChain);
	FISHYUTILS_API void GetAttachChain(const USceneComponent* TargetChildComponent, TArray<TWeakObjectPtr<const USceneComponent>>& OutChain);

#if WITH_EDITOR
	/**
	 *  The SCS must be from the owning actor of the TargetChildComponent.
	 *  This iterarates by starting at the root nodes (aka the root component of the owning actor of the SCS).
	 *	@returns {Parent, Child1, Child2, ..., TargetComponent}
	 */
	FISHYUTILS_API void GetAttachChainForChildComponent_BlueprintEditor(const USceneComponent* TargetChildComponent, const USimpleConstructionScript* SCS, TArray<const USceneComponent*>& OutChain);
	FISHYUTILS_API void GetAttachChainForChildComponent_BlueprintEditor(const USceneComponent* TargetChildComponent, const USimpleConstructionScript* SCS, TArray<TWeakObjectPtr<const USceneComponent>>& OutChain);
	
	/* Used internally by GetAttachChainForChildComponent_BlueprintEditor */
	FISHYUTILS_API bool GetAttachChainForChildComponent_BlueprintEditor_IterateNodes(const USceneComponent* TargetComponent, const USCS_Node* CurrentParentNode, TArray<const USCS_Node*>& OutPath);
#endif
	
	/**
	 *	For the given Component get the sum of all relative transforms. 
	 *  This can be used when world transform cannot be get directly on the Component.
	 */
	FISHYUTILS_API void GetSimulatedWorldTransformFromComponent(const USceneComponent* Component, FTransform& OutWorldTransform, TArray<const USceneComponent*>* OverrideChain = nullptr);
	FISHYUTILS_API void GetSimulatedWorldTransformFromComponent(USceneComponent* Component, FTransform& OutWorldTransform, TArray<USceneComponent*>* OverrideChain = nullptr);
	FISHYUTILS_API void GetSimulatedWorldTransformFromComponent(const USceneComponent* Component, FTransform& OutWorldTransform, TArray<TWeakObjectPtr<const USceneComponent>>* OverrideChain = nullptr);

	/* Remove the _GEN_VARIABLE part of the name */
	FISHYUTILS_API FName GetFNameWithoutTemplateSuffix(FName ObjectName);
	FISHYUTILS_API FString GetNameWithoutTemplateSuffix(FName ObjectName);
	FISHYUTILS_API FName GetFNameWithoutTemplateSuffix(UObject* Object);
	FISHYUTILS_API FString GetNameWithoutTemplateSuffix(UObject* Object);

	/* Remove the _C part of the name */
	FISHYUTILS_API FName GetFNameWithoutClassSuffix(FName ClassName);
	FISHYUTILS_API FString GetNameWithoutClassSuffix(FName ClassName);
	FISHYUTILS_API FName GetFNameWithoutClassSuffix(UClass* Class);
	FISHYUTILS_API FString GetNameWithoutClassSuffix(UClass* Class);

	
	struct FISHYUTILS_API FFUMessageBuilder
	{
		FFUMessageBuilder();
		FFUMessageBuilder(FString InitalText);
		
		FFUMessageBuilder& Append(FString Text);
		
		/** 
		 *  @param bCond If true the text is addeds 
		 */
		FFUMessageBuilder& AppendC(bool bCond, FString Text);
		
		void Reset();
		
		FFUMessageBuilder& Reset(FString Text);
		
		bool IsEmpty() const;
		
		FFUMessageBuilder& operator=(const char* Str)
		{
			Message = Str;
			return *this;
		}
		
		FFUMessageBuilder& operator=(const FString& Str)
		{
			Message = Str;
			return *this;
		}
		
#if UE_VERSION_NEWER_THAN_OR_EQUAL(5, 6, 0)
		template <typename... Types>
		FFUMessageBuilder& Resetf(UE::Core::TCheckedFormatString<FString::FmtCharType, Types...> Fmt, Types... Args)
		{
			return Reset(FString::Printf(Fmt, Args...));
		}
#else
		template <typename FmtType, typename... Types>
		FFUMessageBuilder& Resetf(const FmtType& Fmt, Types... Args)
		{
			return Reset(FString::Printf(Fmt, Args...));
		}
#endif
		
#if UE_VERSION_NEWER_THAN_OR_EQUAL(5, 6, 0)
		template <typename... Types>
		FFUMessageBuilder& Appendf(UE::Core::TCheckedFormatString<FString::FmtCharType, Types...> Fmt, Types... Args)
		{
			return Append(FString::Printf(Fmt, Args...));
		}
		
		template <typename... Types>
		FFUMessageBuilder& AppendCf(bool bCond, UE::Core::TCheckedFormatString<FString::FmtCharType, Types...> Fmt, Types... Args)
		{
			return AppendC(bCond, FString::Printf(Fmt, Args...));
		}
#else
		template <typename FmtType, typename... Types>
		FFUMessageBuilder& Appendf(const FmtType& Fmt, Types... Args)
		{
			return Append(FString::Printf(Fmt, Args...));
		}
		
		template <typename FmtType, typename... Types>
		FFUMessageBuilder& AppendCf(bool bCond, const FmtType& Fmt, Types... Args)
		{
			return AppendC(bCond, FString::Printf(Fmt, Args...));
		}
#endif
		
		/** 
		 *  @param bIgnoreIfEmpty If true we won't add a new line if the message is current empty (to avoid a empty line)
		 */
		FFUMessageBuilder& NewLine(FString Text, bool bIgnoreIfEmpty = true);
		
		/** 
		 *  @param bCond If true the text is addeds 
		 *  @param bIgnoreIfEmpty If true we won't add a new line if the message is current empty (to avoid a empty line)
		 */
		FFUMessageBuilder& NewLineC(bool bCond, FString Text, bool bIgnoreIfEmpty = true);
		
#if UE_VERSION_NEWER_THAN_OR_EQUAL(5, 6, 0)
		template <typename... Types>
		FFUMessageBuilder& NewLinef(UE::Core::TCheckedFormatString<FString::FmtCharType, Types...> Fmt, Types... Args)
		{
			return NewLine(FString::Printf(Fmt, Args...));
		}
		
		template <typename... Types>
		FFUMessageBuilder& NewLineCf(bool bCond, UE::Core::TCheckedFormatString<FString::FmtCharType, Types...> Fmt, Types... Args)
		{
			return NewLineC(bCond, FString::Printf(Fmt, Args...));
		}
#else
		template <typename FmtType, typename... Types>
		FFUMessageBuilder& NewLinef(const FmtType& Fmt, Types... Args)
		{
			return NewLine(FString::Printf(Fmt, Args...));
		}
		
		template <typename FmtType, typename... Types>
		FFUMessageBuilder& NewLineCf(bool bCond, const FmtType& Fmt, Types... Args)
		{
			return NewLineC(bCond, FString::Printf(Fmt, Args...));
		}
#endif
		
		const FString& GetMessage() const { return Message; }
		
	protected:
		FString Message;
	};

	inline uint32 GetWeakObjectTypeHash(const UObject* Object)
	{
		// based on FWeakObjectPtr::operator=(FObjectPtr ObjectPtr)
		int32 ObjectIndex = GUObjectArray.ObjectToIndex((UObjectBase*)Object);
		int32 ActualSerialNumber = GUObjectArray.GetSerialNumber(ObjectIndex);
		return HashCombine(ObjectIndex, ActualSerialNumber);
	}

	FISHYUTILS_API bool IsTransformIdentity(const FTransform& Transform);
	
	namespace Loading
	{
		/** 
		 * Sync load object path.
		 * This will return nullptr if the Path is null and if its not already loaded we use the AssetManager StreamableManager to load it.
		 */
		template <typename T>
		T* SyncLoadObjectPath(const FSoftObjectPath& Path)
		{
			if (Path.IsNull()) { return nullptr; }
			if (Path.IsValid()) { return Path.ResolveObject(); }
			return UAssetManager::GetStreamableManager().RequestSyncLoad(Path)->GetLoadedAsset<T>();
		}
		
		/** 
		 * Sync load object.
		 * This will return nullptr if the Path is null and if its not already loaded we use the AssetManager StreamableManager to load it.
		 */
		template <typename T>
		T* SyncLoadObject(const TSoftObjectPtr<T>& SoftObject)
		{
			if (SoftObject.IsNull()) { return nullptr; }
			if (SoftObject.IsValid()) { return SoftObject.Get(); }
			return UAssetManager::GetStreamableManager().RequestSyncLoad(SoftObject.ToSoftObjectPath())->template GetLoadedAsset<T>();
		}
		
		/** 
		 * Sync load class.
		 * This will return nullptr if the Path is null and if its not already loaded we use the AssetManager StreamableManager to load it.
		 */
		template <typename T>
		UClass* SyncLoadClass(const TSoftClassPtr<T>& SoftClass)
		{
			if (SoftClass.IsNull()) { return nullptr; }
			if (SoftClass.IsValid()) { return SoftClass.Get(); }
			return UAssetManager::GetStreamableManager().RequestSyncLoad(SoftClass.ToSoftObjectPath())->template GetLoadedAsset<UClass>();
		}
		
		/**
		 * Use with FU_UTILS_ASYNCLOAD inside the callback to know if the UObject that requested the async load is still valid
		 */
		#define FU_UTILS_ASYNCLOAD_SELF_VALID IsValid(this)

		/**
		 * Use with FU_UTILS_ASYNCLOAD inside the callback to know if the load suceeded in a valid UObject
		 */
		#define FU_UTILS_ASYNCLOAD_RES_BOOL bIsValidLoad

		/**
		 * Use with FU_UTILS_ASYNCLOAD inside the callback to get the loaded UObject
		 */
		#define FU_UTILS_ASYNCLOAD_RES_OBJECT LoadedObject

		/**
		 * Wrapper for async requests.
		 * At the end of the async request we arent assigning the loaded object to the destination ptr if "this" is invalid.
		 * Same for the callback body.
		 * You cannot cancel this request.
		 * 
		 * Example of use with callback:
		 * @code
		 * // TSoftClassPtr<UGameplayAbility> ClimbAbilityClass;
		 * // UPROPERTY() TObjectPtr<UClass> LoadedClimbAbilityClass;
		 * FU_ASYNCLOAD(ClimbAbilityClass.ToSoftObjectPath(), UClass, LoadedClimbAbilityClass, 0,
		 * {
		 *    if (FU_UTILS_ASYNCLOAD_RES_BOOL)
		 *	   {
		 *	      GameplayAbilitySpecHandle = OwnerAbilitySystemComponent->K2_GiveAbility(LoadedClimbAbilityClass, 0, -1);
		 *	  }
		 * });
		 *  @endcode 
		 */
		#define FU_UTILS_ASYNCLOAD(SoftPath, Class, DestinationOnLoad, Priority, CallbackBody, ...) \
			{ \
				auto OnLoaded = [this, ##__VA_ARGS__](const FSoftObjectPath& Path, Class* FU_UTILS_ASYNCLOAD_RES_OBJECT) \
				{ \
					const bool FU_UTILS_ASYNCLOAD_RES_BOOL = IsValid(FU_UTILS_ASYNCLOAD_RES_OBJECT); \
					if (FU_UTILS_ASYNCLOAD_SELF_VALID) \
					{ \
						if (FU_UTILS_ASYNCLOAD_RES_BOOL) \
						{ \
							DestinationOnLoad = FU_UTILS_ASYNCLOAD_RES_OBJECT; \
						} \
						CallbackBody; \
					} \
				}; \
				FLoadAssetAsyncOptionalParams LoadAssetAsyncOptionalParams; \
				LoadAssetAsyncOptionalParams.PackagePriority = Priority; \
				SoftPath.LoadAsync(FLoadSoftObjectPathAsyncDelegate::CreateLambda([this, OnLoaded](const FSoftObjectPath& Path, UObject* LoadedObject) \
				{ \
					OnLoaded(Path, Cast<Class>(LoadedObject)); \
				}), LoadAssetAsyncOptionalParams); \
			} \

		/**
		 * Similar to FU_UTILS_ASYNCLOAD but you have to handle the assignement yourself in the callback.
		 */
		#define FU_UTILS_ASYNCLOAD_NOASSIGN(Id, SoftPath, Class, Priority, CallbackBody, ...) \
			{ \
				auto OnLoaded = [this, ##__VA_ARGS__](const FSoftObjectPath& Path, Class* FU_UTILS_ASYNCLOAD_RES_OBJECT) \
				{ \
					const bool FU_UTILS_ASYNCLOAD_RES_BOOL = IsValid(FU_UTILS_ASYNCLOAD_RES_OBJECT); \
					if (FU_UTILS_ASYNCLOAD_SELF_VALID) \
					{ \
						CallbackBody; \
					} \
				}; \
				FLoadAssetAsyncOptionalParams LoadAssetAsyncOptionalParams; \
				LoadAssetAsyncOptionalParams.PackagePriority = Priority; \
				SoftPath.LoadAsync(FLoadSoftObjectPathAsyncDelegate::CreateLambda([this, OnLoaded](const FSoftObjectPath& Path, UObject* LoadedObject) \
				{ \
					OnLoaded(Path, Cast<Class>(LoadedObject)); \
				}), LoadAssetAsyncOptionalParams); \
			} \
		
		template<std::derived_from<UObject> LoadedObjectType>
		bool SyncLoadObjects(const TArray<FSoftObjectPath>& SoftPaths, TArray<LoadedObjectType*>& LoadedObjects)
		{
			if (SoftPaths.IsEmpty()) { return false; }
			
			for (auto& SoftPath : SoftPaths)
			{
				if (!SoftPath.IsNull())
				{
					auto& NewEntry = LoadedObjects.Emplace_GetRef(nullptr);
					if (!SyncLoadObject<LoadedObjectType>(SoftPath, NewEntry))
					{
						LoadedObjects.RemoveAt(LoadedObjects.Num()-1);
						return false;
					}
				}
			}
			return true;
		}
		
		template<std::derived_from<UObject> LoadedObjectType>
		bool SyncLoadObject(const FSoftObjectPath& SoftPath, LoadedObjectType*& LoadedObject)
		{
			if (SoftPath.IsNull()) { return false; }

			auto* AM = UAssetManager::GetIfInitialized();
			if (!IsValid(AM)) { return false; }

			LoadedObject = Cast<LoadedObjectType>(AM->GetStreamableManager().LoadSynchronous(SoftPath));

			return true;
		}
	}

	
	namespace Math
	{
		FISHYUTILS_API bool IsPointInSphere(const FVector& Center, float Radius, const FVector& Point);
	}
	
	
	FISHYUTILS_API void ArrayToString(const TArray<FString>& Array, FString& OutString, const FString& Separator = ", ", const FString& Prefix = "[", const FString& Suffix = "]");
	
	/** 
	 * Convert function uses a copy.
	 * 
	 * Example:
	 * FU::Utils::ArrayToStringTemplate<FIntVector2>(MyArray, [] (FIntVector2 MyElement) { return MyElement.ToString(); }, MyArrayString);
	 */
	template<typename T>
	void ArrayToStringTemplate(const TArray<T>& Array, TFunction<FString(T)> ToStringFunc, FString& OutString, const FString& Separator = ", ", const FString& Prefix = "[", const FString& Suffix = "]")
	{
		OutString = Prefix;
		for (int32 i = 0; i < Array.Num(); i++)
		{
			OutString += ToStringFunc(Array[i]);
			if (i != Array.Num() - 1)
			{
				OutString += Separator;
			}
		}
		OutString += Suffix;
	}
	
	
	/** 
	 * Convert function uses a const ref.
	 * 
	 * Example:
	 * FU::Utils::ArrayToStringTemplateConstRef<FTransform>(MyArray, [] (const FTransform& MyElement) { return MyElement.ToString(); }, MyArrayString);
	 */
	template<typename T>
	void ArrayToStringTemplateConstRef(const TArray<T>& Array, TFunction<FString(const T&)> ToStringFunc, FString& OutString, const FString& Separator = ", ", const FString& Prefix = "[", const FString& Suffix = "]")
	{
		OutString = Prefix;
		for (int32 i = 0; i < Array.Num(); i++)
		{
			OutString += ToStringFunc(Array[i]);
			if (i != Array.Num() - 1)
			{
				OutString += Separator;
			}
		}
		OutString += Suffix;
	}
	
	/** 
	 * Convert function uses a mutable ref.
	 * 
	 * Example:
	 * FU::Utils::ArrayToStringTemplateMutableRef<FTransform>(MyArray, [] (FTransform& MyElement) { return MyElement.ToString(); }, MyArrayString);
	 */
	template<typename T>
	void ArrayToStringTemplateMutableRef(const TArray<T>& Array, TFunction<FString(T&)> ToStringFunc, FString& OutString, const FString& Separator = ", ", const FString& Prefix = "[", const FString& Suffix = "]")
	{
		OutString = Prefix;
		for (int32 i = 0; i < Array.Num(); i++)
		{
			OutString += ToStringFunc(Array[i]);
			if (i != Array.Num() - 1)
			{
				OutString += Separator;
			}
		}
		OutString += Suffix;
	}
	
	
	/** 
	 * Convert function uses a const ptr.
	 * 
	 * Example:
	 * FU::Utils::ArrayToStringTemplateConstPtr<FTransform>(MyArray, [] (const FTransform* MyElement) { return MyElement->ToString(); }, MyArrayString);
	 */
	template<typename T>
	void ArrayToStringTemplateConstPtr(const TArray<T*>& Array, TFunction<FString(const T*)> ToStringFunc, FString& OutString, const FString& Separator = ", ", const FString& Prefix = "[", const FString& Suffix = "]")
	{
		OutString = Prefix;
		for (int32 i = 0; i < Array.Num(); i++)
		{
			OutString += ToStringFunc(Array[i]);
			if (i != Array.Num() - 1)
			{
				OutString += Separator;
			}
		}
		OutString += Suffix;
	}
	
	/** 
	 * Convert function uses a mutable ptr.
	 * 
	 * Example:
	 * FU::Utils::ArrayToStringTemplateMutablePtr<FTransform>(MyArray, [] (FTransform* MyElement) { return MyElement.ToString(); }, MyArrayString);
	 */
	template<typename T>
	void ArrayToStringTemplateMutablePtr(const TArray<T*>& Array, TFunction<FString(T*)> ToStringFunc, FString& OutString, const FString& Separator = ", ", const FString& Prefix = "[", const FString& Suffix = "]")
	{
		OutString = Prefix;
		for (int32 i = 0; i < Array.Num(); i++)
		{
			OutString += ToStringFunc(Array[i]);
			if (i != Array.Num() - 1)
			{
				OutString += Separator;
			}
		}
		OutString += Suffix;
	}
	
	
	/**
	 * Copy from ModelingObjectsCreationAPI.h
	 * 
	 * Generate a N-letter GUID string that contains only hex digits,
	 * and contains at least one letter and one number. Used to create _UUID suffixes
	 * for making asset names unique, etc.
	 */
	FISHYUTILS_API FString GenerateRandomHexString(int32 NumChars = 8);
}
