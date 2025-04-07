#include "AFeb25Editor.h"

#include "DetailCustomization/JWGameDetailsCustomization.h"

#define LOCTEXT_NAMESPACE "FAFeb25EditorModule"

DEFINE_LOG_CATEGORY(LogFebEditor);

// todo: add MyActor, replace these with my versions. Namespace?
static const TArray<FName> CustomLayoutClasses =
{
	TEXT("ModularAIController"),
	TEXT("ModularCharacter"),
	TEXT("ModularGameModeBase"),
	TEXT("ModularGameStateBase"),
	TEXT("ModularPawn"),
	TEXT("ModularPlayerController"),
	TEXT("ModularPlayerState"),
	TEXT("CommonishLocalPlayer"),
	TEXT("CommonishGameInstance"),
	TEXT("GameFrameworkComponent"),
};

void FAFeb25EditorModule::StartupModule()
{
	FPropertyEditorModule& PropertyEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	for (const FName ClassName : CustomLayoutClasses)
	{
		UE_LOG(LogFebEditor, Log, TEXT("%s is registered for custom class layout"), *ClassName.ToString());
		PropertyEditorModule.RegisterCustomClassLayout(
			ClassName, FOnGetDetailCustomizationInstance::CreateStatic(&FJWGameDetailsCustomization::MakeInstance));
	}
	PropertyEditorModule.NotifyCustomizationModuleChanged();
}

void FAFeb25EditorModule::ShutdownModule()
{
	if (FModuleManager::Get().IsModuleLoaded("PropertyEditor"))
	{
		for (const FName ClassName : CustomLayoutClasses)
		{
			FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
			PropertyEditorModule.UnregisterCustomClassLayout(ClassName);
		}
	}
}

IMPLEMENT_MODULE(FAFeb25EditorModule, AFeb25Editor)

#undef LOCTEXT_NAMESPACE
