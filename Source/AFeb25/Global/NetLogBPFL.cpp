// Copyright Just Wingin It Games


#include "NetLogBPFL.h"

#include "Kismet/KismetSystemLibrary.h"

DEFINE_LOG_CATEGORY(LogNetDebug);

FString UNetLogBPFL::NetRoleToString(const ENetRole Role)
{
	switch (Role)
	{
	case ENetRole::ROLE_Authority:
		{
			return FString("Authority");
		}
	case ENetRole::ROLE_SimulatedProxy:
		{
			return FString("SimulatedProxy");
		}
	case ENetRole::ROLE_AutonomousProxy:
		{
			return FString("AutonomousProxy");
		}
	case ENetRole::ROLE_None:
		{
			return FString("RoleNone");
		}
	default:
		{
			return FString("Unknown");
		}
	}
}

void UNetLogBPFL::LogDebugNet_Internal(const AActor* WorldContextObject, const TCHAR* Func, const FString& Msg)
{
	const int32 PieId = UE::GetPlayInEditorID();
	const FString InstanceName = GetNameSafe(WorldContextObject);

	// UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
	
	const FString LocalRoleName = NetRoleToString(WorldContextObject->GetLocalRole());
	const FString RemoteRoleName = NetRoleToString(WorldContextObject->GetRemoteRole());

	const FString NetOwnerName = GetNameSafe(WorldContextObject->GetNetOwner());

	FString ClassName, FuncName;
	FString(Func).Split(TEXT("::"), &ClassName, &FuncName);

	UE_LOG(LogNetDebug, Warning, TEXT("| PieId=%d | %s | \"%s\" | Local=%s | Remote=%s | NetOwner=%s | %s | %s"),
		PieId, *InstanceName, *Msg, *LocalRoleName, *RemoteRoleName, *NetOwnerName, *ClassName, *FuncName);
}

void UNetLogBPFL::PrintNetDebug(const AActor* WorldContextObject, const FText InText, bool bPrintToScreen, bool bPrintToLog, FLinearColor TextColor, float Duration, const FName Key)
{
#if !(UE_BUILD_SHIPPING || UE_BUILD_TEST) || USE_LOGGING_IN_SHIPPING // Do not Print in Shipping or Test unless explicitly enabled.

	const int32 PieId = UE::GetPlayInEditorID();

	const FString InstanceName = GetNameSafe(WorldContextObject);

	const FString LocalRoleName = NetRoleToString(WorldContextObject->GetLocalRole());
	const FString RemoteRoleName = NetRoleToString(WorldContextObject->GetRemoteRole());

	const FString NetOwnerName = GetNameSafe(WorldContextObject->GetNetOwner());

	FString ClassName, FuncName;
#if DO_BLUEPRINT_GUARD
	if (!FBlueprintContextTracker::Get().GetCurrentScriptStack().IsEmpty())
	{
		const TArrayView<const FFrame* const> ScriptStack = FBlueprintContextTracker::Get().GetCurrentScriptStack();
		ClassName = ScriptStack.Last()->Node->GetPackage()->GetPathName();
		FuncName = ScriptStack.Last()->Node->GetName();
	}
#endif

	const FString Msg = FString::Printf(TEXT("| PieId=%d | %s | \"%s\" | Local=%s | Remote=%s | NetOwner=%s | %s | %s"),
		PieId, *InstanceName, *InText.ToString(), *LocalRoleName, *RemoteRoleName, *NetOwnerName, *ClassName, *FuncName);

	if (bPrintToLog)
	{
		UE_LOG(LogNetDebug, Warning, TEXT("%s"), *Msg);
	}
	else
	{
		UE_LOG(LogNetDebug, Verbose, TEXT("%s"), *Msg);
	}

	if (bPrintToScreen)
	{
		if (GAreScreenMessagesEnabled)
		{
			if (GConfig && Duration < 0)
			{
				GConfig->GetFloat(TEXT("Kismet"), TEXT("PrintStringDuration"), Duration, GEngineIni);
			}
			uint64 InnerKey = -1;
			if (Key != NAME_None)
			{
				InnerKey = GetTypeHash(Key);
			}
			GEngine->AddOnScreenDebugMessage(InnerKey, Duration, TextColor.ToFColor(true), Msg);
		}
		else
		{
			UE_LOG(LogBlueprint, Log, TEXT("Screen messages disabled (!GAreScreenMessagesEnabled).  Cannot print %s to screen."), *InText.ToString());
		}
	}
#endif
}
