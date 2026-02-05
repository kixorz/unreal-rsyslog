// Copyright 2026 Adam Konrad

#pragma once

#include "Modules/ModuleManager.h"

class FRsyslogOutputDevice;

class FrsyslogModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	TUniquePtr<FRsyslogOutputDevice> RsyslogOutputDevice;
};
