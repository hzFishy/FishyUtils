// By hzFishy - 2026 - Do whatever you want with it.


#include "Draw/FUDraw.h"
#include "CanvasItem.h"
#include "EngineUtils.h"
#include "Asserts/FUAsserts.h"
#include "Blueprint/SlateBlueprintLibrary.h"
#include "Components/BillboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/LineBatchComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/Widget.h"
#include "Draw/FUCanvasDraw.h"
#include "Draw/FUDrawProxy.h"
#include "Utility/FUOrientedBox.h"


FU::Draw::FFURectangle::FFURectangle(): 
	Corner1(FVector::ZeroVector), 
	Corner2(FVector::ZeroVector), 
	Corner3(FVector::ZeroVector), 
	Corner4(FVector::ZeroVector)
{}

FU::Draw::FFURectangle::FFURectangle(FVector InCorner1, FVector InCorner2, FVector InCorner3, FVector InCorner4): 
	Corner1(InCorner1), 
	Corner2(InCorner2), 
	Corner3(InCorner3), 
	Corner4(InCorner4)
{}

FU::Draw::FFUPolygon::FFUPolygon()
{}

FU::Draw::FFUPolygon::FFUPolygon(const TArray<FVector>& InOrderedCorners): 
	OrderedCorners(InOrderedCorners)
{}

ULineBatchComponent* FU::Draw::GetDebugLineBatcher(const UWorld* InWorld, float LifeTime, bool bDepthIsForeground)
{
	if (InWorld)
	{
		if (LifeTime > 0 || LifeTime == -1)
		{
			return bDepthIsForeground ? InWorld->GetLineBatcher(UWorld::ELineBatcherType::ForegroundPersistent) : InWorld->GetLineBatcher(UWorld::ELineBatcherType::WorldPersistent);
		}
		else
		{
			return bDepthIsForeground ? InWorld->GetLineBatcher(UWorld::ELineBatcherType::Foreground) : InWorld->GetLineBatcher(UWorld::ELineBatcherType::World);
		}
	}
	
	return nullptr;
}

void FU::Draw::ClearDrawDebugGroup(const UWorld* World, uint32 BatchID)
{
	World->GetLineBatcher(UWorld::ELineBatcherType::ForegroundPersistent)->ClearBatch(BatchID);
	World->GetLineBatcher(UWorld::ELineBatcherType::WorldPersistent)->ClearBatch(BatchID);
	World->GetLineBatcher(UWorld::ELineBatcherType::Foreground)->ClearBatch(BatchID);
	World->GetLineBatcher(UWorld::ELineBatcherType::World)->ClearBatch(BatchID);
}

void FU::Draw::Screen2D::DrawLine(float StartScreenX, float StartScreenY, float EndScreenX, float EndScreenY, FColor Color, float Duration, float LineThickness)
{
	FCanvasLineItem LineItem(FVector2D(StartScreenX, StartScreenY), FVector2D(EndScreenX, EndScreenY));
	LineItem.SetColor(Color);
	LineItem.LineThickness = LineThickness;
	FFUCanvasDrawService::AppendDrawItem(LineItem, Duration);
}

void FU::Draw::Screen2D::DrawRect(float ScreenX, float ScreenY, float ScreenW, float ScreenH, FColor Color, float Duration)
{
	FCanvasTileItem TileItem(FVector2D(ScreenX, ScreenY), GWhiteTexture, FVector2D(ScreenW, ScreenH), Color);
	TileItem.BlendMode = SE_BLEND_Translucent;
	FFUCanvasDrawService::AppendDrawItem(TileItem, Duration);
}

void FU::Draw::Screen2D::DrawWidgetBorder(const UWidget* Widget, FColor Color, float Duration)
{
	const auto& WidgetGeometry = Widget->GetCachedGeometry();
	
	FVector2D WidgetSize = WidgetGeometry.GetAbsoluteSize();
	
	// here we get the Top Left pixel position
	FVector2D WidgetPixelPosition = FVector2D(-1, -1);
	FVector2D WidgetViewportPosition = FVector2D(-1, -1);
	USlateBlueprintLibrary::LocalToViewport(Widget->GetWorld(), WidgetGeometry, FVector2D(0, 0), WidgetPixelPosition, WidgetViewportPosition);
	
	FCanvasTileItem TileItem(WidgetPixelPosition, GWhiteTexture, WidgetSize, Color);
	TileItem.BlendMode = SE_BLEND_Translucent;
	FFUCanvasDrawService::AppendDrawItem(TileItem, Duration);
}


UFUDrawComponent* FU::Draw::Advanced::GetProxyComponent(const UWorld* World)
{
	// find
	for (TActorIterator<AFUDrawProxyActor> It(World); It; ++It)
	{
		AFUDrawProxyActor* Actor = *It;
		return Actor->DrawComponent.Get();
	}
	
	FString RayTracingModeString;
	GConfig->GetString(FPlatformProperties::GetRuntimeSettingsClassName(), TEXT("RayTracingMode"), RayTracingModeString, GEngineIni);
	
	if (!ensureMsgf(!RayTracingModeString.Equals(TEXT("Disabled"), ESearchCase::IgnoreCase), TEXT("Platform RayTracingMode is Disabled, this causes crashes when using FU::Draw::Advanced")))
	{
		return nullptr;
	}
	
	// create
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.bNoFail = true;
#if WITH_EDITOR
	SpawnParameters.bHideFromSceneOutliner = true;
#endif
	
	auto* MutableWorld = const_cast<UWorld*>(World);
	auto* ProxyActor = MutableWorld->SpawnActor<AFUDrawProxyActor>(SpawnParameters);
	return ProxyActor->DrawComponent.Get();
}

void FU::Draw::Advanced::ClearForId(const UWorld* World, uint32 Id)
{
	if (auto* DrawProxy = GetProxyComponent(World))
	{
		DrawProxy->ClearForId(Id);
	}
}

void FU::Draw::Advanced::ClearAll(const UWorld* World)
{
	if (auto* DrawProxy = GetProxyComponent(World))
	{
		DrawProxy->ClearAll();
	}
}

void FU::Draw::Advanced::DrawDebugText(const UWorld* World, const FVector& Location, const FString& Text,
	FColor Color, float Time, float InTextSize, uint8 DepthPriority, uint32 Id)
{
	if (auto* DrawProxy = GetProxyComponent(World))
	{
		DrawProxy->DrawDebugText(Location, Text, Color, Time, InTextSize, DepthPriority, Id);
	}
}
void FU::Draw::Advanced::DrawDebugTextFrame(const UWorld* World, const FVector& Location, const FString& Text,
	FColor Color, float InTextSize, uint8 DepthPriority, uint32 Id)
{
	FU::Draw::Advanced::DrawDebugText(World, Location, Text, Color, 0, InTextSize, DepthPriority, Id);
}

void FU::Draw::Advanced::DrawDebugSolidLine(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation,
	FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 Id)
{
	if (auto* DrawProxy = GetProxyComponent(World))
	{
		DrawProxy->DrawDebugSolidLine(StartLocation, EndLocation, Color, Time, Thickness, DepthPriority, Id);
	}
}
void FU::Draw::Advanced::DrawDebugSolidLineFrame(const UWorld* World, const FVector& StartLocation,
	const FVector& EndLocation, FColor Color, float Thickness, uint8 DepthPriority, uint32 Id)
{
	FU::Draw::Advanced::DrawDebugSolidLine(World, StartLocation, EndLocation, Color, 0, Thickness, DepthPriority, Id);
}

void FU::Draw::Advanced::DrawDebugSphere(const UWorld* World, const FVector& Location, float Radius, FColor Color,
	float Time, float Thickness, FDebugRenderSceneProxy::EDrawType InDrawTypeOverride, uint8 DepthPriority, uint32 Id)
{
	if (auto* DrawProxy = GetProxyComponent(World))
	{
		DrawProxy->DrawDebugSphere(Location, Radius, Color, Time, Thickness, InDrawTypeOverride, DepthPriority, Id);
	}
}

void FU::Draw::Advanced::DrawDebugSphereFrame(const UWorld* World, const FVector& Location, float Radius, FColor Color,
	float Thickness, FDebugRenderSceneProxy::EDrawType InDrawTypeOverride, uint8 DepthPriority, uint32 Id)
{
	FU::Draw::Advanced::DrawDebugSphere(World, Location, Radius, Color, 0, Thickness, InDrawTypeOverride, DepthPriority, Id);
}

void FU::Draw::Advanced::DrawDebugDirectionalArrow(const UWorld* World, const FVector& StartLocation,
	const FVector& EndLocation, FColor Color, float Time, float ArrowSize, float Thickness, uint8 DepthPriority, uint8 Id)
{
	if (auto* DrawProxy = GetProxyComponent(World))
	{
		DrawProxy->DrawDebugDirectionalArrow(StartLocation, EndLocation, Color, Time, ArrowSize, Thickness, DepthPriority, Id);
	}
}
void FU::Draw::Advanced::DrawDebugDirectionalArrowFrame(const UWorld* World, const FVector& StartLocation,
	const FVector& EndLocation, FColor Color, float ArrowSize, float Thickness, uint8 DepthPriority, uint8 Id)
{
	FU::Draw::Advanced::DrawDebugDirectionalArrow(World, StartLocation, EndLocation, Color, 0, ArrowSize, 
		Thickness, DepthPriority, Id);
}


void FU::Draw::DrawDebugSphere(const UWorld* World, const FVector& Location, float Radius, FColor Color, float Time,
	float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugSphereWithSegments(World, Location, Radius, Color, Time, 10, Thickness, DepthPriority, BatchID);
}
void FU::Draw::DrawDebugSphereFrame(const UWorld* World, const FVector& Location, float Radius, FColor Color,
	float Thickness, uint8 DepthPriority)
{
	FU::Draw::DrawDebugSphereWithSegmentsFrame(World, Location, Radius, Color, 10, Thickness, DepthPriority);
}

void FU::Draw::DrawDebugSphereWithSegments(const UWorld* World, const FVector& Location, float Radius, FColor Color, float Time, int32 NumSegments, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, (DepthPriority == SDPG_Foreground)))
	{
		LineBatcher->DrawSphere(Location, Radius, NumSegments, Color, Time, DepthPriority, Thickness, BatchID);
	}
}

void FU::Draw::DrawDebugSphereWithSegmentsFrame(const UWorld* World, const FVector& Location, float Radius, FColor Color, int32 NumSegments, float Thickness, uint8 DepthPriority)
{
	FU::Draw::DrawDebugSphereWithSegments(World, Location, Radius, Color, 0, NumSegments, Thickness, DepthPriority);
}


void FU::Draw::DrawDebugCircle(const UWorld* World, const FVector& Location, float Radius, const FColor& Color, 
	float Time, float Thickness, uint8 DepthPriority, uint32 BatchID, bool bDrawAxis, FVector YAxis, FVector ZAxis)
{
	FMatrix TransformMatrix;
	TransformMatrix.SetOrigin(Location);
	TransformMatrix.SetAxis(0, FVector(1,0,0));
	TransformMatrix.SetAxis(1, YAxis);
	TransformMatrix.SetAxis(2, ZAxis);
	
	int32 Segments = 20;
	
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, (DepthPriority == SDPG_Foreground)))
	{
		// Need at least 4 segments
		Segments = FMath::Max(Segments, 4);
		const float AngleStep = 2.f * UE_PI / float(Segments);

		const FVector Center = TransformMatrix.GetOrigin();
		const FVector AxisY = TransformMatrix.GetScaledAxis(EAxis::Y);
		const FVector AxisZ = TransformMatrix.GetScaledAxis(EAxis::Z);

		TArray<FBatchedLine> Lines;
		Lines.Reserve(Segments);
		
		float Angle = 0.f;
		while (Segments--)
		{
			const FVector Vertex1 = Center + Radius * (AxisY * FMath::Cos(Angle) + AxisZ * FMath::Sin(Angle));
			Angle += AngleStep;
			const FVector Vertex2 = Center + Radius * (AxisY * FMath::Cos(Angle) + AxisZ * FMath::Sin(Angle));
			Lines.Add(FBatchedLine(Vertex1, Vertex2, Color, Time, Thickness, DepthPriority, BatchID));
		}
		
		if (bDrawAxis)
		{
			Lines.Add(FBatchedLine(Center - Radius * AxisY, Center + Radius * AxisY, Color, Time, Thickness, DepthPriority, BatchID));
			Lines.Add(FBatchedLine(Center - Radius * AxisZ, Center + Radius * AxisZ, Color, Time, Thickness, DepthPriority, BatchID));
		}
		
		LineBatcher->DrawLines(Lines);
	}
}
void FU::Draw::DrawDebugCircleFrame(const UWorld* World, const FVector& Location, float Radius, const FColor& Color, 
	float Thickness, uint8 DepthPriority, uint32 BatchID, bool bDrawAxis, FVector YAxis, FVector ZAxis)
{
	FU::Draw::DrawDebugCircle(World, Location, Radius, Color, 0, Thickness, DepthPriority, BatchID, bDrawAxis, YAxis, ZAxis);
}


void FU::Draw::DrawDebugBox(const UWorld* World, const FVector& Location, const FVector& Extent,
	const FQuat& Rotation, FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, (DepthPriority == SDPG_Foreground)))
	{
		LineBatcher->DrawBox(Location, Extent, Rotation, Color, Time, DepthPriority, Thickness, BatchID);
	}
}
void FU::Draw::DrawDebugBoxFrame(const UWorld* World, const FVector& Location, const FVector& Extent,
	const FQuat& Rotation, FColor Color, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugBox(World, Location, Extent, Rotation, Color, 0, Thickness, DepthPriority, BatchID);
}

void FU::Draw::DrawDebugBox(const UWorld* World, const FVector& Location, float HalfSize, const FQuat& Rotation,
	FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugBox(World, Location, FVector(HalfSize), Rotation, Color, Time, DepthPriority, Thickness, BatchID);
}
void FU::Draw::DrawDebugBoxFrame(const UWorld* World, const FVector& Location, float HalfSize, const FQuat& Rotation,
	FColor Color, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugBox(World, Location, HalfSize, Rotation, Color, 0, Thickness, DepthPriority, BatchID);
}


void FU::Draw::DrawDebugLine(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation,
	FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	// For some reasons if you try to draw debug an arrow/line with a depth priority above 1 for more than a frame (Time > 0) it will only be drawn for a single frame
	// As a temporary fix we reset the DepthPriority to 0 so the drawing lasts as much as requested 
	const bool bDetectTimeDepthBug = DepthPriority > 0 && Time > 0;
	if (bDetectTimeDepthBug)
	{
		DepthPriority = 0;
	}
	
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, (DepthPriority == SDPG_Foreground)))
	{
		LineBatcher->DrawLine(StartLocation, EndLocation, Color, DepthPriority, Thickness, Time, BatchID);
	}
}
void FU::Draw::DrawDebugLineFrame(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation,
	FColor Color, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugLine(World, StartLocation, EndLocation, Color, 0, Thickness, DepthPriority, BatchID);
}


void FU::Draw::DrawDebugLineWithMiddleText(const UWorld* World, float Time, const FVector& LineStartLocation,
	const FVector& LineEndLocation, FColor LineColor, const FString& Text, FColor TextColor, float LineThickness,
	float FontScale, uint8 LineDepthPriority)
{
	FU::Draw::DrawDebugLine(World, LineStartLocation, LineEndLocation, LineColor, Time, LineThickness, LineDepthPriority);

	const FVector MiddleLocation = LineStartLocation + (LineEndLocation - LineStartLocation)/2;
	FU::Draw::DrawDebugString(World, MiddleLocation, Text, TextColor, Time, FontScale);
}
void FU::Draw::DrawDebugLineWithMiddleTextFrame(const UWorld* World, const FVector& LineStartLocation,
	const FVector& LineEndLocation, FColor LineColor, const FString& Text, FColor TextColor, float LineThickness,
	float FontScale, uint8 LineDepthPriority)
{
	FU::Draw::DrawDebugLineWithMiddleText(World, 0, LineStartLocation, LineEndLocation, LineColor, Text, TextColor, LineThickness, FontScale, LineDepthPriority);
}


void FU::Draw::DrawDebugString(const UWorld* World, const FVector& Location, const FString& Text,
	FColor Color, float Time, float FontScale)
{
	DrawDebugString(World, Location, Text, nullptr, Color, Time, true, FontScale);
}
void FU::Draw::DrawDebugStringFrame(const UWorld* World, const FVector& Location, const FString& Text,
	FColor Color, float FontScale)
{
	FU::Draw::DrawDebugString(World, Location, Text, Color, 0, FontScale);
}


void FU::Draw::DrawDebugDirectionalArrow(const UWorld* World, const FVector& StartLocation,
	const FVector& ScaledDirection, FColor Color, float Time, float ArrowSize, float Thickness, uint8 DepthPriority)
{
	const FVector EndLocation = StartLocation + ScaledDirection;

	// For some reasons if you try to draw debug an arrow/line with a depth priority above 1 for more than a frame (Time > 0) it will only be drawn for a single frame
	// As a temporary fix we reset the DepthPriority to 0 so the drawing lasts as much as requested 
	const bool bDetectTimeDepthBug = DepthPriority > 0 && Time > 0;
	if (bDetectTimeDepthBug)
	{
		DepthPriority = 0;
	}
	
	DrawDebugDirectionalArrow(World, StartLocation, EndLocation, ArrowSize, Color, false, Time, DepthPriority, Thickness);
}
void FU::Draw::DrawDebugDirectionalArrowFrame(const UWorld* World, const FVector& StartLocation,
	const FVector& ScaledDirection, FColor Color, float ArrowSize, float Thickness, uint8 DepthPriority)
{
	FU::Draw::DrawDebugDirectionalArrow(World, StartLocation, ScaledDirection, Color, 0, ArrowSize, Thickness, DepthPriority);
}

void FU::Draw::DrawDebugDirectionalArrowWithMiddleText(const UWorld* World, const FVector& StartLocation,
	const FVector& ScaledDirection, FColor LineColor, const FString& Text, FColor TextColor, float Time,
	float ArrowSize, float Thickness, float FontScale, uint8 DepthPriority)
{
	FU::Draw::DrawDebugDirectionalArrow(World, StartLocation, ScaledDirection, LineColor, Time, ArrowSize, Thickness, DepthPriority);

	const FVector MiddleLocation = StartLocation + ScaledDirection/2;
	FU::Draw::DrawDebugString(World, MiddleLocation, Text, TextColor, Time, FontScale);
}

void FU::Draw::DrawDebugDirectionalArrowWithMiddleTextFrame(const UWorld* World, const FVector& StartLocation,
	const FVector& ScaledDirection, FColor LineColor, const FString& Text, FColor TextColor,
	float ArrowSize, float Thickness, float FontScale, uint8 DepthPriority)
{
	FU::Draw::DrawDebugDirectionalArrowWithMiddleText(World, StartLocation, ScaledDirection, LineColor, Text, TextColor, 0, ArrowSize, Thickness, FontScale, DepthPriority);
}


void FU::Draw::DrawDebugActorBounds(const UWorld* World, const AActor* Actor, bool bOnlyCollidingComponents,
	FColor Color, float Time, float Thickness, uint8 DepthPriority)
{
	FVector BoxOrigin;
	FVector BoxExtent;
	Actor->GetActorBounds(bOnlyCollidingComponents, BoxOrigin, BoxExtent, false);

	FU::Draw::DrawDebugBox(World, BoxOrigin, BoxExtent, Actor->GetActorRotation().Quaternion(), Color, Time, Thickness, DepthPriority);
}
void FU::Draw::DrawDebugActorBoundsFrame(const UWorld* World, const AActor* Actor, bool bOnlyCollidingComponents,
	FColor Color, float Thickness, uint8 DepthPriority)
{
	FU::Draw::DrawDebugActorBounds(World, Actor, bOnlyCollidingComponents, Color, 0, Thickness, DepthPriority);
}


void FU::Draw::DrawDebugCapsule(const UWorld* World, const FVector& Location, const FQuat& Rotation,
	float Radius, float HalfHeight, FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, (DepthPriority == SDPG_Foreground)))
	{
		LineBatcher->DrawCapsule(Location, HalfHeight, Radius, Rotation, Color, Time, DepthPriority, Thickness, BatchID);
	}
}
void FU::Draw::DrawDebugCapsuleFrame(const UWorld* World, const FVector& Location, const FQuat& Rotation,
	float Radius, float HalfHeight, FColor Color, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugCapsule(World, Location, Rotation, Radius, HalfHeight, Color, 0, Thickness, DepthPriority, BatchID);
}

void FU::Draw::DrawDebugCapsule(const UWorld* World, const UCapsuleComponent* CapsuleComponent, FColor Color,
	float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugCapsule(
		World, 
		CapsuleComponent->GetComponentLocation(), CapsuleComponent->GetComponentRotation().Quaternion(), 
		CapsuleComponent->GetScaledCapsuleRadius(), CapsuleComponent->GetScaledCapsuleHalfHeight(), 
		Color, Time, 
		Thickness, DepthPriority, BatchID
	);
}
void FU::Draw::DrawDebugCapsuleFrame(const UWorld* World, const UCapsuleComponent* CapsuleComponent, FColor Color,
	float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugCapsule(World, CapsuleComponent, Color,  0, Thickness, DepthPriority, BatchID);
}


void FU::Draw::DrawDebugBodyInstance(const UWorld* World, const FBodyInstance& BodyInstance, FColor Color,
	float Time, float Thickness, uint8 DepthPriority)
{
	const FBox BoxBounds = BodyInstance.GetBodyBounds();
	const FBox LocalBoxBounds = BodyInstance.GetBodyBoundsLocal();
	
	FU::Draw::DrawDebugBox(
		World,
		BoxBounds.GetCenter(),
		LocalBoxBounds.GetExtent(),
		BodyInstance.GetUnrealWorldTransform().GetRotation(),
		Color,
		Time,
		Thickness, DepthPriority
	);
}
void FU::Draw::DrawDebugBodyInstanceFrame(const UWorld* World, const FBodyInstance& BodyInstance, FColor Color,
	float Thickness, uint8 DepthPriority)
{
	FU::Draw::DrawDebugBodyInstance(World, BodyInstance, Color, 0, Thickness, DepthPriority);
}


void FU::Draw::DrawDebugPlane(const UWorld* World, const FVector& Location, const FVector2D& Extents,
	FColor Color, float Time, uint8 DepthPriority, bool bDrawNormal, FColor NormalColor, float NormalArrowSize,  uint32 BatchID)
{
	// main code copied from engine DrawDebugSolidPlane

	FPlane Plane = FPlane(0, 0, 1, Location.Z);
	
	const FVector ClosestPtOnPlane = Location - Plane.PlaneDot(Location) * Plane;

	FVector U, V;
	Plane.FindBestAxisVectors(U, V);
	U *= Extents.Y;
	V *= Extents.X;

	TArray<FVector> Verts;
	Verts.AddUninitialized(4);
	Verts[0] = ClosestPtOnPlane + U + V;
	Verts[1] = ClosestPtOnPlane - U + V;
	Verts[2] = ClosestPtOnPlane + U - V;
	Verts[3] = ClosestPtOnPlane - U - V;

	TArray<int32> Indices;
	Indices.AddUninitialized(6);
	Indices[0] = 0; Indices[1] = 2; Indices[2] = 1;
	Indices[3] = 1; Indices[4] = 2; Indices[5] = 3;
	
	// plane quad
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, false))
	{
		LineBatcher->DrawMesh(Verts, Indices, Color, DepthPriority, Time, BatchID);
	}
	
	// arrow indicating normal
	if (bDrawNormal)
	{
		DrawDebugDirectionalArrow(
			World,
			ClosestPtOnPlane, ClosestPtOnPlane + Plane * 16.f,
			NormalArrowSize,
			NormalColor,
			false, Time,
			DepthPriority
		);
	}
}
void FU::Draw::DrawDebugPlaneFrame(const UWorld* World, const FVector& Location,
	const FVector2D& Extents, FColor Color, uint8 DepthPriority, bool bDrawNormal, FColor NormalColor, float NormalArrowSize,  uint32 BatchID)
{
	FU::Draw::DrawDebugPlane(World, Location, Extents, Color, 0, DepthPriority, bDrawNormal, NormalColor, NormalArrowSize, BatchID);
}

void FU::Draw::DrawDebugPlane(const UWorld* World, const FVector& Location, float Extents,
	FColor Color, float Time, uint8 DepthPriority, bool bDrawNormal, FColor NormalColor, float NormalArrowSize,  uint32 BatchID)
{
	FU::Draw::DrawDebugPlane(World, Location, FVector2D(Extents, Extents), Color, Time, DepthPriority, bDrawNormal, NormalColor, NormalArrowSize, BatchID);
}
void FU::Draw::DrawDebugPlaneFrame(const UWorld* World, const FVector& Location, float Extents,
	FColor Color, uint8 DepthPriority, bool bDrawNormal, FColor NormalColor, float NormalArrowSize,  uint32 BatchID)
{
	FU::Draw::DrawDebugPlane(World, Location, Extents, Color, 0, DepthPriority, bDrawNormal, NormalColor, NormalArrowSize, BatchID);
}


void FU::Draw::DrawDebugPoint(const UWorld* World, const FVector& Position, float Size, FColor Color,
	float Time, uint8 DepthPriority, uint32 BatchID)
{
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, (DepthPriority == SDPG_Foreground)))
	{
		LineBatcher->DrawPoint(Position, Color, Size, DepthPriority, Time, BatchID);
	}
}
void FU::Draw::DrawDebugPointFrame(const UWorld* World, const FVector& Position, float Size, FColor Color,
	uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugPoint(World, Position, Size, Color, 0, DepthPriority, BatchID);
}


void FU::Draw::DrawDebugPrimitiveComponent(const UWorld* World, const UPrimitiveComponent* PrimitiveComponent,
	FColor Color, float Time, float Thickness, uint8 DepthPriority)
{
	if (!IsValid(PrimitiveComponent)) { return; }

	FBoxSphereBounds Bounds = PrimitiveComponent->CalcBounds(FTransform::Identity);
	FU::Draw::DrawDebugBox(
		World,
		// TODO: not working with rotation
		PrimitiveComponent->GetComponentLocation() + (Bounds.Origin * PrimitiveComponent->GetComponentScale()),
		Bounds.BoxExtent,
		PrimitiveComponent->GetComponentRotation().Quaternion(),
		Color, Time,
		Thickness, DepthPriority
	);
	return;
}
void FU::Draw::DrawDebugPrimitiveComponentFrame(const UWorld* World, const UPrimitiveComponent* PrimitiveComponent,
	FColor Color, float Thickness, uint8 DepthPriority)
{
	FU::Draw::DrawDebugPrimitiveComponent(World, PrimitiveComponent, Color, 0, Thickness, DepthPriority);
}


void FU::Draw::DrawDebugCollisionShape(const UWorld* World, const FVector& Location, const FQuat& Rotation,
	const FCollisionShape& Shape, FColor Color, float Time, float Thickness, uint8 DepthPriority)
{
	if (Shape.IsSphere())
	{
		FU::Draw::DrawDebugSphere(World, Location, Shape.GetSphereRadius(), Color, Time, Thickness, DepthPriority);
	}
	else if (Shape.IsCapsule())
	{
		FU::Draw::DrawDebugCapsule(World, Location, Rotation, Shape.GetCapsuleRadius(), Shape.GetCapsuleHalfHeight(), Color, Time, Thickness, DepthPriority);
	}
	else if (Shape.IsBox())
	{
		FU::Draw::DrawDebugBox(World, Location, Shape.GetExtent(), Rotation, Color, Time, Thickness, DepthPriority);
	}
}
void FU::Draw::DrawDebugCollisionShapeFrame(const UWorld* World, const FVector& Location, const FQuat& Rotation,
	const FCollisionShape& Shape, FColor Color, float Thickness, uint8 DepthPriority)
{
	FU::Draw::DrawDebugCollisionShape(World, Location, Rotation, Shape, Color, 0, Thickness, DepthPriority);
}


void FU::Draw::DrawDebugOrientedActorPrimitiveComponents(const UWorld* World, const AActor* Actor, FColor Color,
	float Time, float Thickness, uint8 DepthPriority, TArray<UClass*>* IgnoredClasses)
{
	if (!IgnoredClasses)
	{
		IgnoredClasses = new TArray<UClass*>();
	}

	IgnoredClasses->Add(UBillboardComponent::StaticClass());
	IgnoredClasses->Add(UTextRenderComponent::StaticClass());
	
	Actor->ForEachComponent<UPrimitiveComponent>(false, [&](const UPrimitiveComponent* InPrimComp)
	{
		for (auto& IgnoredClass : *IgnoredClasses)
		{
			if (InPrimComp->GetClass()->IsChildOf(IgnoredClass)) { return; }
		}
		
		FU::Utils::FFUOrientedBox OrientedBox(InPrimComp);
		OrientedBox.DrawDebug(World, Color, Time, Thickness, DepthPriority);
	});
}

void FU::Draw::DrawDebugOrientedActorPrimitiveComponentsFrame(const UWorld* World, const AActor* Actor, FColor Color,
	float Thickness, uint8 DepthPriority, TArray<UClass*>* IgnoredClasses)
{
	FU::Draw::DrawDebugOrientedActorPrimitiveComponents(World, Actor, Color, 0, Thickness, DepthPriority, IgnoredClasses);
}

void FU::Draw::DrawDebugRectangle(const UWorld* World, const FFURectangle& Rectangle, FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, (DepthPriority == SDPG_Foreground)))
	{
		LineBatcher->DrawLine(Rectangle.Corner1, Rectangle.Corner2, Color, DepthPriority, Thickness, Time, BatchID);
		LineBatcher->DrawLine(Rectangle.Corner2, Rectangle.Corner3, Color, DepthPriority, Thickness, Time, BatchID);
		LineBatcher->DrawLine(Rectangle.Corner3, Rectangle.Corner4, Color, DepthPriority, Thickness, Time, BatchID);
		LineBatcher->DrawLine(Rectangle.Corner4, Rectangle.Corner1, Color, DepthPriority, Thickness, Time, BatchID);
	}
}

void FU::Draw::DrawDebugRectangleFrame(const UWorld* World, const FFURectangle& Rectangle, FColor Color, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugRectangle(World, Rectangle, Color, 0, Thickness, DepthPriority, BatchID);
}

void FU::Draw::DrawDebugRectangles(const UWorld* World, const TArray<FFURectangle>& Rectangles, FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	for (auto& Rectangle : Rectangles)
	{
		FU::Draw::DrawDebugRectangle(World, Rectangle, Color, Time, Thickness, DepthPriority, BatchID);
	}
}

void FU::Draw::DrawDebugRectanglesFrame(const UWorld* World, const TArray<FFURectangle>& Rectangles, FColor Color, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugRectangles(World, Rectangles, Color, 0, Thickness, DepthPriority, BatchID);
}


void FU::Draw::DrawDebugPolygon(const UWorld* World, const FFUPolygon& Polygon, FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	if (ULineBatchComponent* const LineBatcher = GetDebugLineBatcher(World, Time, (DepthPriority == SDPG_Foreground)))
	{
		for (int32 i = 0; i < Polygon.OrderedCorners.Num(); ++i)
		{
			FVector CornerA = Polygon.OrderedCorners[i];
			FVector CornerB;
			if (Polygon.OrderedCorners.IsValidIndex(i + 1))
			{
				CornerB = Polygon.OrderedCorners[i+1];
			}
			else
			{
				CornerB = Polygon.OrderedCorners[0];
			}
			
			LineBatcher->DrawLine(CornerA, CornerB, Color, DepthPriority, Thickness, Time, BatchID);
		}
	}
}

void FU::Draw::DrawDebugPolygonFrame(const UWorld* World, const FFUPolygon& Polygon, FColor Color, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	DrawDebugPolygon(World, Polygon, Color, 0, Thickness, DepthPriority, BatchID);
}

void FU::Draw::DrawDebugPolygons(const UWorld* World, const TArray<FFUPolygon>& Polygons, FColor Color, float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	for (auto& Polygon : Polygons)
	{
		DrawDebugPolygon(World, Polygon, Color, Time, Thickness, DepthPriority, BatchID);
	}
}

void FU::Draw::DrawDebugPolygonsFrame(const UWorld* World, const TArray<FFUPolygon>& Polygons, FColor Color, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	DrawDebugPolygons(World, Polygons, Color, 0, Thickness, DepthPriority, BatchID);
}

void FU::Draw::DrawDebugSweptSphere(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation, float Radius, FColor Color, 
	float Time, float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	const FVector TraceVec = EndLocation - StartLocation;
	const float Dist = TraceVec.Size();
	
	const FVector Center = StartLocation + TraceVec * 0.5f;
	const float HalfHeight = (Dist * 0.5f) + Radius;
	
	const FQuat CapsuleRot = FRotationMatrix::MakeFromZ(TraceVec).ToQuat();
	FU::Draw::DrawDebugCapsule(World, Center, CapsuleRot, Radius, HalfHeight, Color, Time, Thickness, DepthPriority, BatchID);
}

void FU::Draw::DrawDebugSweptSphereFrame(const UWorld* World, const FVector& StartLocation, const FVector& EndLocation, float Radius, FColor Color, 
	float Thickness, uint8 DepthPriority, uint32 BatchID)
{
	FU::Draw::DrawDebugSweptSphere(World, StartLocation, EndLocation, Radius, Color, 0, Thickness, DepthPriority, BatchID);
}
