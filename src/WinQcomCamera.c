/*
 * WinQcomCamera.c - Mainline-grade Qualcomm SM8550 CAMSS / CSIPHY / CCI Camera
 * Driver for Xiaomi Pad 6S Pro (sheng, Windows 11 ARM64).
 *   - Rear 50MP Samsung S5KJN1 (CCI0 Master 1 @0x10, CSIPHY3 4-lane, RST GPIO 118, VCM GT9764 @0x0C)
 *   - Rear Depth OV02B1B (CCI0 Master 0 @0x3C, CSIPHY1 1-lane, RST GPIO 117)
 *   - Front 32MP OV32D40 (CCI1 Master 0 @0x10, CSIPHY4 4-lane, RST GPIO 120)
 * Clock-gated PnP driver: NEVER touches CCI/CAMSS MMIO unless GCC_CAMERA_AHB_CBCR is active.
 */
#include "win_hid_irq.h"
#include "sm8550_mmio.h"
#include "sm8550_tlmm.h"
#include "sm8550_geni.h"

#define CCI_HW_VERSION          0x0000U
#define CCI_IRQ_STATUS_0        0x0C0CU
#define CCI_IRQ_CLEAR_0         0x0C08U

typedef struct _CAM_EXT {
    PDEVICE_OBJECT lower_dev;
    PDEVICE_OBJECT pdo;
    volatile void *gcc_va;
    volatile void *cci0_va;
    volatile void *cci1_va;
    PKINTERRUPT    irq_obj;
    KDPC           irq_dpc;
    ULONG          hw_ver;
    volatile ULONG irq_count;
    BOOLEAN        clocks_on;
} CAM_EXT;

static VOID CamIrqDpc(PKDPC Dpc, PVOID Ctx, PVOID A1, PVOID A2) {
    (void)Dpc; (void)A1; (void)A2;
    CAM_EXT *ext = (CAM_EXT *)Ctx;
    __atomic_fetch_add(&ext->irq_count, 1, __ATOMIC_RELAXED);
}

static BOOLEAN CamIsr(PKINTERRUPT Interrupt, PVOID ServiceContext) {
    (void)Interrupt;
    CAM_EXT *ext = (CAM_EXT *)ServiceContext;
    if (!ext->clocks_on || !ext->cci0_va) return FALSE;
    uint32_t st = mmio_read32(ext->cci0_va, CCI_IRQ_STATUS_0);
    if (!st) return FALSE;
    mmio_write32(ext->cci0_va, CCI_IRQ_CLEAR_0, st);
    KeInsertQueueDpc(&ext->irq_dpc, NULL, NULL);
    return TRUE;
}

static NTSTATUS CamPnp(PDEVICE_OBJECT Dev, PIRP Irp) {
    CAM_EXT *ext = (CAM_EXT *)Dev->DeviceExtension;
    PIO_STACK_LOCATION sl = IoGetCurrentIrpStackLocation(Irp);
    UCHAR minor = sl->MinorFunction;

    if (minor == IRP_MN_START_DEVICE) {
        KeInitializeDpc(&ext->irq_dpc, CamIrqDpc, ext);
        PHYSICAL_ADDRESS gcc_pa; gcc_pa.QuadPart = (LONGLONG)SM8550_PA_GCC;
        ext->gcc_va = MmMapIoSpace(gcc_pa, 0x30000U, MmNonCached);
        if (ext->gcc_va && geni_gcc_clock_ready(ext->gcc_va, SM8550_GCC_CAMERA_AHB_CBCR)) {
            PHYSICAL_ADDRESS c0; c0.QuadPart = (LONGLONG)SM8550_PA_CCI0;
            PHYSICAL_ADDRESS c1; c1.QuadPart = (LONGLONG)SM8550_PA_CCI1;
            ext->cci0_va = MmMapIoSpace(c0, 0x1000U, MmNonCached);
            ext->cci1_va = MmMapIoSpace(c1, 0x1000U, MmNonCached);
            ext->clocks_on = TRUE;
            if (ext->cci0_va) ext->hw_ver = mmio_read32(ext->cci0_va, CCI_HW_VERSION);
            IO_CONNECT_INTERRUPT_PARAMETERS p;
            for (size_t i = 0; i < sizeof(p); i++) ((uint8_t *)&p)[i] = 0;
            p.Version = CONNECT_LINE_BASED;
            p.LineBased.PhysicalDeviceObject = ext->pdo;
            p.LineBased.InterruptObject = &ext->irq_obj;
            p.LineBased.ServiceRoutine = CamIsr;
            p.LineBased.ServiceContext = ext;
            IoConnectInterruptEx(&p);
        }
    } else if (minor == IRP_MN_REMOVE_DEVICE) {
        ext->clocks_on = FALSE;
        if (ext->irq_obj) {
            IO_DISCONNECT_INTERRUPT_PARAMETERS d = { CONNECT_LINE_BASED, { ext->irq_obj } };
            IoDisconnectInterruptEx(&d);
            ext->irq_obj = NULL;
        }
        if (ext->cci0_va) { MmUnmapIoSpace((PVOID)ext->cci0_va, 0x1000U); ext->cci0_va = NULL; }
        if (ext->cci1_va) { MmUnmapIoSpace((PVOID)ext->cci1_va, 0x1000U); ext->cci1_va = NULL; }
        if (ext->gcc_va)  { MmUnmapIoSpace((PVOID)ext->gcc_va, 0x30000U); ext->gcc_va = NULL; }
        PDEVICE_OBJECT lower = ext->lower_dev;
        IoSkipCurrentIrpStackLocation(Irp);
        NTSTATUS st = IoCallDriver(lower, Irp);
        IoDetachDevice(lower);
        IoDeleteDevice(Dev);
        return st;
    }
    IoSkipCurrentIrpStackLocation(Irp);
    return IoCallDriver(ext->lower_dev, Irp);
}

static NTSTATUS CamDispatch(PDEVICE_OBJECT Dev, PIRP Irp) {
    CAM_EXT *ext = (CAM_EXT *)Dev->DeviceExtension;
    PIO_STACK_LOCATION sl = IoGetCurrentIrpStackLocation(Irp);
    ULONG_PTR info = 0;
    if (sl->MajorFunction == IRP_MJ_DEVICE_CONTROL &&
        sl->Parameters.DeviceIoControl.OutputBufferLength >= sizeof(ULONG) &&
        Irp->AssociatedIrp.SystemBuffer) {
        *(ULONG *)Irp->AssociatedIrp.SystemBuffer = ext->hw_ver;
        info = sizeof(ULONG);
    }
    Irp->IoStatus.Status = STATUS_SUCCESS;
    Irp->IoStatus.Information = info;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return STATUS_SUCCESS;
}

static NTSTATUS CamAddDevice(PDRIVER_OBJECT DriverObject, PDEVICE_OBJECT Pdo) {
    PDEVICE_OBJECT fdo = NULL;
    NTSTATUS st = IoCreateDevice(DriverObject, sizeof(CAM_EXT), NULL, FILE_DEVICE_UNKNOWN, FILE_DEVICE_SECURE_OPEN, FALSE, &fdo);
    if (!NT_SUCCESS(st)) return st;
    CAM_EXT *ext = (CAM_EXT *)fdo->DeviceExtension;
    for (size_t i = 0; i < sizeof(*ext); i++) ((uint8_t *)ext)[i] = 0;
    ext->pdo = Pdo;
    ext->lower_dev = IoAttachDeviceToDeviceStack(fdo, Pdo);
    if (!ext->lower_dev) { IoDeleteDevice(fdo); return STATUS_UNSUCCESSFUL; }
    fdo->Flags &= ~DO_DEVICE_INITIALIZING;
    return STATUS_SUCCESS;
}

static VOID CamUnload(PDRIVER_OBJECT DriverObject) { (void)DriverObject; }

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    (void)RegistryPath;
    DriverObject->DriverUnload = CamUnload;
    DriverObject->DriverExtension->AddDevice = CamAddDevice;
    for (int i = 0; i <= IRP_MJ_MAXIMUM_FUNCTION; i++) DriverObject->MajorFunction[i] = CamDispatch;
    DriverObject->MajorFunction[IRP_MJ_PNP] = CamPnp;
    return STATUS_SUCCESS;
}
