#pragma once

#include "CoreMinimal.h"

DECLARE_LOG_CATEGORY_EXTERN(LogGame, Log, All);

/** Example: LOG_GAME(Log, "NewColor=%s", *NewPlayerColor.ToString()); */
#define LOG_GAME(Verbosity, Format, ...) \
	UE_LOG(LogGame, Verbosity, TEXT("%s | \"%s\" | %s"), ANSI_TO_TCHAR(__FUNCTION__), *FString::Printf(TEXT(Format), ##__VA_ARGS__), *GetNameSafe(this));
