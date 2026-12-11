#pragma once

#include "CoreMinimal.h"

namespace EvnFormat
{
	/** 490272 -> "490,272", 1.47 -> "1.47". Comma every 3 digits, never culture-dependent. */
	inline FString WithCommas(double Value, int32 Decimals = 0)
	{
		const bool bNegative = Value < 0.0;
		const FString Number = FString::Printf(TEXT("%.*f"), Decimals, FMath::Abs(Value));

		FString IntPart = Number, FracPart;
		Number.Split(TEXT("."), &IntPart, &FracPart);

		FString Grouped;
		for (int32 Index = 0; Index < IntPart.Len(); ++Index)
		{
			if (Index > 0 && (IntPart.Len() - Index) % 3 == 0) { Grouped.AppendChar(TEXT(',')); }
			Grouped.AppendChar(IntPart[Index]);
		}
		if (Decimals > 0) { Grouped += TEXT(".") + FracPart; }
		return bNegative ? TEXT("-") + Grouped : Grouped;
	}

	/** 1800 -> "$1,800" */
	inline FString Money(double Value)
	{
		return TEXT("$") + WithCommas(Value, 0);
	}

	/** 0.92 -> "92%" */
	inline FString Percent(float Value01)
	{
		return FString::Printf(TEXT("%d%%"), FMath::RoundToInt(Value01 * 100.f));
	}
}
