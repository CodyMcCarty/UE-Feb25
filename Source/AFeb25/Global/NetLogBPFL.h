// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "NetLogBPFL.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogNetDebug, Log, All);

/** Example: LOG_DEBUG_NET(this, "NewColor=%s", *PlayerColorPieId.ToString()); . For components pass GetOwner() instead of this. */
#define LOG_DEBUG_NET(Context, Format, ...) \
UNetLogBPFL::LogDebugNet_Internal(Context, ANSI_TO_TCHAR(__FUNCTION__), FString::Printf(TEXT(Format), ##__VA_ARGS__));


/** Provides some log methods to assist with network related logs. */
UCLASS()
class AFEB25_API UNetLogBPFL : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	static FString NetRoleToString(ENetRole Role);

	/**
 	* Prints text to the log, and optionally, to the screen with debug network info in a "|" delimited list
 	* If Print To Log is true, it will be visible in the Output Log window.  Otherwise, it will be logged only as 'Verbose', so it generally won't show up.
 	*
 	* @param	InText			The text to log out
 	* @param	bPrintToScreen	Whether or not to print the output to the screen
 	* @param	bPrintToLog		Whether or not to print the output to the log
 	* @param	bPrintToConsole	Whether or not to print the output to the console
 	* @param	TextColor		The color of the text to display
 	* @param	Duration		The display duration (if Print to Screen is True). Using negative number will result in loading the duration time from the config.
 	* @param	Key				If a non-empty key is provided, the message will replace any existing on-screen messages with the same key.
 	*/
	UFUNCTION(BlueprintCallable, meta=(WorldContext="WorldContextObject", CallableWithoutWorldContext, Keywords = "log", AdvancedDisplay = "2", DevelopmentOnly), Category="Development")
	static void PrintNetDebug(const AActor* WorldContextObject, const FText InText = INVTEXT("Hello"), bool bPrintToScreen = true, bool bPrintToLog = true, FLinearColor TextColor = FLinearColor(0.0f, 0.66f, 1.0f), float Duration = 2.f, const FName Key = NAME_None);

	static void LogDebugNet_Internal(const AActor* WorldContextObject, const TCHAR* Func, const FString& Msg);
protected:
};
