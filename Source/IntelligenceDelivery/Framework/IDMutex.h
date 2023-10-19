// Scientific Ways

#pragma once

#include "CoreMinimal.h"

enum class ELockType : uint8
{
	Unlocked,
	ReadOnly,
	Locked
};

/**
 * 
 */
class INTELLIGENCEDELIVERY_API IDMutex
{
public:

	IDMutex();

	~IDMutex();

	void LockForReadOnly();

	void Lock() { LockType = ELockType::Locked; }

	void TryUnlock();

	bool IsReadingAllowed() { return LockType == ELockType::Unlocked || LockType == ELockType::ReadOnly; }

	bool IsLocked() { return LockType == ELockType::ReadOnly || LockType == ELockType::Locked; }

protected:

	ELockType LockType;

	int32 LockForReadOnlyNum;
};
