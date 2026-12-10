#include "PaintFinish.h"

#define LOCTEXT_NAMESPACE "PaintFinish"

FText PaintFinish::GetDisplayName(EPaintFinish InFinish)
{
	switch (InFinish)
	{
	case EPaintFinish::Solid:    return LOCTEXT("Solid", "Solid");
	case EPaintFinish::Metallic: return LOCTEXT("Metallic", "Metallic");
	case EPaintFinish::Matte:    return LOCTEXT("Matte", "Matte");
	case EPaintFinish::Pearl:    return LOCTEXT("Pearl", "Pearl");
	default:                     return FText::GetEmpty();
	}
}

#undef LOCTEXT_NAMESPACE
