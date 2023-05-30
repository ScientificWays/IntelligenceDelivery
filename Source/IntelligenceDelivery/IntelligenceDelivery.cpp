// Scientific Ways

#include "IntelligenceDelivery.h"

#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY(LogServer);
DEFINE_LOG_CATEGORY(LogGameplay);
DEFINE_LOG_CATEGORY(LogProcedural);

/**
 *	FIntelligenceDeliveryModule
 */
class FIntelligenceDeliveryModule : public FDefaultGameModuleImpl
{
	virtual void StartupModule() override {}

	virtual void ShutdownModule() override {}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FIntelligenceDeliveryModule, IntelligenceDelivery, "IntelligenceDelivery");
