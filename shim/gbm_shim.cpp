#include <ui/GraphicBufferMapper.h>
#include <ui/Rect.h>
#include <utils/Errors.h>

namespace android {

// LineageOS 21 (Android 14 QPR2+) removed the 6-arg lock(..., outBytesPerPixel,
// outBytesPerStride) and 1-arg unlock(handle) symbols expected by R/S blobs.
status_t gbm_lock_compat(GraphicBufferMapper* self, buffer_handle_t handle,
                         uint32_t usage, const Rect& bounds, void** vaddr,
                         int32_t* outBytesPerPixel, int32_t* outBytesPerStride)
    __asm__("_ZN7android19GraphicBufferMapper4lockEPK13native_handlejRKNS_4RectEPPvPiS9_");

status_t gbm_unlock_compat(GraphicBufferMapper* self, buffer_handle_t handle)
    __asm__("_ZN7android19GraphicBufferMapper6unlockEPK13native_handle");

__attribute__((visibility("default")))
status_t gbm_lock_compat(GraphicBufferMapper* self, buffer_handle_t handle,
                         uint32_t usage, const Rect& bounds, void** vaddr,
                         int32_t* outBytesPerPixel, int32_t* outBytesPerStride) {
    auto result = self->lock(handle, static_cast<int64_t>(usage), bounds);
    if (!result.has_value()) {
        return result.asStatus();
    }
    auto val = result.value();
    if (vaddr) {
        *vaddr = val.address;
    }
    if (outBytesPerPixel) {
        *outBytesPerPixel = val.bytesPerPixel;
    }
    if (outBytesPerStride) {
        *outBytesPerStride = val.bytesPerStride;
    }
    return NO_ERROR;
}

__attribute__((visibility("default")))
status_t gbm_unlock_compat(GraphicBufferMapper* self, buffer_handle_t handle) {
    return self->unlock(handle, nullptr);
}

}  // namespace android
