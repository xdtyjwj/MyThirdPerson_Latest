// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RayDetectionComponent.generated.h"

/**
 * 射线检测结果结构体
 * 存储单次射线检测的详细信息
 */
USTRUCT(BlueprintType)
struct FRaycastResult
{
	GENERATED_BODY()

	/** 检测方向 */
	UPROPERTY(BlueprintReadOnly)
	FVector Direction;

	/** 命中的距离 */
	UPROPERTY(BlueprintReadOnly)
	float Distance;

	/** 命中的Actor */
	UPROPERTY(BlueprintReadOnly)
	AActor* HitActor;

	/** 命中的组件 */
	UPROPERTY(BlueprintReadOnly)
	UPrimitiveComponent* HitComponent;

	/** 命中的位置 */
	UPROPERTY(BlueprintReadOnly)
	FVector HitLocation;

	/** 是否命中 */
	UPROPERTY(BlueprintReadOnly)
	bool bHit;

	FRaycastResult()
		: Direction(FVector::ForwardVector)
		, Distance(0.0f)
		, HitActor(nullptr)
		, HitComponent(nullptr)
		, HitLocation(FVector::ZeroVector)
		, bHit(false)
	{}

	FRaycastResult(const FVector& InDirection)
		: Direction(InDirection.GetSafeNormal())
		, Distance(0.0f)
		, HitActor(nullptr)
		, HitComponent(nullptr)
		, HitLocation(FVector::ZeroVector)
		, bHit(false)
	{}
};

/**
 * 射线检测组件
 * 提供360度全方向射线检测并在屏幕上显示检测结果
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAYDETECTIONPLUGIN_API URayDetectionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URayDetectionComponent();

	// 每帧更新
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// 组件初始化
	virtual void BeginPlay() override;

protected:
	/** 更新射线检测数据 */
	void UpdateRayDetection();

	/** 绘制调试射线 */
	void DrawDebugLines();

	/** 在屏幕上显示检测信息 */
	void DisplayDebugInfo();

	/** 查找目标组件（jwj_test） */
	void FindTargetComponent();

public:
	/** 检测范围（单位：厘米） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detection", meta=(ClampMin="100.0", ClampMax="10000.0"))
	float DetectionRange = 1000.0f;

	/** 射线数量（360度分布） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detection", meta=(ClampMin="8", ClampMax="360"))
	int32 RayCount = 36;

	/** 射线检测的高度层级数量 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detection", meta=(ClampMin="1", ClampMax="10"))
	int32 VerticalLayers = 1;

	/** 垂直检测角度范围 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detection", meta=(ClampMin="0.0", ClampMax="180.0"))
	float VerticalAngleRange = 0.0f;

	/** 是否显示调试射线 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Debug")
	bool bShowDebugLines = true;

	/** 是否显示详细信息 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Display")
	bool bShowDetailedInfo = true;

	/** 是否在屏幕上显示检测信息 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Display")
	bool bShowOnScreen = true;

	/** 调试射线颜色（未命中） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Debug")
	FColor DebugLineColorMiss = FColor::Green;

	/** 调试射线颜色（命中） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Debug")
	FColor DebugLineColorHit = FColor::Red;

	/** 调试射线粗细 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Debug")
	float DebugLineThickness = 1.0f;

	/** 射线碰撞通道 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detection")
	TArray<TEnumAsByte<EObjectTypeQuery>> CollisionChannels;

	/** 屏幕显示的X坐标（0.0-1.0） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Display", meta=(ClampMin="0.0", ClampMax="1.0"))
	float DisplayPositionX = 0.01f;

	/** 屏幕显示的Y坐标（0.0-1.0） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Display", meta=(ClampMin="0.0", ClampMax="1.0"))
	float DisplayPositionY = 0.01f;

	/** 屏幕显示的文字颜色 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Display")
	FColor DisplayTextColor = FColor::Yellow;

public:
	/** 获取最近的检测结果 */
	UFUNCTION(BlueprintCallable, Category="Ray Detection")
	FRaycastResult GetClosestHit() const;

	/** 获取所有检测结果 */
	UFUNCTION(BlueprintCallable, Category="Ray Detection")
	TArray<FRaycastResult> GetAllHitResults() const;

	/** 获取指定方向上的检测结果 */
	UFUNCTION(BlueprintCallable, Category="Ray Detection")
	FRaycastResult GetHitResultInDirection(const FVector& Direction) const;

	/** 获取命中物体数量 */
	UFUNCTION(BlueprintCallable, Category="Ray Detection")
	int32 GetHitCount() const { return HitResults.Num(); }

	/** 获取找到的目标组件 */
	UFUNCTION(BlueprintCallable, Category="Target Detection")
	UStaticMeshComponent* GetTargetComponent() const { return TargetComponent; }

	/** 获取目标组件的世界位置 */
	UFUNCTION(BlueprintCallable, Category="Target Detection")
	FVector GetTargetLocation() const { return TargetWorldTransform.GetLocation(); }

	/** 获取目标组件的世界旋转 */
	UFUNCTION(BlueprintCallable, Category="Target Detection")
	FRotator GetTargetRotation() const { return TargetWorldTransform.GetRotation().Rotator(); }

	/** 获取目标组件的世界缩放 */
	UFUNCTION(BlueprintCallable, Category="Target Detection")
	FVector GetTargetScale() const { return TargetWorldTransform.GetScale3D(); }

	/** 获取目标组件的完整World Transform */
	UFUNCTION(BlueprintCallable, Category="Target Detection")
	FTransform GetTargetTransform() const { return TargetWorldTransform; }

	/** 目标组件名称（可配置） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Target Detection")
	FName TargetComponentName = TEXT("jwj_test");

	/** 找到的目标组件引用（只读） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Target Detection")
	UStaticMeshComponent* TargetComponent = nullptr;

	/** 目标组件的World Transform（只读） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Target Detection")
	FTransform TargetWorldTransform;

	/** 是否已找到目标组件（只读） */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Target Detection")
	bool bTargetFound = false;

private:
	/** 所有射线检测结果 */
	TArray<FRaycastResult> HitResults;

	/** 最近命中结果 */
	FRaycastResult ClosestHit;

	/** 缓存的世界位置 */
	FVector CachedWorldLocation;

	/** 缓存的旋转 */
	FRotator CachedWorldRotation;

	/** 是否已初始化 */
	bool bInitialized;
};
