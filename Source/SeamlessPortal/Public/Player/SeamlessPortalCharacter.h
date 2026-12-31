#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SeamlessPortalCharacter.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/**
 * 宿主工程基础第一人称角色
 * 负责基础移动、视角旋转与跳跃，作为后续传送门渲染、穿越与重力验证的测试载体
 */
UCLASS()
class SEAMLESSPORTAL_API ASeamlessPortalCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	/** 构造函数：初始化第一人称摄像机与默认胶囊体参数 */
	ASeamlessPortalCharacter();

	/** 获取角色第一人称摄像机组件（只读） */
	UFUNCTION(BlueprintPure, Category = "SeamlessPortal|Player")
	UCameraComponent* GetFirstPersonCamera() const { return FirstPersonCamera; }

protected:
	/** 控制器变更时注册 Enhanced Input 映射上下文 */
	virtual void NotifyControllerChanged() override;

	/** 绑定 Enhanced Input 动作回调 */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** 处理二维移动输入（前后/左右） */
	void HandleMoveInput(const FInputActionValue& Value);

	/** 处理二维视角旋转输入（偏航/俯仰） */
	void HandleLookInput(const FInputActionValue& Value);

protected:
	/** 第一人称主摄像机组件，挂载于胶囊体并跟随控制器旋转 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SeamlessPortal|Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	/** 角色默认输入映射上下文（在蓝图子类中指定资产） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SeamlessPortal|Input")
	TObjectPtr<UInputMappingContext> PortalDemoMappingContext;

	/** 移动输入动作（Axis2D：X 为左右，Y 为前后） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SeamlessPortal|Input")
	TObjectPtr<UInputAction> MoveInputAction;

	/** 视角旋转输入动作（Axis2D：X 为偏航，Y 为俯仰） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SeamlessPortal|Input")
	TObjectPtr<UInputAction> LookInputAction;

	/** 跳跃输入动作（Digital） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SeamlessPortal|Input")
	TObjectPtr<UInputAction> JumpInputAction;
};
