// Copyright 2026 Adam Konrad

#pragma once

#include "CoreMinimal.h"
#include "Misc/OutputDevice.h"
#include "IPAddress.h"
#include "Sockets.h"
#include "HAL/CriticalSection.h"

class RSYSLOG_API FRsyslogOutputDevice : public FOutputDevice
{
public:
	FRsyslogOutputDevice(const FString& InHost, int32 InPort);
	virtual ~FRsyslogOutputDevice();

	virtual void Serialize(const TCHAR* V, ELogVerbosity::Type Verbosity, const FName& Category) override;
	virtual bool CanBeUsedOnAnyThread() const override { return true; }

private:
	FString Host;
	int32 Port;
	FSocket* Socket;
	TSharedPtr<FInternetAddr> RemoteAddr;
	FCriticalSection SocketCriticalSection;

	void InitializeSocket();
};
