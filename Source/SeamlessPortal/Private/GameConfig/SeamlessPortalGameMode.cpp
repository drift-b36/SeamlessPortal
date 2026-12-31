#include "GameConfig/SeamlessPortalGameMode.h"
#include "Player/SeamlessPortalCharacter.h"

ASeamlessPortalGameMode::ASeamlessPortalGameMode()
{
	// 默认使用 C++ 第一人称角色，编辑器中可通过蓝图子类替换
	DefaultPawnClass = ASeamlessPortalCharacter::StaticClass();
}
