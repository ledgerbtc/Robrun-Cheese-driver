#include "Driver.h"

#define DRV_MAJORFUNCTION_OFFSET 0x70
#define DRV_UNLOAD_OFFSET        0x68
#define DRV_DEVICE_OFFSET        0x08
#define DEV_FLAGS_OFFSET         0x30
#define DEVICE_FLAG_INITIALIZING 0x80
#define DEVICE_FLAG_DO_BUFFERED_IO 0x0004

#define DEVICE_TYPE_VALUE        18
#define DEVICE_CHARACTERISTICS   256
#define DEVICE_EXCLUSIVE         0

VOID DriverUnload(PDRIVER_OBJECT DriverObject);

NTSTATUS DriverReinitialize(PDRIVER_OBJECT DriverObject)
{
    NTSTATUS status;
    NTSTATUS linkStatus;
    PDEVICE_OBJECT DeviceObject = NULL;
    ULONG *flags;
    UCHAR *major;
    ULONG i;

    g_pUnk_InitString(&g_SymlinkName);

    status = g_pUnk_CreateDevice(
        DriverObject,
        0,
        &g_DeviceName,
        DEVICE_TYPE_VALUE,
        DEVICE_CHARACTERISTICS,
        DEVICE_EXCLUSIVE,
        &DeviceObject);

    if (status != STATUS_SUCCESS)
        return status;

    g_DispatchSlot0 = (PVOID)ResolveKernelApiA;
    g_DispatchSlot1 = (PVOID)ResolveKernelApiB;
    g_DispatchSlot2 = (PVOID)ResolveKernelApiC;
    g_DispatchSlot3 = (PVOID)ResolveKernelApiD;

    linkStatus = g_pUnk_LinkNames(&g_SymlinkName, &g_DeviceName);
    if (linkStatus != STATUS_SUCCESS)
    {
        g_pUnk_DeleteDevice(*(PDEVICE_OBJECT *)((PUCHAR)DriverObject + DRV_DEVICE_OFFSET));
        return linkStatus;
    }

    major = (PUCHAR)DriverObject + DRV_MAJORFUNCTION_OFFSET;
    for (i = 0; i < 27; i++)
    {
        ((PVOID *)major)[i] = (PVOID)DispatchStub;
    }

    ((PVOID *)major)[2]  = (PVOID)DispatchStub;
    ((PVOID *)major)[0]  = (PVOID)DispatchStub;
    ((PVOID *)major)[18] = (PVOID)DispatchStub;
    ((PVOID *)major)[14] = (PVOID)DispatchStub;
    ((PVOID *)major)[27] = (PVOID)DispatchStub;

    flags = (ULONG *)((PUCHAR)DeviceObject + DEV_FLAGS_OFFSET);
    *flags |= DEVICE_FLAG_DO_BUFFERED_IO;

    *(PVOID *)((PUCHAR)DriverObject + DRV_UNLOAD_OFFSET) = (PVOID)DriverUnload;

    *((PUCHAR)DeviceObject + DEV_FLAGS_OFFSET) &= ~DEVICE_FLAG_INITIALIZING;

    return STATUS_SUCCESS;
}

VOID DriverUnload(PDRIVER_OBJECT DriverObject)
{
    PDEVICE_OBJECT DeviceObject;

    if (g_SymlinkName.Buffer != NULL)
        IoDeleteSymbolicLink(&g_SymlinkName);

    g_pUnk_Free(&g_SymlinkName);

    DeviceObject = *(PDEVICE_OBJECT *)((PUCHAR)DriverObject + DRV_DEVICE_OFFSET);
    if (DeviceObject != NULL)
        g_pUnk_DeleteDevice(DeviceObject);
}
