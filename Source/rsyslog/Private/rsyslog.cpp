// Copyright 2026 Adam Konrad

#include "rsyslog.h"
#include "RsyslogOutputDevice.h"
#include "RsyslogSettings.h"

#define LOCTEXT_NAMESPACE "FrsyslogModule"

void FrsyslogModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	const URsyslogSettings* Settings = GetDefault<URsyslogSettings>();
	if (Settings && Settings->bEnableRsyslog)
	{
		RsyslogOutputDevice = MakeUnique<FRsyslogOutputDevice>(Settings->RsyslogHost, Settings->RsyslogPort);
		if (GLog)
		{
			GLog->AddOutputDevice(RsyslogOutputDevice.Get());
		}
	}
}

void FrsyslogModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	if (RsyslogOutputDevice.IsValid())
	{
		if (GLog)
		{
			GLog->RemoveOutputDevice(RsyslogOutputDevice.Get());
		}
		RsyslogOutputDevice.Reset();
	}
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FrsyslogModule, rsyslog)