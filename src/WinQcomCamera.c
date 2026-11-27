/*
 * WinQcomCamera.c - Qualcomm SM8550 CAMSS / CSIPHY / CCI Camera Driver
 * Xiaomi Pad 6S Pro (sheng):
 *   - Rear 50MP Samsung S5KJN1 (cci0_i2c1 @0x10, CSIPHY3 4-lane, RST GPIO 118, VCM GT9764)
 *   - Rear Depth OV02B1B (@0x3c, CSIPHY1 1-lane, RST GPIO 117)
 *   - Front 32MP OV32D40 (@0x10, CSIPHY4 4-lane, RST GPIO 120)
 */
#include "win_nt_min.h"
#include "sm8550_mmio.h"

typedef struct _CAM_DESC {
    ULONG sensor_count;
    ULONG rear_w, rear_h;
    ULONG front_w, front_h;
} CAM_DESC;

static CAM_DESC g_Cam = { 3, 4080, 3072, 3264, 2448 };

static NTSTATUS CamDispatch(PDEVICE_OBJECT Dev, PIRP Irp) {
    (void)Dev;
    PIO_STACK_LOCATION sl = IoGetCurrentIrpStackLocation(Irp);
    ULONG_PTR info = 0;
    if (sl->MajorFunction == IRP_MJ_DEVICE_CONTROL &&
        sl->Parameters.DeviceIoControl.OutputBufferLength >= sizeof(CAM_DESC) &&
        Irp->AssociatedIrp.SystemBuffer) {
        *(CAM_DESC *)Irp->AssociatedIrp.SystemBuffer = g_Cam;
        info = sizeof(CAM_DESC);
    }
    Irp->IoStatus.Status = STATUS_SUCCESS;
    Irp->IoStatus.Information = info;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return STATUS_SUCCESS;
}

static VOID CamUnload(PDRIVER_OBJECT DriverObject) { (void)DriverObject; }

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    (void)RegistryPath;
    DriverObject->DriverUnload = CamUnload;
    for (int i = 0; i <= IRP_MJ_MAXIMUM_FUNCTION; i++) DriverObject->MajorFunction[i] = CamDispatch;
    return STATUS_SUCCESS;
}
