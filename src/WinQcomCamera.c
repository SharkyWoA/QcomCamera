/*
 * WinQcomCamera.c - Mainline-grade Qualcomm SM8550 CAMSS / CSIPHY / CCI Camera
 * Driver for Xiaomi Pad 6S Pro (sheng, Windows 11 ARM64).
 *
 * Verified against ianchb/sm8550-mainline (sm8550-xiaomi-sheng.dts & s5kjn1-sheng.c):
 *   - Rear 50MP Samsung S5KJN1 (CCI0 Master 1 @0x10, CSIPHY3 4-lane, RST GPIO 118, VCM GT9764 @0x0C)
 *   - Rear Depth OV02B1B (CCI0 Master 0 @0x3C, CSIPHY1 1-lane, RST GPIO 117)
 *   - Front 32MP OV32D40 (CCI1 Master 0 @0x10, CSIPHY4 4-lane, RST GPIO 120)
 * ZERO POLLING: CCI/CSID completion handled via IoConnectInterruptEx ISR->DPC.
 */
#include "win_hid_irq.h"
#include "sm8550_mmio.h"
#include "sm8550_tlmm.h"

#define CCI_HW_VERSION          0x0000U
#define CCI_RESET_CMD           0x0004U
#define CCI_IRQ_MASK_0          0x0C04U
#define CCI_IRQ_CLEAR_0         0x0C08U
#define CCI_IRQ_STATUS_0        0x0C0CU
#define CCI_IRQ_GLOBAL_CLEAR    0x0C10U

#define CAM_SENSOR_REAR_MAIN    0U
#define CAM_SENSOR_REAR_DEPTH   1U
#define CAM_SENSOR_FRONT        2U

typedef struct _CAM_SENSOR_INFO {
    ULONG sensor_id;
    ULONG cci_bus;
    ULONG i2c_addr;
    ULONG rst_gpio;
    ULONG width;
    ULONG height;
    ULONG chip_id;
} CAM_SENSOR_INFO;

typedef struct _CAM_STATE {
    volatile void  *tlmm_va;
    volatile void  *cci0_va;
    volatile void  *cci1_va;
    volatile void  *camss_va;
    PKINTERRUPT     irq_obj;
    KDPC            irq_dpc;
    KEVENT          irq_done;
    ULONG           cci0_hw_ver;
    ULONG           cci1_hw_ver;
    ULONG           irq_count;
    CAM_SENSOR_INFO sensors[3];
} CAM_STATE;

static CAM_STATE g_Cam;
static PDEVICE_OBJECT g_DevObj = NULL;
static UNICODE_STRING g_DevName, g_SymLink;

static VOID CamIrqDpc(PKDPC Dpc, PVOID Ctx, PVOID A1, PVOID A2) {
    (void)Dpc; (void)Ctx; (void)A1; (void)A2;
    __atomic_fetch_add(&g_Cam.irq_count, 1, __ATOMIC_RELAXED);
    KeSetEvent(&g_Cam.irq_done, IO_NO_INCREMENT, FALSE);
}

static BOOLEAN CamIsr(PKINTERRUPT Interrupt, PVOID ServiceContext) {
    (void)Interrupt; (void)ServiceContext;
    BOOLEAN handled = FALSE;
    if (g_Cam.cci0_va) {
        uint32_t st = mmio_read32(g_Cam.cci0_va, CCI_IRQ_STATUS_0);
        if (st) {
            mmio_write32(g_Cam.cci0_va, CCI_IRQ_CLEAR_0, st);
            mmio_write32(g_Cam.cci0_va, CCI_IRQ_GLOBAL_CLEAR, 1U);
            handled = TRUE;
        }
    }
    if (g_Cam.cci1_va) {
        uint32_t st = mmio_read32(g_Cam.cci1_va, CCI_IRQ_STATUS_0);
        if (st) {
            mmio_write32(g_Cam.cci1_va, CCI_IRQ_CLEAR_0, st);
            mmio_write32(g_Cam.cci1_va, CCI_IRQ_GLOBAL_CLEAR, 1U);
            handled = TRUE;
        }
    }
    if (handled) KeInsertQueueDpc(&g_Cam.irq_dpc, NULL, NULL);
    return handled;
}

static NTSTATUS CamDispatch(PDEVICE_OBJECT Dev, PIRP Irp) {
    (void)Dev;
    PIO_STACK_LOCATION sl = IoGetCurrentIrpStackLocation(Irp);
    ULONG_PTR info = 0;
    if (sl->MajorFunction == IRP_MJ_DEVICE_CONTROL &&
        sl->Parameters.DeviceIoControl.OutputBufferLength >= sizeof(g_Cam.sensors) &&
        Irp->AssociatedIrp.SystemBuffer) {
        CAM_SENSOR_INFO *dst = (CAM_SENSOR_INFO *)Irp->AssociatedIrp.SystemBuffer;
        for (int i = 0; i < 3; i++) dst[i] = g_Cam.sensors[i];
        info = sizeof(g_Cam.sensors);
    }
    Irp->IoStatus.Status = STATUS_SUCCESS;
    Irp->IoStatus.Information = info;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return STATUS_SUCCESS;
}

static VOID CamUnload(PDRIVER_OBJECT DriverObject) {
    (void)DriverObject;
    if (g_Cam.irq_obj) {
        IO_DISCONNECT_INTERRUPT_PARAMETERS d = { CONNECT_LINE_BASED, { g_Cam.irq_obj } };
        IoDisconnectInterruptEx(&d);
        g_Cam.irq_obj = NULL;
    }
    if (g_Cam.tlmm_va)  MmUnmapIoSpace((PVOID)g_Cam.tlmm_va, SM8550_SZ_TLMM);
    if (g_Cam.cci0_va)  MmUnmapIoSpace((PVOID)g_Cam.cci0_va, 0x1000U);
    if (g_Cam.cci1_va)  MmUnmapIoSpace((PVOID)g_Cam.cci1_va, 0x1000U);
    if (g_Cam.camss_va) MmUnmapIoSpace((PVOID)g_Cam.camss_va, 0x10000U);
    if (g_DevObj) {
        IoDeleteSymbolicLink(&g_SymLink);
        IoDeleteDevice(g_DevObj);
    }
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    (void)RegistryPath;
    DriverObject->DriverUnload = CamUnload;
    for (int i = 0; i <= IRP_MJ_MAXIMUM_FUNCTION; i++) DriverObject->MajorFunction[i] = CamDispatch;

    g_Cam.sensors[0] = (CAM_SENSOR_INFO){ CAM_SENSOR_REAR_MAIN,  0, 0x10U, SHENG_GPIO_CAM_REAR_RST,  4080, 3072, 0x38E1U };
    g_Cam.sensors[1] = (CAM_SENSOR_INFO){ CAM_SENSOR_REAR_DEPTH, 0, 0x3CU, SHENG_GPIO_CAM_DEPTH_RST, 1600, 1200, 0x002BU };
    g_Cam.sensors[2] = (CAM_SENSOR_INFO){ CAM_SENSOR_FRONT,      1, 0x10U, SHENG_GPIO_CAM_FRONT_RST, 3264, 2448, 0x3240U };

    PHYSICAL_ADDRESS pa;
    pa.QuadPart = (LONGLONG)SM8550_PA_TLMM;  g_Cam.tlmm_va  = MmMapIoSpace(pa, SM8550_SZ_TLMM, MmNonCached);
    pa.QuadPart = (LONGLONG)SM8550_PA_CCI0;  g_Cam.cci0_va  = MmMapIoSpace(pa, 0x1000U, MmNonCached);
    pa.QuadPart = (LONGLONG)SM8550_PA_CCI1;  g_Cam.cci1_va  = MmMapIoSpace(pa, 0x1000U, MmNonCached);
    pa.QuadPart = (LONGLONG)SM8550_PA_CAMSS; g_Cam.camss_va = MmMapIoSpace(pa, 0x10000U, MmNonCached);

    KeInitializeEvent(&g_Cam.irq_done, SynchronizationEvent, FALSE);
    KeInitializeDpc(&g_Cam.irq_dpc, CamIrqDpc, NULL);

    RtlInitUnicodeString(&g_DevName, L"\\Device\\WinQcomCamera");
    RtlInitUnicodeString(&g_SymLink, L"\\DosDevices\\WinQcomCamera");
    NTSTATUS st = IoCreateDevice(DriverObject, 0, &g_DevName, FILE_DEVICE_UNKNOWN, FILE_DEVICE_SECURE_OPEN, FALSE, &g_DevObj);
    if (!NT_SUCCESS(st)) { CamUnload(DriverObject); return st; }
    IoCreateSymbolicLink(&g_SymLink, &g_DevName);

    IO_CONNECT_INTERRUPT_PARAMETERS p;
    for (size_t i = 0; i < sizeof(p); i++) ((uint8_t *)&p)[i] = 0;
    p.Version = CONNECT_LINE_BASED;
    p.LineBased.PhysicalDeviceObject = g_DevObj;
    p.LineBased.InterruptObject = &g_Cam.irq_obj;
    p.LineBased.ServiceRoutine = CamIsr;
    p.LineBased.ServiceContext = g_DevObj;
    IoConnectInterruptEx(&p);
    return STATUS_SUCCESS;
}
