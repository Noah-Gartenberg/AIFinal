#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/** Log category for genetic algorithm */
DECLARE_LOG_CATEGORY_EXTERN(LogGeneticAlgorithm,Log,All);

class FGeneticAlgorithmModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
