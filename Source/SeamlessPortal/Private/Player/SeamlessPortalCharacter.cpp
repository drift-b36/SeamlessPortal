#include "Player/SeamlessPortalCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"

ASeamlessPortalCharacter::ASeamlessPortalCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	// 配置默认胶囊体尺寸
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	// 创建第一人称摄像机并挂载在胶囊体眼部高度
	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
	FirstPersonCamera->bUsePawnControlRotation = true;
}

void ASeamlessPortalCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// 控制器切换为本地玩家控制器时，自动挂载默认输入映射上下文
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			if (PortalDemoMappingContext)
			{
				InputSubsystem->AddMappingContext(PortalDemoMappingContext, 0);
			}
		}
	}
}

void ASeamlessPortalCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput)
	{
		return;
	}

	// 绑定移动输入
	if (MoveInputAction)
	{
		EnhancedInput->BindAction(MoveInputAction, ETriggerEvent::Triggered, this, &ASeamlessPortalCharacter::HandleMoveInput);
	}

	// 绑定视角输入
	if (LookInputAction)
	{
		EnhancedInput->BindAction(LookInputAction, ETriggerEvent::Triggered, this, &ASeamlessPortalCharacter::HandleLookInput);
	}

	// 绑定跳跃输入（复用 ACharacter 原生 Jump / StopJumping）
	if (JumpInputAction)
	{
		EnhancedInput->BindAction(JumpInputAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInput->BindAction(JumpInputAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}
}

void ASeamlessPortalCharacter::HandleMoveInput(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (!Controller)
	{
		return;
	}

	// 沿角色当前前向与右向施加水平移动输入
	AddMovementInput(GetActorForwardVector(), MovementVector.Y);
	AddMovementInput(GetActorRightVector(), MovementVector.X);
}

void ASeamlessPortalCharacter::HandleLookInput(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	if (!Controller)
	{
		return;
	}

	// 偏航与俯仰直接驱动控制器旋转
	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}
