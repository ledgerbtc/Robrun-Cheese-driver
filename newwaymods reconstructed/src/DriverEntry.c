#include "Driver.h"
//nigga this shit ass sorry and like 20% of it is missing
#define STATUS_SUCCESS              ((NTSTATUS)0x00000000L)

PVOID      g_DriverInitFlag = NULL;
ULONG_PTR  g_PhysicalMemoryRangeCount = 0;
ULONG_PTR  g_PhysicalMemoryRanges[4096] = { 0 };
PVOID      g_PhysicalMemoryRangesPtr = NULL;
PVOID      g_DispatchSlot0 = NULL;
PVOID      g_DispatchSlot1 = NULL;
PVOID      g_DispatchSlot2 = NULL;
PVOID      g_DispatchSlot3 = NULL;

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    PVOID v3;
    NTSTATUS v4;

    (void)(RegistryPath);

    g_NtoskrnlBase = FindNtoskrnlBase();
    if (g_NtoskrnlBase == NULL)
        return STATUS_NOT_SUPPORTED;

    if (g_DriverInitFlag != NULL)
        return STATUS_NOT_SUPPORTED;

    g_PhysicalMemoryRangesPtr = ResolveKeCapturePersistentThreadState();
    if (g_PhysicalMemoryRangesPtr == NULL)
        return STATUS_NOT_SUPPORTED;

    v3 = ResolveMmGetPhysicalMemoryRangesAndCall();
    if (v3 == NULL)
        return STATUS_NOT_SUPPORTED;

    v4 = STATUS_NOT_SUPPORTED;
    if ((ULONG_PTR)(g_PhysicalMemoryRangeCount - 1) >= 0xFFFFFFFFFFFFFDFFULL)
    {
        ResolveRtlCopyMemoryAndCopy(
            &g_PhysicalMemoryRanges[2 * g_PhysicalMemoryRangeCount + 2],
            v3,
            0x2000);

        g_PhysicalMemoryRangeCount += 512;

        ExFreePool(v3);

        DriverSecondaryInitialize();

        DriverReinitialize(DriverObject);

        return STATUS_SUCCESS;
    }

    return v4;
}



