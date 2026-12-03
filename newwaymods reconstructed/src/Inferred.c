#include "Driver.h"

PFN_Unk_InitString    g_pUnk_InitString    = NULL;
PFN_Unk_CreateDevice  g_pUnk_CreateDevice  = NULL;
PFN_Unk_LinkNames     g_pUnk_LinkNames     = NULL;
PFN_Unk_DeleteDevice  g_pUnk_DeleteDevice  = NULL;
PFN_Unk_Free          g_pUnk_Free          = NULL;

UNICODE_STRING g_SymlinkName = { 0, 0, NULL };
UNICODE_STRING g_DeviceName  = { 0, 0, NULL };

#define RECONSTRUCTED_DEVICE_NAME  L"\\Device\\niggerSYS"
#define RECONSTRUCTED_SYMLINK_NAME L"\\??\\niggerSYS"
#define RECONSTRUCTED_POOL_TAG     'RcnS'


static VOID ReconstructedInitUnicodeString(PVOID Str)
{
    PUNICODE_STRING u = (PUNICODE_STRING)Str;
    static const WCHAR name[] = RECONSTRUCTED_SYMLINK_NAME;
    SIZE_T bytes = sizeof(name);
    PWSTR buf;

    if (u->Buffer != NULL)
        RtlFreeUnicodeString(u);

    u->Length = 0;
    u->MaximumLength = 0;
    u->Buffer = NULL;

    buf = (PWSTR)ExAllocatePool2(POOL_FLAG_NON_PAGED, bytes, RECONSTRUCTED_POOL_TAG);
    if (buf != NULL)
    {
        RtlCopyMemory(buf, name, bytes);
        u->Buffer = buf;
        u->Length = (USHORT)(bytes - sizeof(WCHAR));
        u->MaximumLength = (USHORT)bytes;
    }
}


VOID DriverSecondaryInitialize(VOID)
{
    RtlInitUnicodeString(&g_DeviceName, RECONSTRUCTED_DEVICE_NAME);

    g_pUnk_InitString   = ReconstructedInitUnicodeString;             
    g_pUnk_CreateDevice = (PFN_Unk_CreateDevice)IoCreateDevice;     
    g_pUnk_LinkNames    = (PFN_Unk_LinkNames)IoCreateSymbolicLink;   
    g_pUnk_DeleteDevice = (PFN_Unk_DeleteDevice)IoDeleteDevice;     
    g_pUnk_Free         = (PFN_Unk_Free)RtlFreeUnicodeString;         

    g_DriverInitFlag = (PVOID)1;
}

NTSTATUS DispatchStub(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
    (void)(DeviceObject);

    if (Irp != NULL)
    {
        Irp->IoStatus.Status = STATUS_SUCCESS;
        Irp->IoStatus.Information = 0;
        IoCompleteRequest(Irp, 0);
    }

    return STATUS_SUCCESS;
}

PVOID ResolveKernelApiA(VOID)
{
    return NULL;
}

PVOID ResolveKernelApiB(VOID)
{
    return NULL;
}


PVOID ResolveKernelApiC(PVOID ModuleBase, PVOID Name, BOOLEAN Unknown, PVOID *Out)
{
    PVOID resolved;
    (void)Unknown;

    resolved = KernelGetProcAddress(ModuleBase, (const char *)Name);
    if (Out != NULL)
        *Out = resolved;
    return resolved;
}

PVOID ResolveKernelApiD(VOID)
{
    return NULL;
}
