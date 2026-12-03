#include "Driver.h"
#include <ntimage.h>

PVOID g_NtoskrnlBase = NULL;
PVOID g_KeCapturePersistentThreadStateData = NULL;
PVOID g_KeCapturePersistentThreadState = NULL;
PVOID g_MmGetPhysicalMemoryRanges = NULL;
PVOID g_RtlCopyMemory = NULL;

#define NTOSKRNL_MZ_MAGIC      0x5A4D
#define NTOSKRNL_PE_MAGIC      0x00004550
#define NTOSKRNL_OPT64_MAGIC   0x020B
#define PAGE_SIZE              0x1000

PVOID FindNtoskrnlBase(VOID)
{
    ULONG_PTR Idt = (ULONG_PTR)KeGetPcr()->IdtBase;
    ULONG_PTR Page = Idt & ~((ULONG_PTR)PAGE_SIZE - 1);

    for (;;)
    {
        ULONG_PTR Off;
        for (Off = 0; Off != 4089; Off++)
        {
            PUCHAR p = (PUCHAR)(Page + Off);
            if (p[0] == 0x48 && p[1] == 0x8D && p[2] == 0x1D && p[6] == 0xFF)
            {
                LONG Disp = *(volatile LONG *)(p + 3);
                if ((((USHORT)Page + (USHORT)Off + (USHORT)Disp + 7) & (PAGE_SIZE - 1)) == 0)
                {
                    return (PVOID)((Page & 0xFFFFFFFF00000000ULL) |
                                   (ULONG)(Off + Page + Disp + 7));
                }
            }
        }
        Page -= PAGE_SIZE;
    }
}

PVOID KernelGetProcAddress(PVOID ModuleBase, const char *Name)
{
    PUCHAR Base = (PUCHAR)ModuleBase;
    PIMAGE_DOS_HEADER Dos = (PIMAGE_DOS_HEADER)Base;
    PIMAGE_NT_HEADERS64 Nt;
    PIMAGE_EXPORT_DIRECTORY Exp;
    ULONG NumberOfNames, i;
    PULONG NameRvas;
    PUSHORT Ordinals;
    PULONG FuncRvas;

    if (Dos->e_magic != NTOSKRNL_MZ_MAGIC)
        return NULL;

    Nt = (PIMAGE_NT_HEADERS64)(Base + Dos->e_lfanew);
    if (Nt->Signature != NTOSKRNL_PE_MAGIC)
        return NULL;
    if (Nt->OptionalHeader.Magic != NTOSKRNL_OPT64_MAGIC)
        return NULL;

    Exp = (PIMAGE_EXPORT_DIRECTORY)(Base +
            Nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);
    if (Exp->AddressOfFunctions == 0 || Exp->AddressOfNames == 0 || Exp->AddressOfNameOrdinals == 0)
        return NULL;

    NumberOfNames = Exp->NumberOfNames;
    if ((LONG)NumberOfNames <= 0)
        return NULL;

    NameRvas  = (PULONG)(Base + Exp->AddressOfNames);
    Ordinals  = (PUSHORT)(Base + Exp->AddressOfNameOrdinals);
    FuncRvas  = (PULONG)(Base + Exp->AddressOfFunctions);

    for (i = 0; i < NumberOfNames; i++)
    {
        const char *Candidate = (const char *)(Base + NameRvas[i]);
        PUCHAR Func = Base + FuncRvas[Ordinals[i]];
        const char *a = Candidate, *b = Name;
        while (*a && *a == *b) { a++; b++; }
        if (*a == *b && *b == 0)
            return Func;
    }
    return NULL;
}

PVOID ResolveKeCapturePersistentThreadState(VOID)
{
    PUCHAR i;

    if (g_KeCapturePersistentThreadStateData)
        return g_KeCapturePersistentThreadStateData;

    if (g_KeCapturePersistentThreadState == NULL)
    {
        g_KeCapturePersistentThreadState =
            KernelGetProcAddress(g_NtoskrnlBase, "KeCapturePersistentThreadState");
        if (g_KeCapturePersistentThreadState == NULL)
            return NULL;
    }

    i = (PUCHAR)g_KeCapturePersistentThreadState + 3;
    while (!(i[-3] == 0x48 && i[-2] == 0x8B && i[-1] == 0x05))
        i++;

    g_KeCapturePersistentThreadStateData =
        *(PVOID *)((PUCHAR)i + *(volatile LONG *)i + 4);
    return g_KeCapturePersistentThreadStateData;
}

typedef PVOID (*PFN_MmGetPhysicalMemoryRanges)(VOID);

PVOID ResolveMmGetPhysicalMemoryRangesAndCall(VOID)
{
    if (g_MmGetPhysicalMemoryRanges == NULL)
    {
        g_MmGetPhysicalMemoryRanges =
            KernelGetProcAddress(g_NtoskrnlBase, "MmGetPhysicalMemoryRanges");
        if (g_MmGetPhysicalMemoryRanges == NULL)
            return NULL;
    }
    return ((PFN_MmGetPhysicalMemoryRanges)g_MmGetPhysicalMemoryRanges)();
}

typedef VOID (*PFN_RtlCopyMemory)(PVOID, const VOID *, SIZE_T);

PVOID ResolveRtlCopyMemoryAndCopy(PVOID Destination, PVOID Source, SIZE_T Length)
{
    if (g_RtlCopyMemory == NULL)
    {
        g_RtlCopyMemory = KernelGetProcAddress(g_NtoskrnlBase, "RtlCopyMemory");
        if (g_RtlCopyMemory == NULL)
            return NULL;
    }
    ((PFN_RtlCopyMemory)g_RtlCopyMemory)(Destination, Source, Length);
    return Destination;
}


