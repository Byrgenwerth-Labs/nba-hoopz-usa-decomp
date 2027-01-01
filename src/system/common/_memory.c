// _memory.c -- a heap of the game's own. Nothing calls MemInit(), so it stays empty; the game takes its memory from malloc() and memalign().

#include "common.h"

#define CHECK_SUM 0x12345678                               // our name

unsigned long MemoryFree = 0;
unsigned long MemoryAlloc = 0;
void *MemoryHeap;
MEMSTRUCT *FreeMemList;                                    // the free pieces, in the order of their addresses. A piece begins with its MEMSTRUCT.
MEMSTRUCT *UsedMemList;                                    // those in use
unsigned long MemoryHeapSize;

/*
================
assert

Does nothing
================
*/
void assert(int Param, char *Str)
{
}

/*
================
euro_realloc

Memory_Realloc() for a size that is rounded up to 4 bytes. packet may be NULL.
================
*/
void *euro_realloc(void *packet, size_t size)
{
    void *a;

    size = (size + 3) & ~3;
    if (!packet) {
        a = Memory_Alloc(size, 0);
    } else {
        a = Memory_Realloc(packet, size);
    }
    return a;
}

/*
================
MemInit

Makes the heap: one free piece of the whole size
================
*/
void MemInit(void *Heap, unsigned long HeapSize)
{
    MemoryHeapSize = HeapSize;
    MemoryHeap = Heap;

    MemoryFree = HeapSize;
    MemoryAlloc = 0;

    FreeMemList = Heap;
    UsedMemList = NULL;
    Memory_SetMemStruct(Heap, HeapSize, NULL, 0);
}

/*
================
Memory_Alloc

Returns NULL when no piece is large enough. Ident is kept with the piece, and nothing looks at it.
================
*/
void *Memory_Alloc(unsigned long Size, IDENT Ident)
{
    MEMSTRUCT *MemStruct;

    if (Size == 0) {
        return NULL;
    }

    MemStruct = Memory_FindMemStructForAlloc(Size, Ident);
    MemoryFree -= Size;                                    // BUG: even when there was no piece
    MemoryAlloc += Size;
    if (MemStruct) {
        return MemStruct + 1;
    }
    return NULL;
}

/*
================
Memory_Free
================
*/
void Memory_Free(void *Ptr)
{
    MEMSTRUCT *MemStruct = (MEMSTRUCT *) Ptr - 1;

    MemoryFree += MemStruct->Size;                         // BUG: this size has the header in it, that of Memory_Alloc() hasn't
    MemoryAlloc -= MemStruct->Size;
    if (Memory_RemoveMemStructFromUsedList(MemStruct)) {
        Memory_AddMemStructIntoFreeList(MemStruct);
    }
}

/*
================
Memory_Realloc

Changes the size of a piece, which may move. Returns NULL when Ptr isn't a piece in use.
================
*/
void *Memory_Realloc(void *Ptr, unsigned long Size)
{
    MEMSTRUCT *MemStruct;
    MEMSTRUCT *UsedStruct;
    MEMSTRUCT *PrevStruct;
    unsigned long SizeIncHeader;

    if (!Ptr) {
        return Memory_Alloc(Size, 0);
    }

    MemStruct = (MEMSTRUCT *) Ptr - 1;
    if (Memory_FindMemStruct(MemStruct, &UsedStruct, &PrevStruct)) {
        MemoryFree += MemStruct->Size - Size;
        MemoryAlloc -= MemStruct->Size + Size;             // BUG: a minus was meant, as in the line above
        SizeIncHeader = Memory_SizeAddHeader(Size);
        if (SizeIncHeader < MemStruct->Size) {
            Ptr = Memory_Realloc_Smaller(MemStruct, SizeIncHeader);
        } else if (SizeIncHeader > MemStruct->Size) {
            Ptr = Memory_Realloc_Larger(MemStruct, Size);
        }
    } else {
        Ptr = NULL;
    }
    return Ptr;
}

/*
================
Memory_Copy
================
*/
void Memory_Copy(void *Dest, void *Src, unsigned long Size)
{
    memcpy(Dest, Src, Size);
}

/*
================
Memory_GetFreeMemory

Returns the size of all free pieces together
================
*/
unsigned long Memory_GetFreeMemory(void)
{
    MEMSTRUCT *MemStruct;
    unsigned long Size;

    MemStruct = FreeMemList;
    Size = 0;
    while (MemStruct) {
        Size += MemStruct->Size;
        MemStruct = MemStruct->Next;
    }
    return Size;
}

/*
================
Memory_RunCheckSums

Goes through both lists. The checks themselves aren't in this version.
================
*/
void Memory_RunCheckSums(char *String)
{
    MEMSTRUCT *FreeStruct;
    MEMSTRUCT *UsedStruct;

    FreeStruct = FreeMemList;
    UsedStruct = UsedMemList;
    while (FreeStruct) {
        FreeStruct = FreeStruct->Next;
    }
    while (UsedStruct) {
        UsedStruct = UsedStruct->Next;
    }
}

/*
================
Memory_SetMemStruct
================
*/
void Memory_SetMemStruct(MEMSTRUCT *MemStruct, unsigned long Size, MEMSTRUCT *Next, IDENT Ident)
{
    MemStruct->CheckSum = CHECK_SUM;
    MemStruct->Size = Size;
    MemStruct->Next = Next;
    MemStruct->Ident = Ident;
}

/*
================
Memory_SizeAddHeader

Returns how large a piece must be for Size bytes: with its header, and rounded up to 64 bytes
================
*/
unsigned long Memory_SizeAddHeader(unsigned long Size)
{
    Size += sizeof(MEMSTRUCT) + 64;
    return Size & ~63;
}

/*
================
Memory_FindMemStructForAlloc

Takes the first free piece that is large enough and puts it into the list of those in use. What is too much stays free, if there is room for more than a header.
================
*/
MEMSTRUCT *Memory_FindMemStructForAlloc(unsigned long Size, IDENT Ident)
{
    MEMSTRUCT *FreeStruct;
    MEMSTRUCT *PrevStruct;
    MEMSTRUCT *MemStruct;
    MEMSTRUCT *PrevMemStruct;
    MEMSTRUCT *NextStruct;
    unsigned long SizeIncHeader;
    MEMSTRUCT *BeginSoFar;

    SizeIncHeader = Memory_SizeAddHeader(Size);
    FreeStruct = FreeMemList;
    PrevStruct = NULL;
    MemStruct = NULL;
    PrevMemStruct = NULL;
    BeginSoFar = (MEMSTRUCT *) -1;
    while (FreeStruct) {
        if (FreeStruct->Size >= SizeIncHeader) {
            if (FreeStruct < BeginSoFar) {
                BeginSoFar = FreeStruct;
                PrevMemStruct = PrevStruct;
                MemStruct = FreeStruct;
            }
        }
        PrevStruct = FreeStruct;
        FreeStruct = FreeStruct->Next;
    }

    if (MemStruct) {
        if (MemStruct->Size - SizeIncHeader > sizeof(MEMSTRUCT)) {
            NextStruct = (MEMSTRUCT *) ((char *) MemStruct + SizeIncHeader);
            Memory_SetMemStruct(NextStruct, MemStruct->Size - SizeIncHeader, MemStruct->Next, 0);
            MemStruct->Next = NextStruct;
            MemStruct->Size = SizeIncHeader;
        }

        if (PrevMemStruct) {
            PrevMemStruct->Next = MemStruct->Next;
        } else {
            FreeMemList = MemStruct->Next;
        }
        MemStruct->Next = UsedMemList;
        UsedMemList = MemStruct;
        MemStruct->Ident = Ident;
        return MemStruct;
    }
    return NULL;
}

/*
================
Memory_FindMemStruct

Looks for a piece among those in use. Returns 1 when it is there, and in RetPrevStruct the one in front of it, NULL for the first.
================
*/
int Memory_FindMemStruct(MEMSTRUCT *MemStruct, MEMSTRUCT **RetMemStruct, MEMSTRUCT **RetPrevStruct)
{
    MEMSTRUCT *UsedStruct;
    MEMSTRUCT *PrevStruct;
    int FoundMatch;

    UsedStruct = UsedMemList;
    PrevStruct = NULL;
    FoundMatch = 0;
    while (UsedStruct && !FoundMatch) {
        if (MemStruct == UsedStruct) {
            FoundMatch = 1;
        } else {
            PrevStruct = UsedStruct;
            UsedStruct = UsedStruct->Next;
        }
    }

    if (FoundMatch) {
        *RetMemStruct = UsedStruct;
        *RetPrevStruct = PrevStruct;
        return 1;
    }
    *RetPrevStruct = NULL;
    *RetMemStruct = NULL;
    return 0;
}

/*
================
Memory_RemoveMemStructFromUsedList

Returns 0 when the piece isn't in use
================
*/
int Memory_RemoveMemStructFromUsedList(MEMSTRUCT *MemStruct)
{
    MEMSTRUCT *UsedStruct;
    MEMSTRUCT *PrevStruct;

    if (Memory_FindMemStruct(MemStruct, &UsedStruct, &PrevStruct)) {
        if (PrevStruct) {
            PrevStruct->Next = MemStruct->Next;
        } else {
            UsedMemList = MemStruct->Next;
        }
        return 1;
    }
    return 0;
}

/*
================
Memory_AddMemStructIntoFreeList

Puts a piece among the free ones, in the order of the addresses, and joins it with its neighbours
================
*/
void Memory_AddMemStructIntoFreeList(MEMSTRUCT *MemStruct)
{
    MEMSTRUCT *FreeStruct;
    MEMSTRUCT *PrevStruct;
    int FoundMatch;

    FreeStruct = FreeMemList;
    PrevStruct = NULL;
    FoundMatch = 0;
    while (FreeStruct && !FoundMatch) {
        if (MemStruct < FreeStruct) {
            FoundMatch = 1;
        } else {
            PrevStruct = FreeStruct;
            FreeStruct = FreeStruct->Next;
        }
    }

    if (FoundMatch) {
        if (PrevStruct) {
            MemStruct->Next = PrevStruct->Next;
            PrevStruct->Next = MemStruct;
        } else {
            MemStruct->Next = FreeMemList;
            FreeMemList = MemStruct;
        }
    } else {
        if (PrevStruct) {
            PrevStruct->Next = MemStruct;
        } else {
            FreeMemList = MemStruct;
        }
        MemStruct->Next = NULL;
    }
    Memory_CheckFreeMemStructsForMerging();
}

/*
================
Memory_CheckFreeMemStructsForMerging

Makes one piece of free ones that touch each other
================
*/
void Memory_CheckFreeMemStructsForMerging(void)
{
    MEMSTRUCT *FreeStruct;

    FreeStruct = FreeMemList;
    if (FreeStruct) {
        while (FreeStruct->Next) {
            if ((unsigned long) FreeStruct + FreeStruct->Size == (unsigned long) FreeStruct->Next) {
                FreeStruct->Size += FreeStruct->Next->Size;
                FreeStruct->Next = FreeStruct->Next->Next;
            } else {
                FreeStruct = FreeStruct->Next;
            }
        }
    }
}

/*
================
Memory_Realloc_Smaller

Makes a piece smaller and gives back its end
================
*/
void *Memory_Realloc_Smaller(MEMSTRUCT *MemStruct, unsigned long Size)
{
    MEMSTRUCT *FreeStruct;

    FreeStruct = (MEMSTRUCT *) ((char *) MemStruct + Size);
    Memory_SetMemStruct(FreeStruct, MemStruct->Size - Size, NULL, 0);
    MemStruct->Size = Size;
    Memory_AddMemStructIntoFreeList(FreeStruct);
    return MemStruct + 1;
}

/*
================
Memory_Realloc_Larger

Takes a new, larger piece for the old one
================
*/
void *Memory_Realloc_Larger(MEMSTRUCT *MemStruct, unsigned long Size)
{
    void *Ptr;
    void *SrcPtr;

    SrcPtr = MemStruct - 1;                                // BUG: the data stand behind the header, at MemStruct + 1
    Ptr = Memory_Alloc(Size, MemStruct->Ident);
    Memory_Copy(SrcPtr, Ptr, Size);                        // BUG: the wrong way round, the new piece is copied over the old one
    Memory_Free(SrcPtr);
    return Ptr;
}
