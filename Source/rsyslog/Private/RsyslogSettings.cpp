// Copyright 2026 Adam Konrad

#include "RsyslogSettings.h"

URsyslogSettings::URsyslogSettings()
	: bEnableRsyslog(false)
	, RsyslogHost(TEXT("127.0.0.1"))
	, RsyslogPort(514)
{
}
