#pragma once

#include "CoreMinimal.h"

/** 《无题》运行时模块入口声明。 */
class UNTITLED_API FUntitledModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
