#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Identity/BDFRIdentityTypes.h"
#include "BDFRIdentityComponent.generated.h"

UCLASS(ClassGroup=(BDFR), meta=(BlueprintSpawnableComponent))
class BDFR_INTERACTIVEAI_API UBDFRIdentityComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UBDFRIdentityComponent();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, SaveGame, Category="BDFR|Identity")
    FBDFRIdentityRecord Identity;

    UFUNCTION(BlueprintCallable, Category="BDFR|Identity")
    void GenerateIdentity(UBDFRNameDatabase* Database);

    UFUNCTION(BlueprintCallable, Category="BDFR|Identity")
    void InitializeChildIdentity(UBDFRNameDatabase* Database, const FBDFRIdentityRecord& ParentA, const FBDFRIdentityRecord& ParentB);

    UFUNCTION(BlueprintCallable, Category="BDFR|Identity")
    void SetIdentity(const FBDFRIdentityRecord& NewIdentity);

    UFUNCTION(BlueprintPure, Category="BDFR|Identity")
    FText GetDisplayName() const;

    UFUNCTION(BlueprintPure, Category="BDFR|Identity")
    FGuid GetPersistentId() const { return Identity.PersistentId; }
};
