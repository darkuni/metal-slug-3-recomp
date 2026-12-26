// Xbox Live Vision camera (XUsbcam*) imports. Metal Slug 3 imports them, but the
// ReXGlue SDK v0.9.0 leaves xboxkrnl_usbcam.cpp out of its build, so the game
// would not link. Same behavior as Xenia's xboxkrnl_usbcam.cpp (BSD, Ben Vanik):
// creating the camera succeeds, its state is "not connected", the rest are stubs.
#include <rex/hook.h>
#include <rex/kernel/xboxkrnl/private.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xtypes.h>
#include <rex/types.h>

namespace metal_slug_3_usbcam {

rex::u32 XUsbcamCreate_entry(rex::u32 buffer, rex::u32 buffer_size, mapped_void unk3_ptr) {
  (void)buffer;
  (void)buffer_size;
  (void)unk3_ptr;
  return 0;  // X_STATUS_SUCCESS: games check this; failing it can leave init half done
}

rex::u32 XUsbcamGetState_entry() {
  return 0;  // 0 = no camera connected
}

}  // namespace metal_slug_3_usbcam

REX_EXPORT(__imp__XUsbcamCreate, metal_slug_3_usbcam::XUsbcamCreate_entry)
REX_EXPORT(__imp__XUsbcamGetState, metal_slug_3_usbcam::XUsbcamGetState_entry)

REX_EXPORT_STUB(__imp__XUsbcamSetCaptureMode);
REX_EXPORT_STUB(__imp__XUsbcamSetConfig);
REX_EXPORT_STUB(__imp__XUsbcamReadFrame);
REX_EXPORT_STUB(__imp__XUsbcamSetView);
REX_EXPORT_STUB(__imp__XUsbcamDestroy);
