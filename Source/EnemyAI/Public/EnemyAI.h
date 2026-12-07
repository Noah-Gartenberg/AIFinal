#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/** Main log category used across the project */
DECLARE_LOG_CATEGORY_EXTERN(LogEnemyAiFinal,Log, All);

class FEnemyAIModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
