// By hzFishy - 2026 - Do whatever you want with it.

#pragma once

#include "DebugRenderSceneProxy.h"
class UWidget;
class UFUDrawComponent;
class UCapsuleComponent;


namespace FU::Draw
{
	struct FISHYUTILS_API FFURectangle
	{
		FFURectangle();
		FFURectangle(FVector InCorner1, FVector InCorner2, FVector InCorner3, FVector InCorner4);
		
		FVector Corner1;
		FVector Corner2;
		FVector Corner3;
		FVector Corner4;
	};
	
	struct FISHYUTILS_API FFUPolygon
	{
		FFUPolygon();
		FFUPolygon(const TArray<FVector>& InOrderedCorners);
		
		TArray<FVector> OrderedCorners;
	};
	
	ULineBatchComponent* GetDebugLineBatcher(const UWorld* InWorld, float LifeTime, bool bDepthIsForeground);
	
	/** Be sure to make your BatchID unique across all line batches type */
	FISHYUTILS_API void ClearDrawDebugGroup(const UWorld* World, uint32 BatchID);
	
	/** Use advanced debug primitive scene proxy */
	namespace Advanced
	{
		UFUDrawComponent* GetProxyComponent(const UWorld* World);
		
		FISHYUTILS_API void ClearForId(const UWorld* World, uint32 Id);
		
		FISHYUTILS_API void ClearAll(const UWorld* World);
		
		FISHYUTILS_API void DrawDebugText(const UWorld* World, const FVector& Location, const FString& Text,
		FColor Color, float Time, float InTextSize = 1, uint8 DepthPriority = 0, uint32 Id = 0);
		FISHYUTILS_API void DrawDebugTextFrame(const UWorld* World, const FVector& Location, const FString& Text,
			FColor Color, float InTextSize = 1, uint8 DepthPriority = 0, uint32 Id = 0);
		
		FISHYUTILS_API void DrawDebugSolidLine(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation,
		FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 Id = 0);
		FISHYUTILS_API void DrawDebugSolidLineFrame(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation,
			FColor Color, float Thickness = 2, uint8 DepthPriority = 0, uint32 Id = 0);
		
		FISHYUTILS_API void DrawDebugSphere(const UWorld* World, const FVector& Location, float Radius, FColor Color, 
			float Time, float Thickness = 2, FDebugRenderSceneProxy::EDrawType InDrawTypeOverride = FDebugRenderSceneProxy::EDrawType::WireMesh, 
			uint8 DepthPriority = 0, uint32 Id = 0);
		FISHYUTILS_API void DrawDebugSphereFrame(const UWorld* World, const FVector& Location, float Radius, FColor Color, 
			float Thickness = 2, FDebugRenderSceneProxy::EDrawType InDrawTypeOverride = FDebugRenderSceneProxy::EDrawType::WireMesh, 
			uint8 DepthPriority = 0, uint32 Id = 0);
		
		FISHYUTILS_API void DrawDebugDirectionalArrow(const UWorld* World, const FVector& StartLocation,
			const FVector& EndLocation, FColor Color, float Time, float ArrowSize = 2, float Thickness = 2, 
			uint8 DepthPriority = 0, uint8 Id = 0);
		FISHYUTILS_API void DrawDebugDirectionalArrowFrame(const UWorld* World, const FVector& StartLocation,
			const FVector& EndLocation, FColor Color, float ArrowSize = 2, float Thickness = 2, uint8 DepthPriority = 0, uint8 Id = 0);
	}
	
	namespace Screen2D
	{
		FISHYUTILS_API void DrawLine(float StartScreenX, float StartScreenY, float EndScreenX, float EndScreenY, FColor Color, float Duration = -1, float LineThickness = 0.f);
		FISHYUTILS_API void DrawRect(float ScreenX, float ScreenY, float ScreenW, float ScreenH, FColor Color, float Duration = -1);
		FISHYUTILS_API void DrawWidgetBorder(const UWidget* Widget, FColor Color, float Duration = -1);
	}
	
	FISHYUTILS_API void DrawDebugSphere(const UWorld* World, const FVector& Location, float Radius, FColor Color,
		float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugSphereFrame(const UWorld* World, const FVector& Location, float Radius, FColor Color,
		float Thickness = 2, uint8 DepthPriority = 0);
	
	FISHYUTILS_API void DrawDebugSphereWithSegments(const UWorld* World, const FVector& Location, float Radius, FColor Color,
		float Time, int32 NumSegments, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugSphereWithSegmentsFrame(const UWorld* World, const FVector& Location, float Radius, FColor Color,
		int32 NumSegments, float Thickness = 2, uint8 DepthPriority = 0);
	
	
	FISHYUTILS_API void DrawDebugCircle(const UWorld* World, const FVector& Location, float Radius, const FColor& Color, 
		float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0, bool bDrawAxis = false, 
		FVector YAxis = FVector(0,1,0), FVector ZAxis = FVector(1,0,0));
	FISHYUTILS_API void DrawDebugCircleFrame(const UWorld* World, const FVector& Location, float Radius, const FColor& Color,
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0, bool bDrawAxis = false, 
		FVector YAxis = FVector(0,1,0), FVector ZAxis = FVector(1,0,0));
	
	
	FISHYUTILS_API void DrawDebugBox(const UWorld* World, const FVector& Location, const FVector& Extent,
		const FQuat& Rotation, FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugBoxFrame(const UWorld* World, const FVector& Location, const FVector& Extent,
		const FQuat& Rotation, FColor Color, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	
	FISHYUTILS_API void DrawDebugBox(const UWorld* World, const FVector& Location, float HalfSize,
		const FQuat& Rotation, FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugBoxFrame(const UWorld* World, const FVector& Location, float HalfSize,
		const FQuat& Rotation, FColor Color, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);

	
	FISHYUTILS_API void DrawDebugLine(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation,
		FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugLineFrame(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation,
		FColor Color, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	
	
	FISHYUTILS_API void DrawDebugLineWithMiddleText(const UWorld* World, float Time, const FVector& LineStartLocation,
		const FVector& LineEndLocation, FColor LineColor, const FString& Text, FColor TextColor,
		float LineThickness = 2, float FontScale = 2, uint8 LineDepthPriority = 0);
	FISHYUTILS_API void DrawDebugLineWithMiddleTextFrame(const UWorld* World, const FVector& LineStartLocation,
		const FVector& LineEndLocation, FColor LineColor, const FString& Text, FColor TextColor,
		float LineThickness = 2, float FontScale = 2, uint8 LineDepthPriority = 0);

	
	FISHYUTILS_API void DrawDebugString(const UWorld* World, const FVector& Location, const FString& Text,
		FColor Color, float Time, float FontScale = 2);
	FISHYUTILS_API void DrawDebugStringFrame(const UWorld* World, const FVector& Location, const FString& Text,
		FColor Color, float FontScale = 2);

	
	FISHYUTILS_API void DrawDebugDirectionalArrow(const UWorld* World, const FVector& StartLocation,
		const FVector& ScaledDirection, FColor Color, float Time,
		float ArrowSize = 2, float Thickness = 2, uint8 DepthPriority = 0);
	FISHYUTILS_API void DrawDebugDirectionalArrowFrame(const UWorld* World, const FVector& StartLocation,
		const FVector& ScaledDirection, FColor Color,
		float ArrowSize = 2, float Thickness = 2, uint8 DepthPriority = 0);

	FISHYUTILS_API void DrawDebugDirectionalArrowWithMiddleText(const UWorld* World, const FVector& StartLocation,
		const FVector& ScaledDirection, FColor LineColor, const FString& Text, FColor TextColor, float Time,
		float ArrowSize = 2, float Thickness = 2, float FontScale = 2, uint8 DepthPriority = 0);
	FISHYUTILS_API void DrawDebugDirectionalArrowWithMiddleTextFrame(const UWorld* World, const FVector& StartLocation,
		const FVector& ScaledDirection, FColor LineColor, const FString& Text, FColor TextColor,
		float ArrowSize = 2, float Thickness = 2, float FontScale = 2, uint8 DepthPriority = 0);

	
	/* For more control and precision see FFUOrientedBox */
	FISHYUTILS_API void DrawDebugActorBounds(const UWorld* World, const AActor* Actor, bool bOnlyCollidingComponents,
		FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0);
	FISHYUTILS_API void DrawDebugActorBoundsFrame(const UWorld* World, const AActor* Actor, bool bOnlyCollidingComponents,
		FColor Color, float Thickness = 2, uint8 DepthPriority = 0);

	
	FISHYUTILS_API void DrawDebugCapsule(const UWorld* World, const FVector& Location, const FQuat& Rotation,
		float Radius, float HalfHeight, FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugCapsuleFrame(const UWorld* World, const FVector& Location, const FQuat& Rotation,
		float Radius, float HalfHeight, FColor Color, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	
	FISHYUTILS_API void DrawDebugCapsule(const UWorld* World, const UCapsuleComponent* CapsuleComponent,
		FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugCapsuleFrame(const UWorld* World, const UCapsuleComponent* CapsuleComponent,
		FColor Color, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);

	
	FISHYUTILS_API void DrawDebugBodyInstance(const UWorld* World, const FBodyInstance& BodyInstance, FColor Color,
		float Time, float Thickness = 2, uint8 DepthPriority = 0);
	FISHYUTILS_API void DrawDebugBodyInstanceFrame(const UWorld* World, const FBodyInstance& BodyInstance, FColor Color,
		float Thickness = 2, uint8 DepthPriority = 0);

	
	FISHYUTILS_API void DrawDebugPlane(const UWorld* World, const FVector& Location,
		const FVector2D& Extents, FColor Color, float Time, uint8 DepthPriority = 0, bool bDrawNormal = false,
		FColor NormalColor = FColor::White, float NormalArrowSize = 8,  uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugPlaneFrame(const UWorld* World, const FVector& Location,
		const FVector2D& Extents, FColor Color, uint8 DepthPriority = 0, bool bDrawNormal = false,
		FColor NormalColor = FColor::White, float NormalArrowSize = 8,  uint32 BatchID = 0);
	
	FISHYUTILS_API void DrawDebugPlane(const UWorld* World, const FVector& Location,
		float Extents, FColor Color, float Time, uint8 DepthPriority = 0, bool bDrawNormal = false,
		FColor NormalColor = FColor::White, float NormalArrowSize = 8,  uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugPlaneFrame(const UWorld* World, const FVector& Location,
		float Extents, FColor Color, uint8 DepthPriority = 0, bool bDrawNormal = false,
		FColor NormalColor = FColor::White, float NormalArrowSize = 8,  uint32 BatchID = 0);


	FISHYUTILS_API void DrawDebugPoint(const UWorld* World, const FVector& Position, float Size, FColor Color,
		float Time, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugPointFrame(const UWorld* World, const FVector& Position, float Size, FColor Color,
		uint8 DepthPriority = 0, uint32 BatchID = 0);
	
	
	/**
	 * Fine in most cases, for very precise draw see FFUOrientedBox.
	 * This is different then DrawDebugCollisionShape because we aren't using a precise FCollisionShape.
	 */
	FISHYUTILS_API void DrawDebugPrimitiveComponent(const UWorld* World, const UPrimitiveComponent* PrimitiveComponent,
		FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0);
	FISHYUTILS_API void DrawDebugPrimitiveComponentFrame(const UWorld* World, const UPrimitiveComponent* PrimitiveComponent,
		FColor Color, float Thickness = 2, uint8 DepthPriority = 0);

	
	FISHYUTILS_API void DrawDebugCollisionShape(const UWorld* World, const FVector& Location, const FQuat& Rotation,
		const FCollisionShape& Shape, FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0);
	FISHYUTILS_API void DrawDebugCollisionShapeFrame(const UWorld* World, const FVector& Location, const FQuat& Rotation,
		const FCollisionShape& Shape, FColor Color, float Thickness = 2, uint8 DepthPriority = 0);

	
	/* For each primitive component draw an oriented box */
	FISHYUTILS_API void DrawDebugOrientedActorPrimitiveComponents(const UWorld* World, const AActor* Actor,
		FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0, TArray<UClass*>* IgnoredClasses = nullptr);
	FISHYUTILS_API void DrawDebugOrientedActorPrimitiveComponentsFrame(const UWorld* World, const AActor* Actor,
		FColor Color, float Thickness = 2, uint8 DepthPriority = 0, TArray<UClass*>* IgnoredClasses = nullptr);
	
	
	FISHYUTILS_API void DrawDebugRectangle(const UWorld* World, const FFURectangle& Rectangle, FColor Color, float Time, 
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugRectangleFrame(const UWorld* World, const FFURectangle& Rectangle, FColor Color, 
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	
	FISHYUTILS_API void DrawDebugRectangles(const UWorld* World, const TArray<FFURectangle>& Rectangles, FColor Color, float Time, 
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugRectanglesFrame(const UWorld* World, const TArray<FFURectangle>& Rectangles, FColor Color, 
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	
	FISHYUTILS_API void DrawDebugPolygon(const UWorld* World, const FFUPolygon& Polygon, FColor Color, float Time, 
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugPolygonFrame(const UWorld* World, const FFUPolygon& Polygon, FColor Color, 
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	
	FISHYUTILS_API void DrawDebugPolygons(const UWorld* World, const TArray<FFUPolygon>& Polygons, FColor Color, float Time, 
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugPolygonsFrame(const UWorld* World, const TArray<FFUPolygon>& Polygons, FColor Color, 
		float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	
	FISHYUTILS_API void DrawDebugSweptSphere(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation, 
		float Radius, FColor Color, float Time, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
	FISHYUTILS_API void DrawDebugSweptSphereFrame(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation, 
		float Radius, FColor Color, float Thickness = 2, uint8 DepthPriority = 0, uint32 BatchID = 0);
}
