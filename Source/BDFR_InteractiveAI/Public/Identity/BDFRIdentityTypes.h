#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BDFRIdentityTypes.generated.h"

USTRUCT(BlueprintType)
struct BDFR_INTERACTIVEAI_API FBDFRIdentityRecord
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    FGuid PersistentId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    FText GivenName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    FText FamilyName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    FText Nickname;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    FText Title;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    FName CultureId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    FGuid ParentAId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    FGuid ParentBId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="BDFR|Identity")
    int32 IdentityRevision = 1;
};

UCLASS(BlueprintType)
class BDFR_INTERACTIVEAI_API UBDFRNameDatabase : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="BDFR|Naming")
    FName CultureId;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="BDFR|Naming")
    TArray<FText> GivenNames;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="BDFR|Naming")
    TArray<FText> FamilyNames;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="BDFR|Naming")
    TArray<FText> Nicknames;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="BDFR|Naming")
    bool bInheritFamilyNameFromParentA = true;
};
