#ifndef POOL_NX_OPTIN
#define POOL_NX_OPTIN 1
#endif
#include <ntddk.h>
#include <wdmsec.h>

// {4A8E91C2-53F4-4B21-9D8A-1C7F4B2A90E1}
static const GUID GUID_HYV_DEVICE_CLASS =
{ 0x4a8e91c2, 0x53f4, 0x4b21, { 0x9d, 0x8a, 0x1c, 0x7f, 0x4b, 0x2a, 0x90, 0xe1 } };

#define KUSER_SHARED_DATA_KERNEL_VA 0xFFFFF78000000000ULL
#define NT_BUILD_NUMBER_OFFSET      0x0260
#define DEFAULT_TARGET_BUILD        26200
#define MIN_VALID_BUILD             10240
#define MAX_VALID_BUILD             65535

#define IOCTL_PATCH_BUILD CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define HYV_POOL_TAG      'VyHv'

extern __declspec(dllimport) ULONG NtBuildNumber;

static UNICODE_STRING g_DeviceName = RTL_CONSTANT_STRING(L"\\Device\\WinVerPatch");
static UNICODE_STRING g_SymLinkName = RTL_CONSTANT_STRING(L"\\DosDevices\\WinVerPatch");
static PDEVICE_OBJECT g_DeviceObject = NULL;
static IO_REMOVE_LOCK g_RemoveLock;
static FAST_MUTEX     g_PatchMutex;
static BOOLEAN        g_SymLinkCreated = FALSE;
static volatile LONG  g_Unloading = 0;

static BOOLEAN SafeReadUlong(_In_ PVOID TargetAddress, _Out_ PULONG OutValue)
{
    *OutValue = 0;
    if (!TargetAddress || KeGetCurrentIrql() > APC_LEVEL || !MmIsAddressValid(TargetAddress))
    {
        return FALSE;
    }

    __try
    {
        *OutValue = *(volatile ULONG*)TargetAddress;
        return TRUE;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return FALSE;
    }
}

static NTSTATUS SafeWriteUlong(_In_ PVOID TargetAddress, _In_ ULONG Value, _In_ BOOLEAN AllowDirectFallback)
{
    if (!TargetAddress || KeGetCurrentIrql() > APC_LEVEL)
    {
        return STATUS_INVALID_PARAMETER;
    }

    if (!MmIsAddressValid(TargetAddress))
    {
        return STATUS_ADDRESS_NOT_ASSOCIATED;
    }

    NTSTATUS status = STATUS_UNSUCCESSFUL;
    PMDL pMdl = IoAllocateMdl(TargetAddress, sizeof(ULONG), FALSE, FALSE, NULL);
    if (pMdl)
    {
        __try
        {
            /*
             * Both KUSER_SHARED_DATA and nt!NtBuildNumber (.data) reside in non-paged
             * kernel memory. MmBuildMdlForNonPagedPool avoids PFN refcount issues from
             * MmProbeAndLockPages on fixed kernel pages and must NEVER be paired with
             * MmUnlockPages.
             */
            MmBuildMdlForNonPagedPool(pMdl);

            PVOID pMapped = MmMapLockedPagesSpecifyCache(
                pMdl,
                KernelMode,
                MmCached,
                NULL,
                FALSE,
                NormalPagePriority | MdlMappingNoExecute
            );

            if (pMapped)
            {
                NTSTATUS protStatus = MmProtectMdlSystemAddress(pMdl, PAGE_READWRITE);
                if (NT_SUCCESS(protStatus))
                {
                    InterlockedExchange((volatile LONG*)pMapped, (LONG)Value);
                    status = STATUS_SUCCESS;
                }
                else
                {
                    status = protStatus;
                }
                MmUnmapLockedPages(pMapped, pMdl);
            }
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            status = GetExceptionCode();
        }

        IoFreeMdl(pMdl);
    }

    if (!NT_SUCCESS(status) && AllowDirectFallback)
    {
        ULONG readBack = 0;
        if (SafeReadUlong(TargetAddress, &readBack))
        {
            if (readBack == Value)
            {
                return STATUS_SUCCESS;
            }
            /* Avoid raw writes on HVCI / write-protected mappings unless target is KUSER_SHARED_DATA */
            if ((ULONG_PTR)TargetAddress == (KUSER_SHARED_DATA_KERNEL_VA + NT_BUILD_NUMBER_OFFSET))
            {
                __try
                {
                    if (MmIsAddressValid(TargetAddress))
                    {
                        InterlockedExchange((volatile LONG*)TargetAddress, (LONG)Value);
                        status = STATUS_SUCCESS;
                    }
                }
                __except (EXCEPTION_EXECUTE_HANDLER)
                {
                    status = GetExceptionCode();
                }
            }
        }
    }

    return status;
}

static NTSTATUS WriteKernelBuild(_In_ ULONG newBuild)
{
    if (KeGetCurrentIrql() > APC_LEVEL)
    {
        return STATUS_INVALID_LEVEL;
    }

    if (newBuild < MIN_VALID_BUILD || newBuild > MAX_VALID_BUILD)
    {
        return STATUS_INVALID_PARAMETER;
    }

    ExAcquireFastMutex(&g_PatchMutex);

    PVOID pKUserBuild = (PVOID)(KUSER_SHARED_DATA_KERNEL_VA + NT_BUILD_NUMBER_OFFSET);
    ULONG prevKuser = 0;
    BOOLEAN hasPrevKuser = SafeReadUlong(pKUserBuild, &prevKuser);

    UNICODE_STRING routineName;
    RtlInitUnicodeString(&routineName, L"NtBuildNumber");
    PULONG pKernelNtBuild = (PULONG)MmGetSystemRoutineAddress(&routineName);
    if (!pKernelNtBuild)
    {
        pKernelNtBuild = &NtBuildNumber;
    }

    ULONG prevNtVal = 0;
    BOOLEAN readNtOk = SafeReadUlong((PVOID)pKernelNtBuild, &prevNtVal);

    NTSTATUS statusKuser = SafeWriteUlong(pKUserBuild, newBuild, TRUE);
    NTSTATUS statusNt = STATUS_UNSUCCESSFUL;

    if (NT_SUCCESS(statusKuser) && readNtOk)
    {
        ULONG combinedVal = (prevNtVal & 0xFFFF0000UL) | (newBuild & 0x0000FFFFUL);
        statusNt = SafeWriteUlong((PVOID)pKernelNtBuild, combinedVal, FALSE);
        if (!NT_SUCCESS(statusNt) && hasPrevKuser)
        {
            /* Roll back KUSER_SHARED_DATA so kernel and user shared view never diverge */
            SafeWriteUlong(pKUserBuild, prevKuser, TRUE);
        }
    }
    else if (NT_SUCCESS(statusKuser) && !readNtOk && hasPrevKuser)
    {
        SafeWriteUlong(pKUserBuild, prevKuser, TRUE);
        statusNt = STATUS_ADDRESS_NOT_ASSOCIATED;
    }

    ExReleaseFastMutex(&g_PatchMutex);

    if (!NT_SUCCESS(statusKuser))
    {
        return statusKuser;
    }
    return statusNt;
}

static VOID ReadRegistryConfig(_In_opt_ PUNICODE_STRING RegistryPath, _Out_ PULONG OutTargetBuild, _Out_ PULONG OutStartType)
{
    *OutTargetBuild = DEFAULT_TARGET_BUILD;
    *OutStartType = SERVICE_DEMAND_START;

    if (!RegistryPath || !RegistryPath->Buffer || RegistryPath->Length == 0)
    {
        return;
    }

    OBJECT_ATTRIBUTES objAttr;
    InitializeObjectAttributes(&objAttr, RegistryPath, OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, NULL, NULL);

    HANDLE hKey = NULL;
    if (!NT_SUCCESS(ZwOpenKey(&hKey, KEY_READ, &objAttr)))
    {
        return;
    }

    UCHAR buffer[sizeof(KEY_VALUE_PARTIAL_INFORMATION) + sizeof(ULONG)];
    ULONG resultLen = 0;

    UNICODE_STRING valTargetName;
    RtlInitUnicodeString(&valTargetName, L"TargetBuild");
    if (NT_SUCCESS(ZwQueryValueKey(hKey, &valTargetName, KeyValuePartialInformation, buffer, sizeof(buffer), &resultLen)))
    {
        PKEY_VALUE_PARTIAL_INFORMATION kvpi = (PKEY_VALUE_PARTIAL_INFORMATION)buffer;
        if (kvpi->Type == REG_DWORD && kvpi->DataLength == sizeof(ULONG))
        {
            ULONG val = *(PULONG)kvpi->Data;
            if (val >= MIN_VALID_BUILD && val <= MAX_VALID_BUILD)
            {
                *OutTargetBuild = val;
            }
        }
    }

    UNICODE_STRING valStartName;
    RtlInitUnicodeString(&valStartName, L"Start");
    if (NT_SUCCESS(ZwQueryValueKey(hKey, &valStartName, KeyValuePartialInformation, buffer, sizeof(buffer), &resultLen)))
    {
        PKEY_VALUE_PARTIAL_INFORMATION kvpi = (PKEY_VALUE_PARTIAL_INFORMATION)buffer;
        if (kvpi->Type == REG_DWORD && kvpi->DataLength == sizeof(ULONG))
        {
            *OutStartType = *(PULONG)kvpi->Data;
        }
    }

    ZwClose(hKey);
}

static NTSTATUS DispatchCreateClose(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
{
    UNREFERENCED_PARAMETER(DeviceObject);
    NTSTATUS lockStatus = IoAcquireRemoveLock(&g_RemoveLock, Irp);
    if (!NT_SUCCESS(lockStatus))
    {
        Irp->IoStatus.Status = lockStatus;
        Irp->IoStatus.Information = 0;
        IoCompleteRequest(Irp, IO_NO_INCREMENT);
        return lockStatus;
    }

    Irp->IoStatus.Status = STATUS_SUCCESS;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    IoReleaseRemoveLock(&g_RemoveLock, Irp);
    return STATUS_SUCCESS;
}

static NTSTATUS DispatchDeviceControl(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp)
{
    UNREFERENCED_PARAMETER(DeviceObject);
    NTSTATUS lockStatus = IoAcquireRemoveLock(&g_RemoveLock, Irp);
    if (!NT_SUCCESS(lockStatus))
    {
        Irp->IoStatus.Status = lockStatus;
        Irp->IoStatus.Information = 0;
        IoCompleteRequest(Irp, IO_NO_INCREMENT);
        return lockStatus;
    }

    PIO_STACK_LOCATION irpSp = IoGetCurrentIrpStackLocation(Irp);
    NTSTATUS status = STATUS_INVALID_DEVICE_REQUEST;

    if (irpSp->Parameters.DeviceIoControl.IoControlCode == IOCTL_PATCH_BUILD)
    {
        if (irpSp->Parameters.DeviceIoControl.InputBufferLength >= sizeof(ULONG) && Irp->AssociatedIrp.SystemBuffer != NULL)
        {
            ULONG requestedBuild = *(PULONG)Irp->AssociatedIrp.SystemBuffer;
            status = WriteKernelBuild(requestedBuild);
        }
        else
        {
            status = STATUS_BUFFER_TOO_SMALL;
        }
    }

    Irp->IoStatus.Status = status;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    IoReleaseRemoveLock(&g_RemoveLock, Irp);
    return status;
}

VOID DriverReinitCallback(
    _In_ PDRIVER_OBJECT DriverObject,
    _In_opt_ PVOID Context,
    _In_ ULONG Count
)
{
    UNREFERENCED_PARAMETER(DriverObject);
    UNREFERENCED_PARAMETER(Count);
    if (InterlockedCompareExchange(&g_Unloading, 0, 0) != 0)
    {
        return;
    }
    ULONG targetBuild = (ULONG)(ULONG_PTR)Context;
    WriteKernelBuild(targetBuild);
}

VOID DriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    InterlockedExchange(&g_Unloading, 1);

    if (NT_SUCCESS(IoAcquireRemoveLock(&g_RemoveLock, DriverObject)))
    {
        IoReleaseRemoveLockAndWait(&g_RemoveLock, DriverObject);
    }

    if (g_SymLinkCreated)
    {
        IoDeleteSymbolicLink(&g_SymLinkName);
        g_SymLinkCreated = FALSE;
    }

    if (g_DeviceObject)
    {
        IoDeleteDevice(g_DeviceObject);
        g_DeviceObject = NULL;
    }
}

NTSTATUS DriverEntry(
    _In_ PDRIVER_OBJECT DriverObject,
    _In_ PUNICODE_STRING RegistryPath
)
{
    ExInitializeDriverRuntime(DrvRtPoolNxOptIn);
    ExInitializeFastMutex(&g_PatchMutex);
    IoInitializeRemoveLock(&g_RemoveLock, HYV_POOL_TAG, 0, 0);
    g_Unloading = 0;

    ULONG targetBuild = DEFAULT_TARGET_BUILD;
    ULONG startType = SERVICE_DEMAND_START;

    ReadRegistryConfig(RegistryPath, &targetBuild, &startType);
    NTSTATUS patchStatus = WriteKernelBuild(targetBuild);

    if (startType == SERVICE_BOOT_START || startType == SERVICE_SYSTEM_START)
    {
        IoRegisterBootDriverReinitialization(DriverObject, DriverReinitCallback, (PVOID)(ULONG_PTR)targetBuild);
    }

    NTSTATUS devStatus = IoCreateDeviceSecure(
        DriverObject,
        0,
        &g_DeviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &SDDL_DEVOBJ_SYS_ALL_ADM_ALL,
        &GUID_HYV_DEVICE_CLASS,
        &g_DeviceObject
    );

    if (NT_SUCCESS(devStatus))
    {
        NTSTATUS symStatus = IoCreateSymbolicLink(&g_SymLinkName, &g_DeviceName);
        if (NT_SUCCESS(symStatus))
        {
            g_SymLinkCreated = TRUE;
            g_DeviceObject->Flags |= DO_BUFFERED_IO;
            g_DeviceObject->Flags &= ~DO_DEVICE_INITIALIZING;
        }
        else
        {
            IoDeleteDevice(g_DeviceObject);
            g_DeviceObject = NULL;
            devStatus = symStatus;
        }
    }

    DriverObject->MajorFunction[IRP_MJ_CREATE] = DispatchCreateClose;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = DispatchCreateClose;
    DriverObject->MajorFunction[IRP_MJ_CLEANUP] = DispatchCreateClose;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DispatchDeviceControl;
    DriverObject->DriverUnload = DriverUnload;

    if (startType == SERVICE_DEMAND_START && !NT_SUCCESS(patchStatus) && !g_DeviceObject)
    {
        return NT_SUCCESS(devStatus) ? patchStatus : devStatus;
    }

    return STATUS_SUCCESS;
}
