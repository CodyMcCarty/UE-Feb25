// Copyright Just Wingin It Games


#include "Global/Sand_BPFunctionLibrary.h"

#include "Engine/Texture.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Global/Sand_Global.h"

void USand_BPFunctionLibrary::RandomizeMesh(AActor* Owner, USkeletalMeshComponent* MeshComp, TArray<USkeletalMesh*> SkeleMeshes, const FName MaterialVectorParamName)
{
	// random Mesh
	const int RandomChoice = FMath::RandRange(0, SkeleMeshes.Num() - 1);
	MeshComp->SetSkeletalMeshAsset(SkeleMeshes[RandomChoice]);
	
	// random color for materials
	for (int MaterialIndex = 0; MaterialIndex < MeshComp->GetNumMaterials(); ++MaterialIndex)
	{
		UMaterialInterface* Material = MeshComp->GetMaterial(MaterialIndex);
		UMaterialInstanceDynamic* DynamicMat = UMaterialInstanceDynamic::Create(Material, Owner);
		DynamicMat->SetVectorParameterValue(MaterialVectorParamName, FLinearColor::MakeRandomColor());
		MeshComp->SetMaterial(MaterialIndex, DynamicMat);
	}
}

UTexture2D* USand_BPFunctionLibrary::ConvertRenderTargetToTexture(UTextureRenderTarget2D* TextureRenderTarget)
{
	//~ I don't know what I'm doing
	if (!TextureRenderTarget)
	{
		UE_LOG(LogSand, Warning, TEXT("ConvertRenderTargetToTexture2D: TextureRenderTarget must be non-null"));
		return nullptr;
	}
	else if (TextureRenderTarget->GetResource() == nullptr)
	{
		UE_LOG(LogSand, Warning, TEXT("ConvertRenderTargetToTexture2D: Render target has been released"));
		return nullptr;
	}

	// Get the size of the render target
	const int32 Width = TextureRenderTarget->SizeX;
	const int32 Height = TextureRenderTarget->SizeY;
	if (Width > 512 || Height > 512)
	{
		UE_LOG(LogSand, Warning, TEXT("Consider using small images like 256 x 256 %hs"), __FUNCTION__);
	}

	// Create a new UTexture2D with the same dimensions
	UTexture2D* NewTexture = UTexture2D::CreateTransient(Width, Height, PF_B8G8R8A8);
	if (!NewTexture)
	{
		UE_LOG(LogSand, Warning, TEXT("ConvertRenderTargetToTexture2D: Failed to create transient texture"));
		return nullptr;
	}

	// Ensure no mipmaps are generated
	NewTexture->NeverStream = true;

	// Lock the render target's texture so we can read its pixel data
	FTextureRenderTargetResource* RTResource = TextureRenderTarget->GameThread_GetRenderTargetResource();
	TArray<FColor> OutBMP;
	RTResource->ReadPixels(OutBMP); // Reading pixel data into FColor array

	// Lock the new texture for writing
	void* TextureData = NewTexture->GetPlatformData()->Mips[0].BulkData.Lock(LOCK_READ_WRITE);
	FMemory::Memcpy(TextureData, OutBMP.GetData(), OutBMP.Num() * sizeof(FColor)); // Copy the pixel data

	// Unlock and update the texture
	NewTexture->GetPlatformData()->Mips[0].BulkData.Unlock();
	NewTexture->UpdateResource();

	// Set texture parameters
	NewTexture->SRGB = TextureRenderTarget->SRGB;
	// NewTexture->CompressionSettings = TextureCompressionSettings::TC_Default;  Only do this with small images
	NewTexture->Filter = TextureFilter::TF_Default; // for UI scaling.
	// NewTexture->MipGenSettings = TMGS_NoMipmaps; This is Editor Only
    
	return NewTexture;
}

UTextureRenderTarget2D* USand_BPFunctionLibrary::CreateRenderTextureTarget(UObject* Owner, const ETextureRenderTargetFormat& Format, const float& PicSize/*256*/)
{
	UTextureRenderTarget2D* TextureRenderTarget = NewObject<UTextureRenderTarget2D>(Owner, UTextureRenderTarget2D::StaticClass()); // GetTransientPackage()
	TextureRenderTarget->InitAutoFormat(PicSize, PicSize);
	TextureRenderTarget->RenderTargetFormat = Format;
	TextureRenderTarget->TargetGamma = 1.1f;
	return TextureRenderTarget;
}

FString USand_BPFunctionLibrary::GetContextLogInfo(const TCHAR* Function, const AActor* Instance)
{
	const int PIEId = UE::GetPlayInEditorID();
	
	FString LocalRole = Instance ? StaticEnum<ENetRole>()->GetValueAsString(Instance->GetLocalRole()) : FString("Role_nullptr");
	if (Instance && Instance->GetRemoteRole() == ROLE_None)
	{
		LocalRole = FString(TEXT("Role_NotReplicated"));
	}

	// Splitting it so it reads better in CSV
	FString ClassStr, FunctionName;
	FString(Function).Split(TEXT("::"), &ClassStr, &FunctionName);
	
	FString Info = FString::Printf(TEXT("\t\t| PIE#%d | %s | %s: | :%s | %s."),
		PIEId, *LocalRole, *ClassStr, *FunctionName, *GetNameSafe(Instance) );
	
	return Info;
}
