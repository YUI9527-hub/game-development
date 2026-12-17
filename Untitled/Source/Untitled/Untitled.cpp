#include "Untitled.h"
#include "Modules/ModuleManager.h"

// @trace SYS-00 单一权威数据源：模块启动阶段注册注册表/校验设计常量一致性。
void FUntitledModule::StartupModule()
{
	// Phase-1 雏形：暂无全局注册项。Phase-2 在此注册 SYS-09 语音子系统的委托。
}

void FUntitledModule::ShutdownModule()
{
}

IMPLEMENT_PRIMARY_GAME_MODULE(FUntitledModule, Untitled, "Untitled");
