// Copyright 2026 Adam Konrad

#include "RsyslogOutputDevice.h"
#include "SocketSubsystem.h"
#include "HAL/PlatformProcess.h"
#include "Misc/DateTime.h"
#include "Misc/ScopeLock.h"

FRsyslogOutputDevice::FRsyslogOutputDevice(const FString& InHost, int32 InPort)
	: Host(InHost)
	, Port(InPort)
	, Socket(nullptr)
{
	InitializeSocket();
}

FRsyslogOutputDevice::~FRsyslogOutputDevice()
{
	FScopeLock Lock(&SocketCriticalSection);
	if (Socket)
	{
		ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM)->DestroySocket(Socket);
		Socket = nullptr;
	}
}

void FRsyslogOutputDevice::InitializeSocket()
{
	ISocketSubsystem* SocketSubsystem = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
	if (!SocketSubsystem)
	{
		return;
	}

	RemoteAddr = SocketSubsystem->CreateInternetAddr();
	bool bIsValid = false;
	RemoteAddr->SetIp(*Host, bIsValid);
	RemoteAddr->SetPort(Port);

	if (!bIsValid)
	{
		// Fallback to DNS resolution if it's not a direct IP
		FAddressInfoResult GAIResult = SocketSubsystem->GetAddressInfo(*Host, nullptr, EAddressInfoFlags::Default, NAME_None, SOCKTYPE_Datagram);
		if (GAIResult.ReturnCode == ESocketErrors::SE_NO_ERROR && GAIResult.Results.Num() > 0)
		{
			RemoteAddr = GAIResult.Results[0].Address;
			RemoteAddr->SetPort(Port);
		}
		else
		{
			return;
		}
	}

	Socket = SocketSubsystem->CreateSocket(NAME_DGram, TEXT("RsyslogSocket"), RemoteAddr->GetProtocolType());
	if (Socket)
	{
		Socket->SetNonBlocking(true);
		Socket->SetReuseAddr(true);
	}
}

void FRsyslogOutputDevice::Serialize(const TCHAR* V, ELogVerbosity::Type Verbosity, const FName& Category)
{
	if (!Socket || !RemoteAddr.IsValid())
	{
		return;
	}

	// Rsyslog Severity (RFC 3164)
	int32 Severity = 6; // Informational default
	switch (Verbosity & ELogVerbosity::VerbosityMask)
	{
	case ELogVerbosity::Fatal:
		Severity = 0; // Emergency
		break;
	case ELogVerbosity::Error:
		Severity = 3; // Error
		break;
	case ELogVerbosity::Warning:
		Severity = 4; // Warning
		break;
	case ELogVerbosity::Display:
	case ELogVerbosity::Log:
		Severity = 6; // Informational
		break;
	case ELogVerbosity::Verbose:
	case ELogVerbosity::VeryVerbose:
		Severity = 7; // Debug
		break;
	}

	int32 Facility = 1; // user-level messages
	int32 Priority = (Facility * 8) + Severity;

	FString Timestamp = FDateTime::Now().ToIso8601();
	FString Hostname = FPlatformProcess::ComputerName();
	FString Tag = Category.ToString();
	FString Message = V;

	// Basic RFC 3164-ish format: <PRI>Timestamp Hostname Tag: Message
	FString FormattedMessage = FString::Printf(TEXT("<%d>%s %s %s: %s"), Priority, *Timestamp, *Hostname, *Tag, *Message);

	FTCHARToUTF8 Converter(*FormattedMessage);
	int32 BytesSent = 0;

	FScopeLock Lock(&SocketCriticalSection);
	if (Socket)
	{
		Socket->SendTo((uint8*)Converter.Get(), Converter.Length(), BytesSent, *RemoteAddr);
	}
}
