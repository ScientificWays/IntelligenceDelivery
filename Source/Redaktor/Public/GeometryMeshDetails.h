// Scientific Ways

#pragma once

#include "RedaktorModule.h"

class FGeometryMeshDetails : public IDetailCustomization
{

public:

	static TSharedRef<IDetailCustomization> MakeInstance();

//~ Begin Customize
public:
	void CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder) override; // IDetailCustomization
//~ End Customize
};
