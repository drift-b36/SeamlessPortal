#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SeamlessPortalGameMode.generated.h"

/**
 * 宿主工程默认游戏模式
 * 用于指定基础第一人称角色（可在蓝图子类中覆写默认 Pawn）
 */
UCLASS()
class SEAMLESSPORTAL_API ASeamlessPortalGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	/** 构造函数：绑定默认第一人称角色类 */
	ASeamlessPortalGameMode();
};
