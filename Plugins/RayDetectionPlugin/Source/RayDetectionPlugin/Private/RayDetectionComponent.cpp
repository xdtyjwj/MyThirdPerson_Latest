// Copyright Epic Games, Inc. All Rights Reserved.

#include "RayDetectionComponent.h"
#include "DrawDebugHelpers.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Actor.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

// 构造函数
URayDetectionComponent::URayDetectionComponent()
{
	// 启用每帧更新
	PrimaryComponentTick.bCanEverTick = true;

	// 默认添加碰撞通道
	CollisionChannels.Add(EObjectTypeQuery::ObjectTypeQuery1);  // WorldStatic
	CollisionChannels.Add(EObjectTypeQuery::ObjectTypeQuery2);  // WorldDynamic
	CollisionChannels.Add(EObjectTypeQuery::ObjectTypeQuery3);  // Pawn

	// 标记未初始化
	bInitialized = false;
}

// 组件初始化
void URayDetectionComponent::BeginPlay()
{
	Super::BeginPlay();

	// 获取拥有的Actor
	AActor* Owner = GetOwner();
	if (Owner)
	{
		CachedWorldLocation = Owner->GetActorLocation();
		CachedWorldRotation = Owner->GetActorRotation();
		bInitialized = true;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("RayDetectionComponent: No owner found!"));
	}

	// 清空结果数组
	HitResults.Empty();
}

// 每帧更新
void URayDetectionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bInitialized)
	{
		// 更新缓存的变换信息
		AActor* Owner = GetOwner();
		if (Owner)
		{
			CachedWorldLocation = Owner->GetActorLocation();
			CachedWorldRotation = Owner->GetActorRotation();
		}

		// 查找目标组件（如果尚未找到）
		if (!bTargetFound)
		{
			FindTargetComponent();
		}
		else
		{
			// 如果已找到，每帧更新其Transform
			if (TargetComponent && TargetComponent->IsValidLowLevel())
			{
				// 获取World Transform（GetComponentTransform返回的是世界变换）
				TargetWorldTransform = TargetComponent->GetComponentTransform();

				// 分解Transform为独立的局部变量
				// 旋转向量（将四元数转换为Rotator）
				FRotator TargetRotation = TargetWorldTransform.GetRotation().Rotator();

				// 缩放向量
				FVector TargetScale = TargetWorldTransform.GetScale3D();

				// 位移向量（世界空间位置）
				FVector TargetLocation = TargetWorldTransform.GetLocation();
			}
			else
			{
				// 如果组件被销毁，重置查找状态
				TargetComponent = nullptr;
				bTargetFound = false;
				TargetWorldTransform = FTransform::Identity;
			}
		}

		// 执行射线检测
		UpdateRayDetection();

		// 绘制调试射线
		if (bShowDebugLines)
		{
			DrawDebugLines();
		}

		// 显示调试信息
		if (bShowOnScreen)
		{
			DisplayDebugInfo();
		}
	}
}

// 更新射线检测数据
void URayDetectionComponent::UpdateRayDetection()
{
	// 清空之前的结果
	HitResults.Empty();
	ClosestHit = FRaycastResult();
	float MinDistance = DetectionRange;

	// 360度水平分布射线
	float HorizontalStep = 360.0f / RayCount;

	// 垂直层级分布射线
	float VerticalStep = 0.0f;
	float VerticalStartAngle = 0.0f;

	if (VerticalLayers > 1)
	{
		VerticalStep = VerticalAngleRange / (VerticalLayers - 1);
		VerticalStartAngle = -VerticalAngleRange / 2.0f;
	}

	// 执行射线检测
	for (int32 Layer = 0; Layer < VerticalLayers; Layer++)
	{
		float VerticalAngle = VerticalStartAngle + (Layer * VerticalStep);
		float VerticalPitch = FMath::Clamp(VerticalAngle, -90.0f, 90.0f);

		for (int32 i = 0; i < RayCount; i++)
		{
			// 计算水平角度
			float HorizontalAngle = i * HorizontalStep;

			// 创建局部方向向量
			FRotator LocalRotation = FRotator(VerticalPitch, HorizontalAngle, 0.0f);

			// 转换为世界方向
			FVector WorldDirection = CachedWorldRotation.RotateVector(LocalRotation.Vector());

			// 创建检测结果
			FRaycastResult Result(WorldDirection);

			// 执行射线检测
			FHitResult HitResult;
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(GetOwner());

			bool bHit = GetWorld()->LineTraceSingleByObjectType(
				HitResult,
				CachedWorldLocation,
				CachedWorldLocation + (WorldDirection * DetectionRange),
				CollisionChannels,
				Params
			);

			if (bHit)
			{
				Result.bHit = true;
				Result.Distance = HitResult.Distance;
				Result.HitActor = HitResult.GetActor();
				Result.HitComponent = HitResult.GetComponent();
				Result.HitLocation = HitResult.Location;

				// 检查是否是最近命中
				if (HitResult.Distance < MinDistance)
				{
					MinDistance = HitResult.Distance;
					ClosestHit = Result;
				}
			}
			else
			{
				Result.bHit = false;
				Result.Distance = DetectionRange;
			}

			HitResults.Add(Result);
		}
	}
}

// 绘制调试射线
void URayDetectionComponent::DrawDebugLines()
{
	if (!GetWorld())
	{
		return;
	}

	for (const FRaycastResult& Result : HitResults)
	{
		FVector EndLocation;
		FColor LineColor;

		if (Result.bHit)
		{
			EndLocation = Result.HitLocation;
			LineColor = DebugLineColorHit;
		}
		else
		{
			EndLocation = CachedWorldLocation + (Result.Direction * DetectionRange);
			LineColor = DebugLineColorMiss;
		}

		DrawDebugLine(
			GetWorld(),
			CachedWorldLocation,
			EndLocation,
			LineColor,
			false,  // 永久显示（每一帧都会重绘）
			0.0f,  // 生命时间
			0,     // 深度优先级
			DebugLineThickness
		);

		// 绘制命中点标记
		if (Result.bHit)
		{
			DrawDebugPoint(
				GetWorld(),
				Result.HitLocation,
				5.0f,
				LineColor,
				false,
				0.0f
			);
		}
	}
}

// 在屏幕上显示检测信息
void URayDetectionComponent::DisplayDebugInfo()
{
	if (!GetWorld() || !GetWorld()->GetGameViewport())
	{
		return;
	}

	// 获取屏幕尺寸
	FVector2D ScreenSize;
	GEngine->GameViewport->GetViewportSize(ScreenSize);

	if (ScreenSize.X <= 0 || ScreenSize.Y <= 0)
	{
		return;
	}

	// 计算显示位置
	int32 ScreenX = FMath::Clamp(FMath::TruncToInt(ScreenSize.X * DisplayPositionX), 0, FMath::TruncToInt(ScreenSize.X));
	int32 ScreenY = FMath::Clamp(FMath::TruncToInt(ScreenSize.Y * DisplayPositionY), 0, FMath::TruncToInt(ScreenSize.Y));

	// 获取文本颜色（使用配置的颜色）
	FColor TextColor = DisplayTextColor;

	// 构建显示文本
	FString DisplayText;
	int32 HitCount = 0;
	float AvgDistance = 0.0f;

	for (const FRaycastResult& Result : HitResults)
	{
		if (Result.bHit)
		{
			HitCount++;
			AvgDistance += Result.Distance;
		}
	}

	if (HitCount > 0)
	{
		AvgDistance /= HitCount;
	}

	DisplayText += TEXT("=== Ray Detection ===\n");
	DisplayText += FString::Printf(TEXT("Range: %.1f cm\n"), DetectionRange);
	DisplayText += FString::Printf(TEXT("Ray Count: %d\n"), RayCount);
	DisplayText += FString::Printf(TEXT("Active Rays: %d/%d\n"), RayCount, RayCount);
	DisplayText += FString::Printf(TEXT("Hits: %d\n"), HitCount);

	if (ClosestHit.bHit)
	{
		DisplayText += FString::Printf(TEXT("\n[Closest Hit]\n"));
		DisplayText += FString::Printf(TEXT("Distance: %.1f cm\n"), ClosestHit.Distance);
		DisplayText += FString::Printf(TEXT("Location: X:%.0f Y:%.0f Z:%.0f\n"),
			ClosestHit.HitLocation.X, ClosestHit.HitLocation.Y, ClosestHit.HitLocation.Z);

		if (bShowDetailedInfo)
		{
			if (ClosestHit.HitActor)
			{
				DisplayText += FString::Printf(TEXT("Actor: %s\n"), *ClosestHit.HitActor->GetName());
			}
			if (ClosestHit.HitComponent)
			{
				DisplayText += FString::Printf(TEXT("Component: %s\n"), *ClosestHit.HitComponent->GetName());
			}
		}
	}
	else
	{
		DisplayText += FString::Printf(TEXT("\n[No Hit Detected]\n"));
	}

	if (bShowDetailedInfo && HitCount > 0)
	{
		DisplayText += FString::Printf(TEXT("\n[Statistics]\n"));
		DisplayText += FString::Printf(TEXT("Avg Distance: %.1f cm\n"), AvgDistance);
		DisplayText += FString::Printf(TEXT("Hit Rate: %.1f%%\n"), (float(HitCount) / RayCount) * 100.0f);
	}

	// 显示目标组件信息
	DisplayText += FString::Printf(TEXT("\n[Target Component]\n"));
	if (bTargetFound && TargetComponent)
	{
		DisplayText += FString::Printf(TEXT("Found: %s\n"), *TargetComponentName.ToString());
		DisplayText += FString::Printf(TEXT("Location: X:%.0f Y:%.0f Z:%.0f\n"),
			TargetWorldTransform.GetLocation().X,
			TargetWorldTransform.GetLocation().Y,
			TargetWorldTransform.GetLocation().Z);
		DisplayText += FString::Printf(TEXT("Rotation: P:%.0f Y:%.0f R:%.0f\n"),
			TargetWorldTransform.GetRotation().Rotator().Pitch,
			TargetWorldTransform.GetRotation().Rotator().Yaw,
			TargetWorldTransform.GetRotation().Rotator().Roll);
		DisplayText += FString::Printf(TEXT("Scale: X:%.2f Y:%.2f Z:%.2f\n"),
			TargetWorldTransform.GetScale3D().X,
			TargetWorldTransform.GetScale3D().Y,
			TargetWorldTransform.GetScale3D().Z);
	}
	else
	{
		DisplayText += FString::Printf(TEXT("Searching: %s...\n"), *TargetComponentName.ToString());
	}

	DisplayText += TEXT("====================");

	// 在屏幕上绘制文本
	GEngine->AddOnScreenDebugMessage(-1, 0.0f, TextColor, DisplayText);
}

// 获取最近的检测结果
FRaycastResult URayDetectionComponent::GetClosestHit() const
{
	return ClosestHit;
}

// 获取所有检测结果
TArray<FRaycastResult> URayDetectionComponent::GetAllHitResults() const
{
	return HitResults;
}

// 获取指定方向上的检测结果
FRaycastResult URayDetectionComponent::GetHitResultInDirection(const FVector& Direction) const
{
	FVector SafeDirection = Direction.GetSafeNormal();
	float MinDot = 0.95f; // 约18度容差

	for (const FRaycastResult& Result : HitResults)
	{
		float Dot = FVector::DotProduct(Result.Direction, SafeDirection);
		if (Dot >= MinDot)
		{
			return Result;
		}
	}

	return FRaycastResult();
}

// 查找目标组件（遍历整个关卡中的所有Actor及其所有组件）
void URayDetectionComponent::FindTargetComponent()
{
	if (!GetWorld())
	{
		return;
	}

	// 获取当前关卡中的所有Actor
	TArray<AActor*> AllActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), AllActors);

	// 遍历所有Actor
	for (AActor* Actor : AllActors)
	{
		if (!Actor || !Actor->IsValidLowLevel())
		{
			continue;
		}

		// 遍历Actor的所有组件
		TArray<UActorComponent*> Components;
		Actor->GetComponents(Components);
		for (UActorComponent* Component : Components)
		{
			if (!Component || !Component->IsValidLowLevel())
			{
				continue;
			}

			// 检查是否是StaticMeshComponent且名称匹配
			if (UStaticMeshComponent* StaticMeshComp = Cast<UStaticMeshComponent>(Component))
			{
				if (StaticMeshComp->GetName() == TargetComponentName.ToString())
				{
					// 找到目标组件！
					TargetComponent = StaticMeshComp;

					// 获取World Transform（GetComponentTransform返回的是世界变换）
					TargetWorldTransform = StaticMeshComp->GetComponentTransform();

					// 分解Transform为独立的局部变量
					// 位移向量（世界空间位置）
					FVector TargetLocation = TargetWorldTransform.GetLocation();

					// 缩放向量
					FVector TargetScale = TargetWorldTransform.GetScale3D();

					// 旋转向量（将四元数转换为Rotator）
					FRotator TargetRotation = TargetWorldTransform.GetRotation().Rotator();

					bTargetFound = true;

					// 输出调试信息
					UE_LOG(LogTemp, Warning, TEXT("RayDetectionComponent: Found target component '%s' in actor '%s'"),
						*TargetComponentName.ToString(),
						Actor ? *Actor->GetName() : TEXT("Unknown"));

					// 输出到屏幕
					if (GEngine)
					{
						FString FoundMsg = FString::Printf(
							TEXT("Found target component '%s' in '%s'!"),
							*TargetComponentName.ToString(),
							Actor ? *Actor->GetName() : TEXT("Unknown")
						);
						GEngine->AddOnScreenDebugMessage(666, 3.0f, FColor::Green, FoundMsg);
					}

					// 绘制调试框标记找到的组件
					if (bShowDebugLines && GetWorld())
					{
						FBoxSphereBounds Bounds = StaticMeshComp->CalcLocalBounds();
						DrawDebugBox(
							GetWorld(),
							TargetWorldTransform.GetLocation(),
							Bounds.BoxExtent * TargetWorldTransform.GetScale3D(),
							TargetWorldTransform.GetRotation(),
							FColor::Green,
							true,
							5.0f,
							0,
							2.0f
						);
					}

					return; // 找到后立即返回，不再继续查找
				}
			}
		}
	}

	// 未找到目标组件（每5帧输出一次警告避免刷屏）
	static int32 WarningCounter = 0;
	WarningCounter++;
	if (WarningCounter >= 300) // 约5秒（假设60FPS）
	{
		UE_LOG(LogTemp, Warning, TEXT("RayDetectionComponent: Target component '%s' not found in level"),
			*TargetComponentName.ToString());
		WarningCounter = 0;
	}
}
