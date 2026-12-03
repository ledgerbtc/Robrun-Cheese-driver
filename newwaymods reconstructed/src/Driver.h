#pragma once
#include <ntddk.h>

extern PVOID  g_NtoskrnlBase;
extern PVOID  g_KeCapturePersistentThreadStateData;
extern PVOID  g_KeCapturePersistentThreadState;
extern PVOID  g_MmGetPhysicalMemoryRanges;
extern PVOID  g_RtlCopyMemory;
extern ULONG_PTR g_PhysicalMemoryRanges[4096];
extern ULONG_PTR g_PhysicalMemoryRangeCount;
extern PVOID  g_PhysicalMemoryRangesPtr;
extern PVOID  g_DriverInitFlag;

extern PVOID  g_DispatchSlot0;
extern PVOID  g_DispatchSlot1;
extern PVOID  g_DispatchSlot2;
extern PVOID  g_DispatchSlot3;

typedef VOID    (*PFN_Unk_InitString)(PVOID);
typedef NTSTATUS(*PFN_Unk_CreateDevice)(PDRIVER_OBJECT, ULONG, PUNICODE_STRING, ULONG, ULONG, BOOLEAN, PDEVICE_OBJECT *);
typedef NTSTATUS(*PFN_Unk_LinkNames)(PUNICODE_STRING, PUNICODE_STRING);
typedef VOID    (*PFN_Unk_DeleteDevice)(PDEVICE_OBJECT);
typedef VOID    (*PFN_Unk_Free)(PVOID);

extern PFN_Unk_InitString    g_pUnk_InitString;
extern PFN_Unk_CreateDevice  g_pUnk_CreateDevice;
extern PFN_Unk_LinkNames     g_pUnk_LinkNames;
extern PFN_Unk_DeleteDevice  g_pUnk_DeleteDevice;
extern PFN_Unk_Free          g_pUnk_Free;

extern UNICODE_STRING g_SymlinkName;
extern UNICODE_STRING g_DeviceName;

PVOID ResolveKernelApiA(VOID);
PVOID ResolveKernelApiB(VOID);
PVOID ResolveKernelApiC(PVOID, PVOID, BOOLEAN, PVOID *);
PVOID ResolveKernelApiD(VOID);

PVOID  FindNtoskrnlBase(VOID);
PVOID  KernelGetProcAddress(PVOID ModuleBase, const char *Name);
PVOID  ResolveKeCapturePersistentThreadState(VOID);
PVOID  ResolveMmGetPhysicalMemoryRangesAndCall(VOID);
PVOID  ResolveRtlCopyMemoryAndCopy(PVOID Destination, PVOID Source, SIZE_T Length);
NTSTATUS DriverReinitialize(PDRIVER_OBJECT DriverObject);
NTSTATUS DispatchStub(PDEVICE_OBJECT DeviceObject, PIRP Irp);
VOID   DriverSecondaryInitialize(VOID);
VOID   DriverUnload(PDRIVER_OBJECT DriverObject);
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath);

PVOID  ReconstructedMemset(PVOID Destination, int Value, SIZE_T Count);
PVOID  ReconstructedMemcpy(PVOID Destination, const VOID *Source, SIZE_T Count);

