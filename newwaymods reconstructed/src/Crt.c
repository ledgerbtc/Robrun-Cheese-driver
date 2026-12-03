#include "Driver.h"

PVOID ReconstructedMemset(PVOID Destination, int Value, SIZE_T Count)
{
    PUCHAR d = (PUCHAR)Destination;
    SIZE_T i;
    for (i = 0; i < Count; i++)
        d[i] = (UCHAR)Value;
    return Destination;
}

PVOID ReconstructedMemcpy(PVOID Destination, const VOID *Source, SIZE_T Count)
{
    PUCHAR d = (PUCHAR)Destination;
    const UCHAR *s = (const UCHAR *)Source;
    SIZE_T i;
    for (i = 0; i < Count; i++)
        d[i] = s[i];
    return Destination;
}
