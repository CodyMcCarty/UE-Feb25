// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
// #include "Sand_Global.h"
#include "Sand_BPFunctionLibrary.generated.h"

enum ETextureRenderTargetFormat : int;

/**
 * 
 */
UCLASS()
class SANDCORE_API USand_BPFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** I used this get random looking Mannequins, but could be used for other stuff.  Doesn't work in Construction script and isn't replicated. */
	UFUNCTION(BlueprintCallable, Category=SandFunctionLibary, meta = (DefaultToSelf="Owner", UnsafeDuringActorConstruction="true"))
	static void RandomizeMesh(AActor* Owner, USkeletalMeshComponent* MeshComp, TArray<USkeletalMesh*> SkeleMeshes, FName MaterialVectorParamName = "Tint");

	/** Experimental! Use with small, < 256x256, images and RenderTargets, see CreateRenderTextureTarget(). The similar UE function is editor only and doesn't work in packaged builds(possibly for a reason). I'm using it to make selfie profile pics for people. This works in packaged builds tested on Windows, AMD processor, Nvidia GPU, RT{256x256, RenderTargetFormat=RTF_RGBA8_SRGB, TargetGamma=1.1}, If image is dark, add LightActors. */
	UFUNCTION(BlueprintCallable, Category="Editor Scripting | Rendering", meta=(Keywords="Convert Render Target", UnsafeDuringActorConstruction="true"))
	static UTexture2D* ConvertRenderTargetToTexture(UTextureRenderTarget2D* TextureRenderTarget);

	/** RTF_RGBA8_SRGB format works with ConvertRenderTargetToTexture() */
	UFUNCTION(BlueprintCallable, Category=SandFunctionLibary, meta=(Keywords="Convert Render Target", UnsafeDuringActorConstruction="true"))
	static UTextureRenderTarget2D* CreateRenderTextureTarget(UObject* Owner, const ETextureRenderTargetFormat& Format, const float& PicSize = 256.f);

	/** todo make like SetTimerByFunctionName for bp. Useful for debugging in logs. returns basic info like role, Function, GPlayInEditorId in a spreed sheet friendly format. Uses "|" as the csv delimiter. Params: __FUNCTION__, Instance is normally `this` in a non-static function. There's a macros as well, GET_CONTEXT_LOG_INFO(Instance) and SAND_LOG(args). Example: UE_LOGFMT(LogSand, Warning, "TestInfo MyNum={Num}{I}", MyNum, GET_LOG_INFO(this)); */
	static FString GetContextLogInfo(const TCHAR* Function, const AActor* Instance = nullptr);
};

#define GET_CONTEXT_LOG_INFO(Instance) \
USand_BPFunctionLibrary::GetContextLogInfo(TEXT(__FUNCTION__), Instance)

/**
 * @see USand_BPFunctionLibrary::GetContextLogInfo() for doc.  Note on UE_LOGFMT vs UE_LOG:
 * UE_LOGFMT(LogSand, Warning, "| TestLogFmt MyNum={Num} MyActor={Atr} MyEnum={Enum}{I}", MyNum, GetNameSafe(MyActor), StaticEnum<EMovementMode>()->GetValueAsString(MyEnum), GET_LOG_INFO(this) );
 * vs.
 * SAND_LOG(this, Warning, "TestSandLog MyNum=%s MyActor=%s MyEnum=%s", *FString::SanitizeFloat(MyNum), *GetNameSafe(MyActor), *StaticEnum<EMovementMode>()->GetValueAsString(MyEnum) );
 * I don't have to remember to put "| " infront. Better IDE checks. IDE highlighting wth %s but not FMT's {}
 */
#define SAND_LOG(Instance, Verbosity, Format, ...) \
{ \
FString MsgWithCSVInfo = FString::Printf(TEXT("| " Format), ##__VA_ARGS__); \
MsgWithCSVInfo += USand_BPFunctionLibrary::GetContextLogInfo(ANSI_TO_TCHAR(__FUNCTION__), Instance); \
UE_LOG(LogSand, Verbosity, TEXT("%s"), *MsgWithCSVInfo); \
}
