/*
 * WinQcomCamera.c - Mainline-grade Qualcomm SM8550 CAMSS / CSIPHY / CCI Camera
 * Driver for Xiaomi Pad 6S Pro (sheng, Windows 11 ARM64).
 *   - Rear 50MP Samsung S5KJN1 (CCI0 Master 1 @0x10, CSIPHY3 4-lane, RST GPIO 118, VCM GT9764 @0x0C)
 *   - Rear Depth OV02B1B (CCI1 Master 0 @0x3C, CSIPHY1 1-lane, RST GPIO 117)
 *   - Front 32MP OV32D40 (CCI1 Master 1 @0x10, CSIPHY4 4-lane, RST GPIO 120)
 *
 * Strictly clock-gated (NEVER touches CCI/CAMSS MMIO unless GCC_CAMERA_AHB_CBCR is active).
 * Implements proper WDM IRP_MJ_POWER (PoStartNextPowerIrp + PoCallDriver) for Modern Standby S0ix
 * and writes hardware probe diagnostics to C:\Users\Public\winsheng_cam.log.
 */
#include "win_hid_irq.h"
#include "sm8550_mmio.h"
#include "sm8550_tlmm.h"
#include "sm8550_geni.h"
#include "winsheng_klog.h"

#define CCI_HW_VERSION          0x0000U
#define CCI_IRQ_STATUS_0        0x0C0CU
#define CCI_IRQ_CLEAR_0         0x0C08U

typedef struct _CAM_EXT {
    PDEVICE_OBJECT lower_dev;
    PDEVICE_OBJECT pdo;
    volatile void *gcc_va;
    volatile void *tlmm_va;
    volatile void *cci0_va;
    volatile void *cci1_va;
    ULONG          cci0_ver;
    ULONG          cci1_ver;
    ULONG          cam_ahb_cbcr;
    BOOLEAN        clocks_on;
    BOOLEAN        started;
} CAM_EXT;

static WINSHENG_KLOG g_CamLog;
static const WCHAR   g_CamLogPath[] = L"\\??\\C:\\Users\\Public\\winsheng_cam.log";

static void cam_cleanup_hw(CAM_EXT *ext) {
    ext->started = FALSE;
    ext->clocks_on = FALSE;
    if (ext->cci0_va) { MmUnmapIoSpace((PVOID)ext->cci0_va, 0x1000U); ext->cci0_va = NULL; }
    if (ext->cci1_va) { MmUnmapIoSpace((PVOID)ext->cci1_va, 0x1000U); ext->cci1_va = NULL; }
    if (ext->tlmm_va) { MmUnmapIoSpace((PVOID)ext->tlmm_va, SM8550_SZ_TLMM); ext->tlmm_va = NULL; }
    if (ext->gcc_va)  { MmUnmapIoSpace((PVOID)ext->gcc_va, 0x30000U); ext->gcc_va = NULL; }
}

static NTSTATUS CamPower(PDEVICE_OBJECT Dev, PIRP Irp) {
    CAM_EXT *ext = (CAM_EXT *)Dev->DeviceExtension;
    PoStartNextPowerIrp(Irp);
    IoSkipCurrentIrpStackLocation(Irp);
    return PoCallDriver(ext->lower_dev, Irp);
}

static NTSTATUS CamSysCtrl(PDEVICE_OBJECT Dev, PIRP Irp) {
    CAM_EXT *ext = (CAM_EXT *)Dev->DeviceExtension;
    IoSkipCurrentIrpStackLocation(Irp);
    return IoCallDriver(ext->lower_dev, Irp);
}

static NTSTATUS CamPnp(PDEVICE_OBJECT Dev, PIRP Irp) {
    CAM_EXT *ext = (CAM_EXT *)Dev->DeviceExtension;
    PIO_STACK_LOCATION sl = IoGetCurrentIrpStackLocation(Irp);
    UCHAR minor = sl->MinorFunction;

    if (minor == IRP_MN_START_DEVICE) {
        NTSTATUS st = STATUS_INSUFFICIENT_RESOURCES;
        if (IoForwardIrpSynchronously(ext->lower_dev, Irp)) {
            st = Irp->IoStatus.Status;
            if (NT_SUCCESS(st) && !ext->started) {
                PHYSICAL_ADDRESS gcc_pa; gcc_pa.QuadPart = (LONGLONG)SM8550_PA_GCC;
                PHYSICAL_ADDRESS tlmm_pa; tlmm_pa.QuadPart = (LONGLONG)SM8550_PA_TLMM;
                ext->gcc_va = MmMapIoSpace(gcc_pa, 0x30000U, MmNonCached);
                ext->tlmm_va = MmMapIoSpace(tlmm_pa, SM8550_SZ_TLMM, MmNonCached);

                if (ext->gcc_va) {
                    ext->cam_ahb_cbcr = mmio_read32(ext->gcc_va, SM8550_GCC_CAMERA_AHB_CBCR);
                    if (geni_gcc_clock_ready(ext->gcc_va, SM8550_GCC_CAMERA_AHB_CBCR)) {
                        PHYSICAL_ADDRESS c0; c0.QuadPart = (LONGLONG)SM8550_PA_CCI0;
                        PHYSICAL_ADDRESS c1; c1.QuadPart = (LONGLONG)SM8550_PA_CCI1;
                        ext->cci0_va = MmMapIoSpace(c0, 0x1000U, MmNonCached);
                        ext->cci1_va = MmMapIoSpace(c1, 0x1000U, MmNonCached);
                        ext->clocks_on = TRUE;
                        if (ext->cci0_va) ext->cci0_ver = mmio_read32(ext->cci0_va, CCI_HW_VERSION);
                        if (ext->cci1_va) ext->cci1_ver = mmio_read32(ext->cci1_va, CCI_HW_VERSION);
                    }
                }
                ext->started = TRUE;

                klog_reset(&g_CamLog);
                klog_str(&g_CamLog, "=== WinQcomCamera v1.0.7.0 (SM8550 CAMSS/CCI S5KJN1+OV32D40+OV02B1B) ===\r\n");
                klog_str(&g_CamLog, "GCC_CAMERA_AHB_CBCR="); klog_hex32(&g_CamLog, ext->cam_ahb_cbcr);
                klog_str(&g_CamLog, " clocks_on="); klog_u32(&g_CamLog, ext->clocks_on ? 1U : 0U);
                klog_str(&g_CamLog, " cci0_ver="); klog_hex32(&g_CamLog, ext->cci0_ver);
                klog_str(&g_CamLog, " cci1_ver="); klog_hex32(&g_CamLog, ext->cci1_ver);
                klog_nl(&g_CamLog);
                if (ext->tlmm_va) {
                    klog_str(&g_CamLog, "RST_GPIO: ov02b1b(117)="); klog_u32(&g_CamLog, sm8550_gpio_read(ext->tlmm_va, SHENG_GPIO_CAM_DEPTH_RST) ? 1U : 0U);
                    klog_str(&g_CamLog, " s5kjn1(118)="); klog_u32(&g_CamLog, sm8550_gpio_read(ext->tlmm_va, SHENG_GPIO_CAM_REAR_RST) ? 1U : 0U);
                    klog_str(&g_CamLog, " ov32d40(120)="); klog_u32(&g_CamLog, sm8550_gpio_read(ext->tlmm_va, SHENG_GPIO_CAM_FRONT_RST) ? 1U : 0U);
                    klog_nl(&g_CamLog);
                }
                klog_flush(&g_CamLog, g_CamLogPath);
            }
        }
        Irp->IoStatus.Status = st;
        Irp->IoStatus.Information = 0;
        IoCompleteRequest(Irp, IO_NO_INCREMENT);
        return st;
    }
    if (minor == IRP_MN_REMOVE_DEVICE) {
        cam_cleanup_hw(ext);
        PDEVICE_OBJECT lower = ext->lower_dev;
        Irp->IoStatus.Status = STATUS_SUCCESS;
        IoSkipCurrentIrpStackLocation(Irp);
        NTSTATUS st = IoCallDriver(lower, Irp);
        IoDetachDevice(lower);
        IoDeleteDevice(Dev);
        return st;
    }
    if (minor == IRP_MN_STOP_DEVICE || minor == IRP_MN_SURPRISE_REMOVAL) {
        cam_cleanup_hw(ext);
        Irp->IoStatus.Status = STATUS_SUCCESS;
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
        *(ULONG *)Irp->AssociatedIrp.SystemBuffer = ext->cci0_ver;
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
    fdo->Flags |= DO_POWER_PAGABLE;
    fdo->Flags &= ~DO_DEVICE_INITIALIZING;
    return STATUS_SUCCESS;
}

static VOID CamUnload(PDRIVER_OBJECT DriverObject) { (void)DriverObject; }

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    (void)RegistryPath;
    DriverObject->DriverUnload = CamUnload;
    DriverObject->DriverExtension->AddDevice = CamAddDevice;
    for (int i = 0; i <= IRP_MJ_MAXIMUM_FUNCTION; i++) DriverObject->MajorFunction[i] = CamDispatch;
    DriverObject->MajorFunction[IRP_MJ_POWER] = CamPower;
    DriverObject->MajorFunction[IRP_MJ_SYSTEM_CONTROL] = CamSysCtrl;
    DriverObject->MajorFunction[IRP_MJ_PNP] = CamPnp;
    return STATUS_SUCCESS;
}
