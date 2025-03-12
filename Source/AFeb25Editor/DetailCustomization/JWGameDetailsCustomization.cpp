// Copyright Just Wingin It Games


#include "JWGameDetailsCustomization.h"

#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"

// My Categories
static const FName Category_Transform = TEXT("Transform");

static const FName Category_Info = TEXT("Info");
static const FName Category_UserOpt = TEXT("UserOptions");
static const FName Category_UserOptFunc = TEXT("UserOptionsFunctions");
static const FName Category_UserOptEvt = TEXT("UserOptionsEvents");

TSharedRef<IDetailCustomization> FJWGameDetailsCustomization::MakeInstance()
{
	return MakeShareable(new FJWGameDetailsCustomization);
}

void FJWGameDetailsCustomization::CustomizeDetails(IDetailLayoutBuilder& DetailLayout)
{
	DetailLayout.SortCategories([&DetailLayout](const TMap<FName, IDetailCategoryBuilder*>& CategoryMap)
	{
		for (const TPair<FName, IDetailCategoryBuilder*>& Pair : CategoryMap)
		{
			IDetailCategoryBuilder* Category = Pair.Value;
			int32 SortOrder = Category->GetSortOrder();
			const FName CategoryName = Pair.Key;

			if (CategoryName == "Info")
			{
				SortOrder += 1;
				Category->InitiallyCollapsed(true);
				DetailLayout.EditCategory(CategoryName, FText::GetEmpty(), ECategoryPriority::Important);
			}
			else if (CategoryName == "UserOptions")
			{
				SortOrder += 10;
				DetailLayout.EditCategory(CategoryName, FText::GetEmpty(), ECategoryPriority::Important);
			}
			else if (CategoryName == "UserOptionsFunctions")
			{
				SortOrder += 20;
				DetailLayout.EditCategory(CategoryName, FText::GetEmpty(), ECategoryPriority::Important);
			}
			else if (CategoryName == "UserOptionsEvents")
			{
				SortOrder += 30;
				DetailLayout.EditCategory(CategoryName, FText::GetEmpty(), ECategoryPriority::Important);
			}
			else
			{
				if (CategoryName == "Default")
				{
					SortOrder += 90;
				}
				else
				{
					SortOrder += 100;
				}
			}

			Category->SetSortOrder(SortOrder);
		}
	});
}

// todo remove this
/*
void FJWGameDetailsCustomization::CustomizeDetails(IDetailLayoutBuilder& DetailLayout)
{
	TArray<FName> CategoryNames;
	DetailLayout.GetCategoryNames(CategoryNames);


	DetailLayout.SortCategories()


	

	for (const FName& CategoryName : CategoryNames)
	{
		// maybe skip some like Transform
		if (CategoryName == Category_Transform) { continue; }
		DetailLayout.HideCategory(CategoryName);
	}

	// readd if needed
	// if (CategoryNames.Contains(Category_Transform))
	// {
	// 	DetailLayout.EditCategory(Category_Transform, FText::FromString("Transform"), ECategoryPriority::Transform);
	// }


	// add mine
	if (CategoryNames.Contains(Category_Info))
	{
		DetailLayout.EditCategory(Category_Info, FText::FromString("Info"), ECategoryPriority::Important);
	}
	if (CategoryNames.Contains(Category_UserOpt))
	{
		DetailLayout.EditCategory(Category_UserOpt, FText::FromString("User Options"), ECategoryPriority::Important);
	}
	if (CategoryNames.Contains(Category_UserOptFunc))
	{
		DetailLayout.EditCategory(Category_UserOptFunc, FText::FromString("User Options Functions"), ECategoryPriority::Important);
	}
	if (CategoryNames.Contains(Category_UserOptEvt))
	{
		DetailLayout.EditCategory(Category_UserOptEvt, FText::FromString("User Options Events"), ECategoryPriority::Important);
	}


	for (const FName& CategoryName : CategoryNames)
	{
		// Skip the ones we already added
		if (CategoryName == Category_Transform ||
			CategoryName == Category_Info ||
			CategoryName == Category_UserOpt ||
			CategoryName == Category_UserOptFunc ||
			CategoryName == Category_UserOptEvt)
		{
			continue;
		}
	
		// Re-add them in the original order
		DetailLayout.EditCategory(CategoryName);
	}

	
}*/
