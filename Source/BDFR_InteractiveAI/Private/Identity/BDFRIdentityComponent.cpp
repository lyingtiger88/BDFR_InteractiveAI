#include "Identity/BDFRIdentityComponent.h"

UBDFRIdentityComponent::UBDFRIdentityComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UBDFRIdentityComponent::GenerateIdentity(UBDFRNameDatabase* Database)
{
    const bool bHadIdentity = Identity.PersistentId.IsValid();
    if (!bHadIdentity) Identity.PersistentId = FGuid::NewGuid();
    if (!Database) return;
    Identity.CultureId = Database->CultureId;
    if (Database->GivenNames.Num() > 0) Identity.GivenName = Database->GivenNames[FMath::RandHelper(Database->GivenNames.Num())];
    if (Database->FamilyNames.Num() > 0) Identity.FamilyName = Database->FamilyNames[FMath::RandHelper(Database->FamilyNames.Num())];
    if (Database->Nicknames.Num() > 0 && FMath::FRand() < 0.2f) Identity.Nickname = Database->Nicknames[FMath::RandHelper(Database->Nicknames.Num())];
    Identity.IdentityRevision = bHadIdentity ? Identity.IdentityRevision + 1 : 1;
}

void UBDFRIdentityComponent::InitializeChildIdentity(UBDFRNameDatabase* Database, const FBDFRIdentityRecord& ParentA, const FBDFRIdentityRecord& ParentB)
{
    Identity.ParentAId = ParentA.PersistentId;
    Identity.ParentBId = ParentB.PersistentId;
    GenerateIdentity(Database);
    if (Database && Database->bInheritFamilyNameFromParentA && !ParentA.FamilyName.IsEmpty())
        Identity.FamilyName = ParentA.FamilyName;
    else if (!ParentB.FamilyName.IsEmpty())
        Identity.FamilyName = ParentB.FamilyName;
}

void UBDFRIdentityComponent::SetIdentity(const FBDFRIdentityRecord& NewIdentity)
{
    Identity = NewIdentity;
    if (!Identity.PersistentId.IsValid()) Identity.PersistentId = FGuid::NewGuid();
}

FText UBDFRIdentityComponent::GetDisplayName() const
{
    if (!Identity.Nickname.IsEmpty()) return Identity.Nickname;
    if (Identity.GivenName.IsEmpty()) return Identity.FamilyName;
    if (Identity.FamilyName.IsEmpty()) return Identity.GivenName;
    return FText::Format(NSLOCTEXT("BDFR", "FullNameFormat", "{0} {1}"), Identity.GivenName, Identity.FamilyName);
}
