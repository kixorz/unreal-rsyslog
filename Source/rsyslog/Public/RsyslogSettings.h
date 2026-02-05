// Copyright 2026 Adam Konrad

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "RsyslogSettings.generated.h"

UCLASS(Config=Engine, DefaultConfig, meta=(DisplayName="Rsyslog Settings"))
class RSYSLOG_API URsyslogSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	URsyslogSettings();

	/** Whether to enable remote rsyslog logging */
	UPROPERTY(Config, EditAnywhere, Category="Logging")
	bool bEnableRsyslog;

	/** The hostname or IP address of the rsyslog server */
	UPROPERTY(Config, EditAnywhere, Category="Logging")
	FString RsyslogHost;

	/** The port of the rsyslog server (default is 514) */
	UPROPERTY(Config, EditAnywhere, Category="Logging")
	int32 RsyslogPort;
};
