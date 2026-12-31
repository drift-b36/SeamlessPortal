#include "SeamlessPortalCoreModule.h"

DEFINE_LOG_CATEGORY(LogSeamlessPortal);

void FSeamlessPortalCoreModule::StartupModule()
{
	UE_LOG(LogSeamlessPortal, Log, TEXT("SeamlessPortalCore module started."));
}

void FSeamlessPortalCoreModule::ShutdownModule()
{
	UE_LOG(LogSeamlessPortal, Log, TEXT("SeamlessPortalCore module shut down."));
}

IMPLEMENT_MODULE(FSeamlessPortalCoreModule, SeamlessPortalCore)
