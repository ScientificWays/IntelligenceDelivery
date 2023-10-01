// Scientific Ways

#include "Mapping/PathNode.h"

APathNode::APathNode(const FObjectInitializer& InObjectInitializer)
	: Super(InObjectInitializer.DoNotCreateDefaultSubobject(TEXT("ArrowComponent")))
{
#if WITH_EDITORONLY_DATA
	if (!IsRunningCommandlet() && BillboardComponent != nullptr)
	{
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> BillboardTextureObject = ConstructorHelpers::FObjectFinderOptional<UTexture2D>(TEXT("Texture2D'/Game/Tools/Mapping/T_PathNode.T_PathNode'"));
		BillboardComponent->SetSprite(BillboardTextureObject.Get());
		BillboardComponent->SetMobility(EComponentMobility::Static);
	}
#endif // WITH_EDITORONLY_DATA
}

//~ Begin Editor
#if WITH_EDITOR
void APathNode::PostEditChangeProperty(FPropertyChangedEvent& InPropertyChangedEvent) // UObject
{
	Super::PostEditChangeProperty(InPropertyChangedEvent);

	if (InPropertyChangedEvent.Property)
	{
		const FName& PropertyName = InPropertyChangedEvent.Property->GetFName();

		/*if (PropertyName == GET_MEMBER_NAME_CHECKED(APathNode, PathPercentage))
		{
			PathFraction = PathPercentage * 0.01f;
		}
		else if (PropertyName == GET_MEMBER_NAME_CHECKED(APathNode, PathFraction))
		{
			PathPercentage = PathFraction * 100.0f;
		}*/
	}
}

void APathNode::EditorReplacedActor(AActor* InOldActor) // AActor
{
	Super::EditorReplacedActor(InOldActor);

	if (APathNode* OldPathNode = Cast<APathNode>(InOldActor))
	{
		PathPercentage = OldPathNode->PathPercentage;
		//PathFraction = OldPathNode->PathFraction;
	}
}
#endif // WITH_EDITOR
//~ End Editor

//~ Begin Initialize
void APathNode::PostInitializeComponents() // AActor
{
	Super::PostInitializeComponents();


}
//~ End Initialize
