// Scientific Ways

#include "Framework/IDMutex.h"

IDMutex::IDMutex()
{
	LockType = ELockType::Unlocked;

	LockForReadOnlyNum = 0;
}

IDMutex::~IDMutex()
{

}

void IDMutex::LockForReadOnly()
{
	LockType = ELockType::ReadOnly;

	LockForReadOnlyNum++;
}

void IDMutex::Lock()
{
	LockType = ELockType::Locked;
}

void IDMutex::TryUnlock()
{
	if (LockForReadOnlyNum <= 1)
	{
		LockType = ELockType::Unlocked;

		LockForReadOnlyNum = 0;
	}
	else// if (LockType == ELockType::ReadOnly)
	{
		LockForReadOnlyNum--;
	}
}
