// Scientific Ways

#pragma once

#include "RedaktorModule.h"

class FMapActorDetails : public IDetailCustomization
{

public:

	static TSharedRef<IDetailCustomization> MakeInstance();

	//~ Begin IDetailCustomization Interface
	virtual void CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder) override;
	//~ End IDetailCustomization Interface

private:

	void AddStaticMeshCategory(IDetailLayoutBuilder& InDetailBuilder);

	void AddMapActorBaseCategory(IDetailLayoutBuilder& InDetailBuilder);

	void AddMapActorCategory(IDetailLayoutBuilder& InDetailBuilder);
};
